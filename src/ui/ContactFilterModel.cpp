#include "ui/ContactFilterModel.h"

#include "ui/ContactListModel.h"

void ContactFilterModel::setHideOffline(bool hide)
{
    beginFilterChange();
    m_hideOffline = hide;
    endFilterChange();
}

bool ContactFilterModel::filterAcceptsRow(int row, const QModelIndex& parent) const
{
    const QModelIndex index = sourceModel()->index(row, 0, parent);
    if (!m_hideOffline || index.data(ContactListModel::IsGroupRole).toBool()) {
        return true;
    }

    // Непрочитанное сообщение не должно потеряться, даже если человек уже ушёл.
    const auto contact = index.data(ContactListModel::ContactRole).value<Contact>();
    return contact.status != ContactStatus::Offline || contact.unreadCount > 0;
}
