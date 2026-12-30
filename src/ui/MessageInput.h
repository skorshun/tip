#pragma once

#include <QPlainTextEdit>

// Поле ввода: Enter отправляет, Shift+Enter переносит строку.
class MessageInput : public QPlainTextEdit
{
    Q_OBJECT

public:
    using QPlainTextEdit::QPlainTextEdit;

signals:
    void sendPressed();

protected:
    void keyPressEvent(QKeyEvent* event) override;
};
