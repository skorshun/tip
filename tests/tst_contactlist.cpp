#include "ui/ContactFilterModel.h"
#include "ui/ContactListModel.h"

#include <QTest>

class ContactListTest : public QObject
{
    Q_OBJECT

private slots:
    void onlineContactsGoFirst()
    {
        ContactListModel model;
        model.setContacts(sampleContacts());
        QCOMPARE(names(model), QStringList({"Борис", "Яна", "Антон"}));
    }

    void statusChangeMovesContactAndUpdatesCounter()
    {
        ContactListModel model;
        model.setContacts(sampleContacts());
        QCOMPARE(model.index(0, 0).data(ContactListModel::OnlineCountRole).toInt(), 2);

        model.updateContact({1, "Антон", "Друзья", ContactStatus::Online});

        QCOMPARE(names(model), QStringList({"Антон", "Борис", "Яна"}));
        QCOMPARE(model.index(0, 0).data(ContactListModel::OnlineCountRole).toInt(), 3);
    }

    void hiddenOfflineContactReturnsWithNewMessage()
    {
        ContactListModel model;
        model.setContacts(sampleContacts());
        ContactFilterModel filter;
        filter.setSourceModel(&model);

        filter.setHideOffline(true);
        QCOMPARE(names(filter), QStringList({"Борис", "Яна"}));

        model.updateContact({1, "Антон", "Друзья", ContactStatus::Offline, 1});
        QCOMPARE(names(filter), QStringList({"Борис", "Яна", "Антон"}));
    }

private:
    static QList<Contact> sampleContacts()
    {
        return {
            {1, "Антон", "Друзья", ContactStatus::Offline},
            {2, "Яна", "Друзья", ContactStatus::Online},
            {3, "Борис", "Друзья", ContactStatus::Online},
        };
    }

    // Имена контактов из первой группы, сверху вниз.
    static QStringList names(const QAbstractItemModel& model)
    {
        const QModelIndex group = model.index(0, 0);
        QStringList result;
        for (int row = 0; row < model.rowCount(group); ++row) {
            result.append(model.index(row, 0, group).data().toString());
        }
        return result;
    }
};

QTEST_MAIN(ContactListTest)
#include "tst_contactlist.moc"
