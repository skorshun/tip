#pragma once

#include "core/Message.h"

#include <QMap>
#include <QWidget>

class MessageInput;
class QTextBrowser;
class ThemeManager;

// Содержимое одной вкладки: история сверху, поле ввода снизу.
class ChatTab : public QWidget
{
    Q_OBJECT

public:
    ChatTab(const Contact& contact, const ThemeManager& themes, QWidget* parent = nullptr);

    const Contact& contact() const { return m_contact; }
    void setContact(const Contact& contact) { m_contact = contact; }

    void addMessage(const Message& message);
    void addHistory(const QList<Message>& messages);
    void focusInput();

signals:
    void sendRequested(ContactId contactId, const QString& text);

private:
    void send();
    void renderAll();

    Contact m_contact;
    const ThemeManager& m_themes;

    // Ключ: id сообщения. Поэтому порядок всегда верный, а повторы исчезают сами.
    QMap<qint64, Message> m_messages;

    QTextBrowser* m_historyView;
    MessageInput* m_input;
};
