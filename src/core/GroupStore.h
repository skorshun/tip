#pragma once

#include "core/Contact.h"

#include <QHash>
#include <QList>
#include <QObject>

using GroupId = int;

// Группа, в которую попадают все, кого никуда не переложили. Её нельзя удалить.
constexpr GroupId generalGroupId = 0;

struct ContactGroup
{
    GroupId id = generalGroupId;
    QString name;
};

// Группы контактов. Telegram о них не знает: они хранятся в файле на этом компьютере.
// Каждое изменение сразу записывается на диск.
class GroupStore : public QObject
{
    Q_OBJECT

public:
    explicit GroupStore(const QString& filePath, QObject* parent = nullptr);

    const QList<ContactGroup>& groups() const { return m_groups; }
    GroupId groupOf(ContactId contactId) const;

    void createGroup(const QString& name);
    void renameGroup(GroupId groupId, const QString& name);
    void removeGroup(GroupId groupId); // контакты переедут в общую группу
    void moveContact(ContactId contactId, GroupId groupId);

signals:
    void changed();

private:
    bool contains(GroupId groupId) const;
    void setDefaultGroups();
    void load();
    void saveAndNotify();

    QString m_filePath;
    QList<ContactGroup> m_groups;
    QHash<ContactId, GroupId> m_groupOfContact; // только те, кто не в общей группе
    GroupId m_nextId = 1;
};
