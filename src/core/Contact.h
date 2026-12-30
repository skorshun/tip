#pragma once

#include <QString>

// Числовой Telegram ID. Для нас это «UIN».
using ContactId = qint64;

enum class ContactStatus {
    Online,
    Recently, // Telegram не раскрывает точное время: «был(а) недавно»
    Offline,
};

struct Contact
{
    ContactId id = 0;
    QString name;
    QString group;
    ContactStatus status = ContactStatus::Offline;
    int unreadCount = 0;
};
