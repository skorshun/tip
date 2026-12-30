#include "ui/MessageInput.h"

#include <QKeyEvent>

void MessageInput::keyPressEvent(QKeyEvent* event)
{
    const bool isEnter = event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter;
    if (isEnter && !event->modifiers().testFlag(Qt::ShiftModifier)) {
        emit sendPressed();
        return;
    }
    QPlainTextEdit::keyPressEvent(event);
}
