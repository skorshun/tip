#pragma once

#include "core/Message.h"

#include <QMap>
#include <QWidget>

class EmojiPicker;
class MessageInput;
class QLabel;
class QLineEdit;
class QPushButton;
class QTextBrowser;
class QToolButton;
class ThemeManager;

// Содержимое одной вкладки: карточка контакта, история, поле ввода и кнопки.
class ChatTab : public QWidget
{
    Q_OBJECT

public:
    ChatTab(const Contact& contact, const ThemeManager& themes, QWidget* parent = nullptr);

    const Contact& contact() const { return m_contact; }
    void setContact(const Contact& contact);

    void addMessage(const Message& message);
    void addHistory(const QList<Message>& messages);
    void focusInput();

signals:
    void sendRequested(ContactId contactId, const QString& text);
    void closeRequested();

private:
    QWidget* createContactCard();
    QWidget* createInputArea();
    QWidget* createButtons();
    void send();
    void renderAll();
    void applyTheme();

    Contact m_contact;
    const ThemeManager& m_themes;

    // Ключ: id сообщения. Поэтому порядок всегда верный, а повторы исчезают сами.
    QMap<qint64, Message> m_messages;

    QLabel* m_avatar;
    QLineEdit* m_name;
    QLineEdit* m_uin;
    QLineEdit* m_status;
    QTextBrowser* m_historyView;
    QLabel* m_counter;
    QToolButton* m_emojiButton;
    QToolButton* m_clearButton;
    EmojiPicker* m_emojiPicker;
    MessageInput* m_input;
    QPushButton* m_closeButton;
    QPushButton* m_sendButton;
};
