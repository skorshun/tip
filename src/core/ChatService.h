#pragma once

#include "core/Contact.h"
#include "core/Message.h"

#include <QList>
#include <QObject>

enum class ConnectionState {
    Offline,
    Connecting,
    Online,
};

// Граница между окнами и источником сообщений.
//
// Окна знают только этот класс. Сейчас за ним стоит FakeChatService,
// на втором этапе появится реализация на TDLib, и окна менять не придётся.
//
// Методы ничего не возвращают: ответ приходит позже сигналом, как из сети.
class ChatService : public QObject
{
    Q_OBJECT

public:
    using QObject::QObject;

    virtual void start() = 0;
    virtual void requestHistory(ContactId contactId) = 0;
    virtual void sendMessage(ContactId contactId, const QString& text) = 0;
    virtual void markAsRead(ContactId contactId) = 0;

    virtual void createGroup(const QString& name) = 0;
    virtual void renameGroup(GroupId groupId, const QString& name) = 0;
    virtual void removeGroup(GroupId groupId) = 0; // контакты переедут в общую группу
    virtual void moveContact(ContactId contactId, GroupId groupId) = 0;

signals:
    void connectionStateChanged(ConnectionState state);
    void groupsChanged(const QList<ContactGroup>& groups);
    void contactsLoaded(const QList<Contact>& contacts);
    void contactChanged(const Contact& contact);
    void historyLoaded(ContactId contactId, const QList<Message>& messages);

    // Любое новое сообщение: и входящее, и наше собственное после отправки.
    void messageAdded(const Message& message);
};
