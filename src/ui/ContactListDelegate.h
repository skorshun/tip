#pragma once

#include "core/Contact.h"

#include <QStyledItemDelegate>

class ThemeManager;

// Рисует одну строку списка: заголовок группы или контакт.
// Все цвета и размеры берёт из темы.
class ContactListDelegate : public QStyledItemDelegate
{
    Q_OBJECT

public:
    explicit ContactListDelegate(const ThemeManager& themes, QObject* parent = nullptr);

    void paint(QPainter* painter, const QStyleOptionViewItem& option,
               const QModelIndex& index) const override;
    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override;

    // Имя иконки: конверт, если есть непрочитанное, иначе статус.
    static QString iconName(const Contact& contact);

private:
    void paintGroup(QPainter* painter, const QStyleOptionViewItem& option,
                    const QModelIndex& index) const;
    void paintContact(QPainter* painter, const QStyleOptionViewItem& option,
                      const Contact& contact) const;

    const ThemeManager& m_themes;
};
