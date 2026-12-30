#pragma once

#include <QString>

// Числовой Telegram ID. Для нас это «UIN».
using ContactId = qint64;
using GroupId = int;

// Группа, в которую попадают все, кого никуда не переложили. Её нельзя удалить.
constexpr GroupId generalGroupId = 0;

struct ContactGroup
{
    GroupId id = generalGroupId;
    QString name;
};

enum class ContactStatus {
    Online,
    Recently, // Telegram не раскрывает точное время: «был(а) недавно»
    Offline,
};

struct Contact
{
    ContactId id = 0;
    QString name;
    GroupId groupId = generalGroupId;
    ContactStatus status = ContactStatus::Offline;
    int unreadCount = 0;
};
