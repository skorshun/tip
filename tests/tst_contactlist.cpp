#include "core/FakeChatService.h"
#include "ui/ContactFilterModel.h"
#include "ui/ContactListModel.h"

#include <QMimeData>
#include <QSignalSpy>
#include <QTest>

#include <memory>

namespace {
constexpr GroupId friends = 1;
constexpr GroupId work = 2;
} // namespace

class ContactListTest : public QObject
{
    Q_OBJECT

private slots:
    void onlineContactsGoFirst()
    {
        ContactListModel model;
        fill(model);
        QCOMPARE(names(model, 0), QStringList({"Борис", "Яна", "Антон"}));
    }

    void statusChangeMovesContactAndUpdatesCounter()
    {
        ContactListModel model;
        fill(model);
        QCOMPARE(title(model, 0), "Друзья - 2/3");

        model.updateContact({1, "Антон", friends, ContactStatus::Online});

        QCOMPARE(names(model, 0), QStringList({"Антон", "Борис", "Яна"}));
        QCOMPARE(title(model, 0), "Друзья - 3/3");
    }

    void contactMovesToAnotherGroup()
    {
        ContactListModel model;
        fill(model);

        model.updateContact({2, "Яна", work, ContactStatus::Online});

        QCOMPARE(names(model, 0), QStringList({"Борис", "Антон"}));
        QCOMPARE(names(model, 1), QStringList({"Яна"}));
        QCOMPARE(title(model, 0), "Друзья - 1/2");
        QCOMPARE(title(model, 1), "Работа - 1/1");
    }

    void contactsCanBeShownWithoutGroups()
    {
        ContactListModel model;
        fill(model);
        model.setGrouping(ContactListModel::Grouping::ByStatus);
        QCOMPARE(title(model, 0), "В сети - 2");
        QCOMPARE(names(model, 1), QStringList({"Антон"}));

        model.updateContact({3, "Борис", friends, ContactStatus::Offline});
        QCOMPARE(title(model, 0), "В сети - 1");
        QCOMPARE(names(model, 1), QStringList({"Антон", "Борис"}));
    }

    void hiddenOfflineContactReturnsWithNewMessage()
    {
        ContactListModel model;
        fill(model);
        ContactFilterModel filter;
        filter.setSourceModel(&model);

        filter.setHideOffline(true);
        QCOMPARE(names(filter, 0), QStringList({"Борис", "Яна"}));

        model.updateContact({1, "Антон", friends, ContactStatus::Offline, 1});
        QCOMPARE(names(filter, 0), QStringList({"Борис", "Яна", "Антон"}));
    }

    void emptyOfflineHeaderIsHidden()
    {
        ContactListModel model;
        fill(model);
        model.setGrouping(ContactListModel::Grouping::ByStatus);
        ContactFilterModel filter;
        filter.setSourceModel(&model);

        filter.setHideOffline(true);
        QCOMPARE(filter.rowCount(), 1);

        model.updateContact({1, "Антон", friends, ContactStatus::Offline, 1});
        QCOMPARE(filter.rowCount(), 2);
    }

    void droppedContactAsksToMove()
    {
        ContactListModel model;
        fill(model);
        const QSignalSpy dropped(&model, &ContactListModel::contactDropped);

        const QModelIndex boris = model.index(0, 0, model.index(0, 0));
        const std::unique_ptr<QMimeData> data(model.mimeData({boris}));
        model.dropMimeData(data.get(), Qt::CopyAction, -1, -1, model.index(1, 0));

        QCOMPARE(dropped.count(), 1);
        QCOMPARE(dropped.first().at(0).toLongLong(), 3);
        QCOMPARE(dropped.first().at(1).toInt(), work);
    }

    void removedGroupGivesContactsToGeneral()
    {
        FakeChatService service;
        QSignalSpy groups(&service, &ChatService::groupsChanged);
        const QSignalSpy contacts(&service, &ChatService::contactChanged);

        service.createGroup("  Одноклассники ");
        const auto created = groups.takeFirst().first().value<QList<ContactGroup>>().first();
        QCOMPARE(created.name, "Одноклассники");

        service.moveContact(100200301, created.id);
        QCOMPARE(contacts.last().first().value<Contact>().groupId, created.id);

        service.removeGroup(created.id);
        QCOMPARE(contacts.last().first().value<Contact>().groupId, generalGroupId);
        for (const auto& group : groups.takeFirst().first().value<QList<ContactGroup>>()) {
            QVERIFY(group.id != created.id);
        }
    }

    void generalGroupCannotBeRemoved()
    {
        FakeChatService service;
        const QSignalSpy groups(&service, &ChatService::groupsChanged);
        service.removeGroup(generalGroupId);
        service.renameGroup(generalGroupId, "Другое");
        QCOMPARE(groups.count(), 0);
    }

private:
    static void fill(ContactListModel& model)
    {
        model.setGroups({{friends, "Друзья"}, {work, "Работа"}, {generalGroupId, "Общие"}});
        model.setContacts({
            {1, "Антон", friends, ContactStatus::Offline},
            {2, "Яна", friends, ContactStatus::Online},
            {3, "Борис", friends, ContactStatus::Online},
        });
    }

    static QString title(const QAbstractItemModel& model, int group)
    {
        return model.index(group, 0).data(ContactListModel::TitleRole).toString();
    }

    // Имена контактов из группы, сверху вниз.
    static QStringList names(const QAbstractItemModel& model, int groupRow)
    {
        const QModelIndex group = model.index(groupRow, 0);
        QStringList result;
        for (int row = 0; row < model.rowCount(group); ++row) {
            result.append(model.index(row, 0, group).data().toString());
        }
        return result;
    }
};

QTEST_MAIN(ContactListTest)
#include "tst_contactlist.moc"
