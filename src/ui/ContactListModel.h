#pragma once

#include "core/Contact.h"

#include <QHash>
#include <QStandardItemModel>

// Дерево «группа → контакты» для списка контактов.
// Онлайн всегда сверху, внутри одного статуса порядок по алфавиту.
class ContactListModel : public QStandardItemModel
{
    Q_OBJECT

public:
    // Что можно спросить у строки списка: index.data(ContactRole) и так далее.
    enum Role {
        IsGroupRole = Qt::UserRole + 1,
        ContactRole, // весь Contact целиком
        OnlineCountRole,
        TotalCountRole,
        SortRole,
    };

    explicit ContactListModel(QObject* parent = nullptr);

    void setContacts(const QList<Contact>& contacts);
    void updateContact(const Contact& contact);

private:
    QStandardItem* groupItem(const QString& name);
    static void fillItem(QStandardItem* item, const Contact& contact);
    static void refreshGroup(QStandardItem* group);

    // Самими строками владеет модель, здесь только указатели для быстрого поиска.
    QHash<QString, QStandardItem*> m_groups;
    QHash<ContactId, QStandardItem*> m_contacts;
};
