#include "core/GroupStore.h"

#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

#include <algorithm>

GroupStore::GroupStore(const QString& filePath, QObject* parent)
    : QObject(parent), m_filePath(filePath)
{
    setDefaultGroups();
    load();
}

GroupId GroupStore::groupOf(ContactId contactId) const
{
    return m_groupOfContact.value(contactId, generalGroupId);
}

void GroupStore::createGroup(const QString& name)
{
    if (name.trimmed().isEmpty()) {
        return;
    }
    m_groups.prepend({m_nextId++, name.trimmed()});
    saveAndNotify();
}

void GroupStore::renameGroup(GroupId groupId, const QString& name)
{
    if (groupId == generalGroupId || name.trimmed().isEmpty()) {
        return;
    }
    for (ContactGroup& group : m_groups) {
        if (group.id == groupId) {
            group.name = name.trimmed();
        }
    }
    saveAndNotify();
}

void GroupStore::removeGroup(GroupId groupId)
{
    if (groupId == generalGroupId) {
        return;
    }
    m_groups.removeIf([groupId](const ContactGroup& group) { return group.id == groupId; });
    m_groupOfContact.removeIf([groupId](const auto& entry) { return entry.value() == groupId; });
    saveAndNotify();
}

void GroupStore::moveContact(ContactId contactId, GroupId groupId)
{
    if (!contains(groupId) || groupOf(contactId) == groupId) {
        return;
    }
    if (groupId == generalGroupId) {
        m_groupOfContact.remove(contactId);
    } else {
        m_groupOfContact.insert(contactId, groupId);
    }
    saveAndNotify();
}

bool GroupStore::contains(GroupId groupId) const
{
    return std::any_of(m_groups.cbegin(), m_groups.cend(),
                       [groupId](const ContactGroup& group) { return group.id == groupId; });
}

void GroupStore::setDefaultGroups()
{
    m_groups = {{1, "Друзья"}, {2, "Семья"}, {3, "Работа"}, {generalGroupId, "Общие"}};
    m_groupOfContact.clear();
    m_nextId = 4;
}

void GroupStore::load()
{
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return; // первый запуск: остаются группы по умолчанию
    }

    const QJsonObject json = QJsonDocument::fromJson(file.readAll()).object();
    file.close();
    if (!json["groups"].isArray()) {
        // Не затираем испорченный файл: вдруг его удастся починить руками.
        const QString backup = m_filePath + ".broken";
        qWarning() << "Группы: файл испорчен, сохраняю его как" << backup;
        QFile::remove(backup);
        QFile::rename(m_filePath, backup);
        return;
    }

    m_groups.clear();
    const QJsonArray groups = json["groups"].toArray();
    for (const auto& value : groups) {
        const QJsonObject item = value.toObject();
        const ContactGroup group{item["id"].toInt(), item["name"].toString()};
        m_groups.append(group);
        m_nextId = std::max(m_nextId, group.id + 1);
    }
    if (!contains(generalGroupId)) {
        m_groups.append({generalGroupId, "Общие"});
    }

    const QJsonObject contacts = json["contacts"].toObject();
    for (auto it = contacts.begin(); it != contacts.end(); ++it) {
        if (contains(it.value().toInt())) {
            m_groupOfContact.insert(it.key().toLongLong(), it.value().toInt());
        }
    }
}

void GroupStore::saveAndNotify()
{
    QJsonArray groups;
    for (const ContactGroup& group : std::as_const(m_groups)) {
        groups.append(QJsonObject{{"id", group.id}, {"name", group.name}});
    }
    QJsonObject contacts;
    for (auto it = m_groupOfContact.cbegin(); it != m_groupOfContact.cend(); ++it) {
        contacts.insert(QString::number(it.key()), it.value());
    }
    const QJsonObject json{{"version", 1}, {"groups", groups}, {"contacts", contacts}};

    // QSaveFile сначала пишет во временный файл: сбой посреди записи не испортит старый.
    QDir().mkpath(QFileInfo(m_filePath).path());
    QSaveFile file(m_filePath);
    const bool saved = file.open(QIODevice::WriteOnly) &&
                       file.write(QJsonDocument(json).toJson()) >= 0 && file.commit();
    if (!saved) {
        qWarning() << "Группы: не удалось сохранить" << m_filePath << file.errorString();
    }
    emit changed();
}
