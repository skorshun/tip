#include "ui/MessageFormatter.h"

#include "theme/Theme.h"

QString MessageFormatter::toHtml(const Message& message, const Theme& theme)
{
    const QString color = theme.color(message.isOutgoing ? "chatOutgoing" : "chatIncoming").name();
    const QString time = message.time.toLocalTime().toString("HH:mm:ss");

    // Текст пришёл от чужого человека. Экранируем его, иначе он сможет вставить в чат свой HTML.
    QString text = message.text.toHtmlEscaped();
    text.replace('\n', "<br>");

    return QStringLiteral("<span style=\"color:%1\"><b>%2</b> (%3)</span><br>%4")
        .arg(color, message.author.toHtmlEscaped(), time, text);
}
