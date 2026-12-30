#pragma once

#include <QList>
#include <QString>

// Свой набор смайликов. Собеседнику уходит обычный эмодзи,
// а у нас вместо него рисуется картинка из темы: icons/smileys/<name>.svg.
struct Smiley
{
    QString name;    // имя файла без .svg
    QString emoji;   // что отправляем
    QString toolTip; // подсказка в таблице
};

namespace Smileys {

const QList<Smiley>& all();

// Имя иконки для Theme::icon: «smileys/smile».
QString iconName(const Smiley& smiley);

// Обратно: какой эмодзи стоит за иконкой. Пусто, если это не смайлик.
QString emojiForIcon(const QString& iconName);

// Заменяет эмодзи и смайлики вида :) на картинки. Текст должен быть уже экранирован.
QString toHtml(const QString& escapedText);

} // namespace Smileys
