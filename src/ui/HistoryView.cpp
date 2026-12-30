#include "ui/HistoryView.h"

#include "theme/ThemeManager.h"
#include "ui/Smileys.h"

#include <QMimeData>
#include <QTextBlock>

HistoryView::HistoryView(const ThemeManager& themes, QWidget* parent)
    : QTextBrowser(parent), m_themes(themes)
{
    setOpenExternalLinks(true);
}

QVariant HistoryView::loadResource(int type, const QUrl& name)
{
    // Файлы и адреса не открываем никогда: сообщение не должно ничего загружать само.
    if (type != QTextDocument::ImageResource || !name.isRelative()) {
        return {};
    }
    const bool isSmiley = !Smileys::emojiForIcon(name.path()).isEmpty();
    if (!isSmiley && name.path() != "message" && name.path() != "message-out") {
        return {};
    }
    const int size = isSmiley ? 20 : 16;
    return m_themes.current().icon(name.path()).pixmap(QSize(size, size), devicePixelRatio());
}

QMimeData* HistoryView::createMimeDataFromSelection() const
{
    const QTextCursor selection = textCursor();
    QTextCursor cursor(document());
    QString text;

    for (int i = selection.selectionStart(); i < selection.selectionEnd(); ++i) {
        const QChar character = document()->characterAt(i);
        if (character == QChar::ObjectReplacementCharacter) {
            // На месте картинки в тексте стоит этот символ, имя картинки лежит в его формате.
            cursor.setPosition(i + 1);
            text += Smileys::emojiForIcon(cursor.charFormat().toImageFormat().name());
        } else if (character == QChar::ParagraphSeparator || character == QChar::LineSeparator) {
            text += '\n';
        } else {
            text += character;
        }
    }

    auto* mimeData = new QMimeData;
    mimeData->setText(text);
    return mimeData;
}
