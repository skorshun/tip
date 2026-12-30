#include "ui/MessageFormatter.h"

#include "theme/Theme.h"

QStringList MessageFormatter::iconNames()
{
    return {"message", "message-out"};
}

QString MessageFormatter::toHtml(const Message& message, const Theme& theme)
{
    const QString color = theme.color(message.isOutgoing ? "chatOutgoing" : "chatIncoming").name();
    const QString icon = message.isOutgoing ? "message-out" : "message";
    const QString time = message.time.toLocalTime().toString("HH:mm:ss dd/MM/yyyy");

    // Текст пришёл от чужого человека. Экранируем его, иначе он сможет вставить в чат свой HTML.
    QString text = message.text.toHtmlEscaped();
    text.replace('\n', "<br>");

    return QStringLiteral("<img src=\"%1\" width=\"16\" height=\"16\" "
                          "style=\"vertical-align:middle\"> "
                          "<b style=\"color:%2\">%3 (%4)</b><br>%5")
        .arg(icon, color, message.author.toHtmlEscaped(), time, text);
}
