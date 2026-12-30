#include "ui/ContactFilterModel.h"

#include "ui/ContactListModel.h"

ContactFilterModel::ContactFilterModel(QObject* parent) : QSortFilterProxyModel(parent)
{
    // Группа видна и тогда, когда подходит хотя бы один контакт внутри неё.
    setRecursiveFilteringEnabled(true);
}

void ContactFilterModel::setHideOffline(bool hide)
{
    beginFilterChange();
    m_hideOffline = hide;
    endFilterChange();
}

bool ContactFilterModel::filterAcceptsRow(int row, const QModelIndex& parent) const
{
    if (!m_hideOffline) {
        return true;
    }

    const QModelIndex index = sourceModel()->index(row, 0, parent);
    if (index.data(ContactListModel::IsGroupRole).toBool()) {
        // Свои группы видны всегда, а пустой заголовок «Не в сети» не нужен.
        return !index.data(ContactListModel::ByStatusRole).toBool();
    }

    // Непрочитанное сообщение не должно потеряться, даже если человек уже ушёл.
    const auto contact = index.data(ContactListModel::ContactRole).value<Contact>();
    return contact.status != ContactStatus::Offline || contact.unreadCount > 0;
}
