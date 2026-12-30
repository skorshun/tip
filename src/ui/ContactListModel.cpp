#include "ui/ContactListModel.h"

ContactListModel::ContactListModel(QObject* parent) : QStandardItemModel(parent)
{
    setSortRole(SortRole);
}

void ContactListModel::setContacts(const QList<Contact>& contacts)
{
    clear();
    m_groups.clear();
    m_contacts.clear();

    for (const Contact& contact : contacts) {
        auto* item = new QStandardItem;
        item->setEditable(false);
        fillItem(item, contact);
        groupItem(contact.group)->appendRow(item);
        m_contacts.insert(contact.id, item);
    }

    for (QStandardItem* group : std::as_const(m_groups)) {
        refreshGroup(group);
    }
}

void ContactListModel::updateContact(const Contact& contact)
{
    QStandardItem* item = m_contacts.value(contact.id);
    if (!item) {
        return;
    }
    fillItem(item, contact);
    refreshGroup(item->parent());
}

QStandardItem* ContactListModel::groupItem(const QString& name)
{
    if (QStandardItem* existing = m_groups.value(name)) {
        return existing;
    }

    auto* group = new QStandardItem(name);
    group->setEditable(false);
    group->setSelectable(false);
    group->setData(true, IsGroupRole);
    appendRow(group);
    m_groups.insert(name, group);
    return group;
}

void ContactListModel::fillItem(QStandardItem* item, const Contact& contact)
{
    item->setText(contact.name);
    item->setToolTip(QStringLiteral("%1\nUIN: %2").arg(contact.name).arg(contact.id));
    item->setData(QVariant::fromValue(contact), ContactRole);

    // «0лёха» встанет раньше, чем «2антон»: сначала статус, потом имя.
    const int statusOrder = static_cast<int>(contact.status);
    item->setData(QString::number(statusOrder) + contact.name.toLower(), SortRole);
}

void ContactListModel::refreshGroup(QStandardItem* group)
{
    int online = 0;
    for (int row = 0; row < group->rowCount(); ++row) {
        const auto contact = group->child(row)->data(ContactRole).value<Contact>();
        if (contact.status == ContactStatus::Online) {
            ++online;
        }
    }
    group->setData(online, OnlineCountRole);
    group->setData(group->rowCount(), TotalCountRole);
    group->sortChildren(0);
}
