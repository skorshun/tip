#pragma once

#include "core/Contact.h"

#include <QHash>
#include <QMap>
#include <QStandardItemModel>

// Дерево «группа → контакты» для списка контактов.
// Онлайн всегда сверху, внутри одного статуса порядок по алфавиту.
class ContactListModel : public QStandardItemModel
{
    Q_OBJECT

public:
    enum class Grouping {
        ByGroup,  // «Друзья», «Работа»: группы, которые создал пользователь
        ByStatus, // только «В сети» и «Не в сети»
    };

    // Что можно спросить у строки списка: index.data(ContactRole) и так далее.
    enum Role {
        IsGroupRole = Qt::UserRole + 1,
        GroupIdRole,
        TitleRole,    // заголовок группы со счётчиком: «Друзья - 2/5»
        ByStatusRole, // это заголовок «В сети» или «Не в сети»
        ContactRole,  // весь Contact целиком
        SortRole,
    };

    explicit ContactListModel(QObject* parent = nullptr);

    void setGroups(const QList<ContactGroup>& groups);
    void setContacts(const QList<Contact>& contacts);
    void updateContact(const Contact& contact);

    void setGrouping(Grouping grouping);
    Grouping grouping() const { return m_grouping; }
    const QList<ContactGroup>& groups() const { return m_groups; }

    // Перетаскивание контакта мышью в другую группу.
    QStringList mimeTypes() const override;
    QMimeData* mimeData(const QModelIndexList& indexes) const override;
    Qt::DropActions supportedDropActions() const override { return Qt::CopyAction; }
    bool canDropMimeData(const QMimeData* data, Qt::DropAction action, int row, int column,
                         const QModelIndex& parent) const override;
    bool dropMimeData(const QMimeData* data, Qt::DropAction action, int row, int column,
                      const QModelIndex& parent) override;

signals:
    void contactDropped(ContactId contactId, GroupId groupId);

private:
    void rebuild();
    QStandardItem* groupItemFor(const Contact& contact) const;
    void refreshGroup(QStandardItem* group);

    Grouping m_grouping = Grouping::ByGroup;
    QList<ContactGroup> m_groups;
    QMap<ContactId, Contact> m_contacts;

    // Самими строками владеет модель, здесь только указатели для быстрого поиска.
    QHash<GroupId, QStandardItem*> m_groupItems;
    QHash<ContactId, QStandardItem*> m_contactItems;
};
