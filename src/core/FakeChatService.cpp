#include "core/FakeChatService.h"

#include <QRandomGenerator>

#include <algorithm>
#include <chrono>

using namespace std::chrono_literals;

FakeChatService::FakeChatService(QObject* parent) : ChatService(parent)
{
    const GroupId friends = m_nextGroupId++;
    const GroupId work = m_nextGroupId++;
    const GroupId family = m_nextGroupId++;
    m_groups = {
        {friends, "Друзья"}, {work, "Работа"}, {family, "Семья"}, {generalGroupId, "Общие"}};

    addContact({100200301, "Лёха", friends, ContactStatus::Online});
    addContact({100200302, "Marina_85", friends, ContactStatus::Online});
    addContact({100200303, "Димон", friends, ContactStatus::Recently});
    addContact({100200304, "~Kot~", friends, ContactStatus::Offline});
    addContact({100200305, "Настя", friends, ContactStatus::Offline});
    addContact({100200306, "Игорь (админ)", work, ContactStatus::Online});
    addContact({100200307, "Ольга Петровна", work, ContactStatus::Recently});
    addContact({100200308, "Сисадмин", work, ContactStatus::Offline});
    addContact({100200309, "Мама", family, ContactStatus::Online});
    addContact({100200310, "Брат", family, ContactStatus::Offline});

    const QDateTime now = QDateTime::currentDateTime();
    addMessage(100200301, "Здарова! Ты в сети?", false, now.addSecs(-600));
    addMessage(100200301, "Ага, поставил TIP, прям как в 2005-м", true, now.addSecs(-560));
    addMessage(100200301, "Ого, скинь ссылку :)", false, now.addSecs(-530));
    addMessage(100200309, "Ты покушал?", false, now.addSecs(-120));

    connect(&m_statusTimer, &QTimer::timeout, this, &FakeChatService::changeRandomStatus);
}

void FakeChatService::start()
{
    emit connectionStateChanged(ConnectionState::Connecting);

    // Небольшая пауза, как будто мы и правда подключаемся.
    QTimer::singleShot(500ms, this, [this] {
        emit connectionStateChanged(ConnectionState::Online);
        emit groupsChanged(m_groups);
        emit contactsLoaded(m_contacts.values());
        m_statusTimer.start(8s);
    });
}

void FakeChatService::requestHistory(ContactId contactId)
{
    QTimer::singleShot(0ms, this,
                       [this, contactId] { emit historyLoaded(contactId, m_history[contactId]); });
}

void FakeChatService::sendMessage(ContactId contactId, const QString& text)
{
    if (!m_contacts.contains(contactId) || text.trimmed().isEmpty()) {
        return;
    }

    addMessage(contactId, text, true, QDateTime::currentDateTime());
    QTimer::singleShot(1500ms, this, [this, contactId] { receiveReply(contactId); });
}

void FakeChatService::markAsRead(ContactId contactId)
{
    const auto contact = m_contacts.find(contactId);
    if (contact == m_contacts.end() || contact->unreadCount == 0) {
        return;
    }

    contact->unreadCount = 0;
    emit contactChanged(*contact);
}

void FakeChatService::createGroup(const QString& name)
{
    if (name.trimmed().isEmpty()) {
        return;
    }
    m_groups.prepend({m_nextGroupId++, name.trimmed()});
    emit groupsChanged(m_groups);
}

void FakeChatService::renameGroup(GroupId groupId, const QString& name)
{
    if (groupId == generalGroupId || name.trimmed().isEmpty()) {
        return;
    }
    for (ContactGroup& group : m_groups) {
        if (group.id == groupId) {
            group.name = name.trimmed();
        }
    }
    emit groupsChanged(m_groups);
}

void FakeChatService::removeGroup(GroupId groupId)
{
    if (groupId == generalGroupId) {
        return;
    }
    // Сначала переселяем контакты, чтобы никто не остался в несуществующей группе.
    const QList<ContactId> ids = m_contacts.keys();
    for (const ContactId id : ids) {
        if (m_contacts[id].groupId == groupId) {
            moveContact(id, generalGroupId);
        }
    }
    m_groups.removeIf([groupId](const ContactGroup& group) { return group.id == groupId; });
    emit groupsChanged(m_groups);
}

void FakeChatService::moveContact(ContactId contactId, GroupId groupId)
{
    const auto contact = m_contacts.find(contactId);
    const bool groupExists =
        std::any_of(m_groups.cbegin(), m_groups.cend(),
                    [groupId](const auto& group) { return group.id == groupId; });
    if (contact == m_contacts.end() || !groupExists || contact->groupId == groupId) {
        return;
    }
    contact->groupId = groupId;
    emit contactChanged(*contact);
}

void FakeChatService::addContact(const Contact& contact)
{
    m_contacts.insert(contact.id, contact);
}

void FakeChatService::addMessage(ContactId contactId, const QString& text, bool isOutgoing,
                                 const QDateTime& time)
{
    Contact& contact = m_contacts[contactId];
    const QString author = isOutgoing ? QStringLiteral("Я") : contact.name;
    const Message message{m_nextMessageId++, contactId, author, time, text, isOutgoing};
    m_history[contactId].append(message);

    if (!isOutgoing) {
        ++contact.unreadCount;
        emit contactChanged(contact);
    }
    emit messageAdded(message);
}

void FakeChatService::receiveReply(ContactId contactId)
{
    static const QStringList replies{
        "Ясно :)",
        "ггг",
        "Го в контру вечером?",
        "Я кушаю, ща отвечу",
        "А помнишь, как было раньше?",
    };
    const auto index = QRandomGenerator::global()->bounded(replies.size());
    addMessage(contactId, replies.at(index), false, QDateTime::currentDateTime());
}

void FakeChatService::changeRandomStatus()
{
    const QList<ContactId> ids = m_contacts.keys();
    Contact& contact = m_contacts[ids.at(QRandomGenerator::global()->bounded(ids.size()))];

    contact.status =
        contact.status == ContactStatus::Online ? ContactStatus::Offline : ContactStatus::Online;
    emit contactChanged(contact);
}
