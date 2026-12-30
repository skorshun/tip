#include "ui/ContactFilterModel.h"
#include "ui/ContactListModel.h"

#include <QMimeData>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

#include <memory>

namespace {
constexpr GroupId friends = 1;
constexpr GroupId work = 3;
} // namespace

class ContactListTest : public QObject
{
    Q_OBJECT

private slots:
    void onlineContactsGoFirst()
    {
        GroupStore groups(newFile());
        ContactListModel model(groups);
        fill(groups, model);
        QCOMPARE(names(model, 0), QStringList({"Борис", "Яна", "Антон"}));
    }

    void statusChangeMovesContactAndUpdatesCounter()
    {
        GroupStore groups(newFile());
        ContactListModel model(groups);
        fill(groups, model);
        QCOMPARE(title(model, 0), "Друзья - 2/3");

        model.updateContact({1, "Антон", ContactStatus::Online});

        QCOMPARE(names(model, 0), QStringList({"Антон", "Борис", "Яна"}));
        QCOMPARE(title(model, 0), "Друзья - 3/3");
    }

    void contactMovesToAnotherGroup()
    {
        GroupStore groups(newFile());
        ContactListModel model(groups);
        fill(groups, model);

        groups.moveContact(2, work);

        QCOMPARE(names(model, 0), QStringList({"Борис", "Антон"}));
        QCOMPARE(names(model, 2), QStringList({"Яна"}));
        QCOMPARE(title(model, 0), "Друзья - 1/2");
        QCOMPARE(title(model, 2), "Работа - 1/1");
    }

    void contactsCanBeShownWithoutGroups()
    {
        GroupStore groups(newFile());
        ContactListModel model(groups);
        fill(groups, model);
        model.setGrouping(ContactListModel::Grouping::ByStatus);
        QCOMPARE(title(model, 0), "В сети - 2");
        QCOMPARE(names(model, 1), QStringList({"Антон"}));

        model.updateContact({3, "Борис", ContactStatus::Offline});
        QCOMPARE(title(model, 0), "В сети - 1");
        QCOMPARE(names(model, 1), QStringList({"Антон", "Борис"}));
    }

    void hiddenOfflineContactReturnsWithNewMessage()
    {
        GroupStore groups(newFile());
        ContactListModel model(groups);
        fill(groups, model);
        ContactFilterModel filter;
        filter.setSourceModel(&model);

        filter.setHideOffline(true);
        QCOMPARE(names(filter, 0), QStringList({"Борис", "Яна"}));

        model.updateContact({1, "Антон", ContactStatus::Offline, 1});
        QCOMPARE(names(filter, 0), QStringList({"Борис", "Яна", "Антон"}));
    }

    void emptyOfflineHeaderIsHidden()
    {
        GroupStore groups(newFile());
        ContactListModel model(groups);
        fill(groups, model);
        model.setGrouping(ContactListModel::Grouping::ByStatus);
        ContactFilterModel filter;
        filter.setSourceModel(&model);

        filter.setHideOffline(true);
        QCOMPARE(filter.rowCount(), 1);

        model.updateContact({1, "Антон", ContactStatus::Offline, 1});
        QCOMPARE(filter.rowCount(), 2);
    }

    void droppedContactAsksToMove()
    {
        GroupStore groups(newFile());
        ContactListModel model(groups);
        fill(groups, model);
        const QSignalSpy dropped(&model, &ContactListModel::contactDropped);

        const QModelIndex boris = model.index(0, 0, model.index(0, 0));
        const std::unique_ptr<QMimeData> data(model.mimeData({boris}));
        model.dropMimeData(data.get(), Qt::CopyAction, -1, -1, model.index(2, 0));

        QCOMPARE(dropped.count(), 1);
        QCOMPARE(dropped.first().at(0).toLongLong(), 3);
        QCOMPARE(dropped.first().at(1).toInt(), work);
    }

    void groupsSurviveRestart()
    {
        const QString file = newFile();
        {
            GroupStore groups(file);
            groups.createGroup("  Одноклассники ");
            groups.moveContact(7, groups.groups().first().id);
            groups.renameGroup(work, "Завод");
        }

        GroupStore groups(file);
        QCOMPARE(groups.groups().size(), 5);
        QCOMPARE(groups.groups().first().name, "Одноклассники");
        QCOMPARE(groups.groupOf(7), groups.groups().first().id);
        QCOMPARE(groups.groups().at(3).name, "Завод");

        // Номер новой группы не должен совпасть со старым.
        groups.createGroup("Дача");
        QVERIFY(groups.groups().at(0).id != groups.groups().at(1).id);
    }

    void removedGroupGivesContactsToGeneral()
    {
        GroupStore groups(newFile());
        groups.moveContact(7, friends);
        groups.removeGroup(friends);
        QCOMPARE(groups.groupOf(7), generalGroupId);
        QCOMPARE(groups.groups().size(), 3);
    }

    void generalGroupCannotBeChanged()
    {
        GroupStore groups(newFile());
        const QSignalSpy changed(&groups, &GroupStore::changed);
        groups.removeGroup(generalGroupId);
        groups.renameGroup(generalGroupId, "Другое");
        QCOMPARE(changed.count(), 0);
    }

    void brokenFileIsKept()
    {
        const QString path = newFile();
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("{ это не json");
        file.close();

        QTest::ignoreMessage(QtWarningMsg, QRegularExpression("файл испорчен"));
        const GroupStore groups(path);
        QCOMPARE(groups.groups().size(), 4);
        QVERIFY(QFile::exists(path + ".broken"));
    }

private:
    // Каждому тесту свой файл, чтобы они не мешали друг другу.
    QString newFile()
    {
        return m_directory.filePath(QStringLiteral("groups-%1.json").arg(++m_fileNumber));
    }

    static void fill(GroupStore& groups, ContactListModel& model)
    {
        for (const ContactId id : {1, 2, 3}) {
            groups.moveContact(id, friends);
        }
        model.setContacts({
            {1, "Антон", ContactStatus::Offline},
            {2, "Яна", ContactStatus::Online},
            {3, "Борис", ContactStatus::Online},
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

    QTemporaryDir m_directory;
    int m_fileNumber = 0;
};

QTEST_MAIN(ContactListTest)
#include "tst_contactlist.moc"
