#pragma once

#include "core/Contact.h"

#include <QDateTime>
#include <QString>

struct Message
{
    qint64 id = 0; // растёт со временем, поэтому по нему можно сортировать
    ContactId contactId = 0;
    QString author;
    QDateTime time;
    QString text;
    bool isOutgoing = false;
};
