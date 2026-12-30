#pragma once

#include "core/Message.h"

#include <QString>

class Theme;

namespace MessageFormatter {

// Имена иконок, которые встречаются в HTML сообщений.
QStringList iconNames();

// Превращает сообщение в HTML для истории чата: «Ник (12:34:56 28/02/2007)», ниже текст.
QString toHtml(const Message& message, const Theme& theme);

} // namespace MessageFormatter
