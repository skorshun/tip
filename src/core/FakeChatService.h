#pragma once

#include "core/ChatService.h"

#include <QHash>
#include <QMap>
#include <QTimer>

// Игрушечный Telegram: выдуманные контакты, которые отвечают и меняют статус.
// Нужен, чтобы делать и проверять окна без сети и аккаунта.
class FakeChatService : public ChatService
{
    Q_OBJECT

public:
    explicit FakeChatService(QObject* parent = nullptr);

    void start() override;
    void requestHistory(ContactId contactId) override;
    void sendMessage(ContactId contactId, const QString& text) override;
    void markAsRead(ContactId contactId) override;

private:
    void addContact(const Contact& contact);
    void addMessage(ContactId contactId, const QString& text, bool isOutgoing,
                    const QDateTime& time);
    void receiveReply(ContactId contactId);
    void changeRandomStatus();

    QMap<ContactId, Contact> m_contacts;
    QHash<ContactId, QList<Message>> m_history;
    QTimer m_statusTimer;
    qint64 m_nextMessageId = 1;
};
