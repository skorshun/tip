#include "ui/ContactListModel.h"

#include <QMimeData>

namespace {

constexpr auto contactMimeType = "application/x-tip-contact";

// Номера двух «групп» для режима без групп.
constexpr GroupId onlineGroupId = -1;
constexpr GroupId offlineGroupId = -2;

QStandardItem* createGroupItem(const ContactGroup& group, bool isByStatus)
{
    auto* item = new QStandardItem(group.name);
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsDropEnabled);
    item->setData(true, ContactListModel::IsGroupRole);
    item->setData(group.id, ContactListModel::GroupIdRole);
    item->setData(isByStatus, ContactListModel::ByStatusRole);
    return item;
}

void fillContactItem(QStandardItem* item, const Contact& contact)
{
    item->setText(contact.name);
    item->setToolTip(QStringLiteral("%1\nUIN: %2").arg(contact.name).arg(contact.id));
    item->setData(QVariant::fromValue(contact), ContactListModel::ContactRole);

    // «0лёха» встанет раньше, чем «2антон»: сначала статус, потом имя.
    const int statusOrder = static_cast<int>(contact.status);
    item->setData(QString::number(statusOrder) + contact.name.toLower(),
                  ContactListModel::SortRole);
}

} // namespace

ContactListModel::ContactListModel(const GroupStore& groups, QObject* parent)
    : QStandardItemModel(parent), m_groups(groups)
{
    setSortRole(SortRole);
    connect(&m_groups, &GroupStore::changed, this, &ContactListModel::rebuild);
    rebuild();
}

void ContactListModel::setContacts(const QList<Contact>& contacts)
{
    m_contacts.clear();
    for (const Contact& contact : contacts) {
        m_contacts.insert(contact.id, contact);
    }
    rebuild();
}

void ContactListModel::setGrouping(Grouping grouping)
{
    m_grouping = grouping;
    rebuild();
}

void ContactListModel::updateContact(const Contact& contact)
{
    QStandardItem* item = m_contactItems.value(contact.id);
    QStandardItem* newGroup = groupItemFor(contact);
    if (!item || !newGroup) {
        return;
    }
    m_contacts.insert(contact.id, contact);

    QStandardItem* oldGroup = item->parent();
    if (oldGroup != newGroup) {
        newGroup->appendRow(oldGroup->takeRow(item->row()));
        refreshGroup(oldGroup);
    }
    fillContactItem(item, contact);
    refreshGroup(newGroup);
}

void ContactListModel::rebuild()
{
    clear();
    m_groupItems.clear();
    m_contactItems.clear();

    const bool isByStatus = m_grouping == Grouping::ByStatus;
    const QList<ContactGroup> groups =
        isByStatus ? QList<ContactGroup>{{onlineGroupId, "В сети"}, {offlineGroupId, "Не в сети"}}
                   : m_groups.groups();

    for (const ContactGroup& group : groups) {
        QStandardItem* item = createGroupItem(group, isByStatus);
        m_groupItems.insert(group.id, item);
        appendRow(item);
    }

    for (const Contact& contact : std::as_const(m_contacts)) {
        if (QStandardItem* group = groupItemFor(contact)) {
            auto* item = new QStandardItem;
            item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled |
                           Qt::ItemIsDropEnabled);
            fillContactItem(item, contact);
            m_contactItems.insert(contact.id, item);
            group->appendRow(item);
        }
    }

    for (QStandardItem* group : std::as_const(m_groupItems)) {
        refreshGroup(group);
    }
}

QStandardItem* ContactListModel::groupItemFor(const Contact& contact) const
{
    if (m_grouping == Grouping::ByStatus) {
        const bool isOnline = contact.status == ContactStatus::Online;
        return m_groupItems.value(isOnline ? onlineGroupId : offlineGroupId);
    }
    return m_groupItems.value(m_groups.groupOf(contact.id));
}

void ContactListModel::refreshGroup(QStandardItem* group)
{
    const int total = group->rowCount();
    int online = 0;
    for (int row = 0; row < total; ++row) {
        if (group->child(row)->data(ContactRole).value<Contact>().status == ContactStatus::Online) {
            ++online;
        }
    }

    const QString counter = m_grouping == Grouping::ByStatus
                                ? QString::number(total)
                                : QStringLiteral("%1/%2").arg(online).arg(total);
    group->setData(group->text() + " - " + counter, TitleRole);
    group->sortChildren(0);

    // Счётчик мог не измениться, но фильтру всё равно нужно решить заново, показывать ли группу.
    emit dataChanged(group->index(), group->index());
}

QStringList ContactListModel::mimeTypes() const
{
    return {contactMimeType};
}

QMimeData* ContactListModel::mimeData(const QModelIndexList& indexes) const
{
    if (indexes.isEmpty()) {
        return nullptr;
    }
    auto* data = new QMimeData;
    const auto contact = indexes.first().data(ContactRole).value<Contact>();
    data->setData(contactMimeType, QByteArray::number(contact.id));
    return data;
}

bool ContactListModel::canDropMimeData(const QMimeData* data, Qt::DropAction /*action*/,
                                       int /*row*/, int /*column*/, const QModelIndex& parent) const
{
    return m_grouping == Grouping::ByGroup && parent.isValid() && data->hasFormat(contactMimeType);
}

bool ContactListModel::dropMimeData(const QMimeData* data, Qt::DropAction action, int row,
                                    int column, const QModelIndex& parent)
{
    if (!canDropMimeData(data, action, row, column, parent)) {
        return false;
    }
    // Бросили на контакт — значит, в его группу.
    const QModelIndex group = parent.data(IsGroupRole).toBool() ? parent : parent.parent();
    emit contactDropped(data->data(contactMimeType).toLongLong(), group.data(GroupIdRole).toInt());

    // Сами ничего не двигаем: контакт переедет, когда изменится GroupStore.
    return false;
}
