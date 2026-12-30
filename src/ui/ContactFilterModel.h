#pragma once

#include <QSortFilterProxyModel>

// Стоит между списком и моделью и прячет тех, кто не в сети.
class ContactFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT

public:
    explicit ContactFilterModel(QObject* parent = nullptr);

    void setHideOffline(bool hide);

protected:
    bool filterAcceptsRow(int row, const QModelIndex& parent) const override;

private:
    bool m_hideOffline = false;
};
