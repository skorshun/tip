#include "ui/ContactListDelegate.h"

#include "theme/ThemeManager.h"
#include "ui/ContactListModel.h"

#include <QPainter>

namespace {

QString statusColorKey(ContactStatus status)
{
    switch (status) {
    case ContactStatus::Online:
        return "contactOnline";
    case ContactStatus::Recently:
        return "contactRecently";
    case ContactStatus::Offline:
        break;
    }
    return "contactOffline";
}

// Треугольник слева от названия группы: вниз, если раскрыта, вправо, если свёрнута.
QPolygonF groupArrow(QPointF center, bool isOpen)
{
    if (isOpen) {
        return {{center + QPointF(-4, -2), center + QPointF(4, -2), center + QPointF(0, 3)}};
    }
    return {{center + QPointF(-2, -4), center + QPointF(3, 0), center + QPointF(-2, 4)}};
}

} // namespace

ContactListDelegate::ContactListDelegate(const ThemeManager& themes, QObject* parent)
    : QStyledItemDelegate(parent), m_themes(themes)
{
}

QString ContactListDelegate::iconName(const Contact& contact)
{
    if (contact.unreadCount > 0) {
        return "message";
    }
    switch (contact.status) {
    case ContactStatus::Online:
        return "status-online";
    case ContactStatus::Recently:
        return "status-recently";
    case ContactStatus::Offline:
        break;
    }
    return "status-offline";
}

void ContactListDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option,
                                const QModelIndex& index) const
{
    painter->save();
    if (index.data(ContactListModel::IsGroupRole).toBool()) {
        paintGroup(painter, option, index);
    } else {
        paintContact(painter, option, index.data(ContactListModel::ContactRole).value<Contact>());
    }
    painter->restore();
}

QSize ContactListDelegate::sizeHint(const QStyleOptionViewItem& option,
                                    const QModelIndex& index) const
{
    const bool isGroup = index.data(ContactListModel::IsGroupRole).toBool();
    const int height = m_themes.current().metric(isGroup ? "groupRowHeight" : "contactRowHeight");
    return {option.rect.width(), height};
}

void ContactListDelegate::paintGroup(QPainter* painter, const QStyleOptionViewItem& option,
                                     const QModelIndex& index) const
{
    const Theme& theme = m_themes.current();
    const int padding = theme.metric("padding");
    const QRect row = option.rect;
    const QString title = index.data(ContactListModel::TitleRole).toString();

    QFont font = theme.font();
    font.setBold(true);
    painter->setFont(font);

    // «В сети - 9»: по центру, с линиями по бокам.
    if (index.data(ContactListModel::ByStatusRole).toBool()) {
        const int textWidth = QFontMetrics(font).horizontalAdvance(title) + padding * 2;
        const int lineWidth = (row.width() - textWidth) / 2 - padding;
        const int y = row.center().y() + 1;
        painter->setPen(theme.color("border"));
        painter->drawLine(row.left() + padding, y, row.left() + padding + lineWidth, y);
        painter->drawLine(row.right() - padding - lineWidth, y, row.right() - padding, y);
        painter->setPen(theme.color("groupText"));
        painter->drawText(row, Qt::AlignCenter, title);
        return;
    }

    const bool isOpen = option.state.testFlag(QStyle::State_Open);
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(Qt::NoPen);
    painter->setBrush(theme.color("groupArrow"));
    painter->drawPolygon(
        groupArrow(QPointF(row.left() + padding + 5, row.center().y() + 0.5), isOpen));

    painter->setPen(theme.color("groupText"));
    painter->drawText(row.adjusted(padding * 2 + 10, 0, -padding, 0), Qt::AlignVCenter, title);
}

void ContactListDelegate::paintContact(QPainter* painter, const QStyleOptionViewItem& option,
                                       const Contact& contact) const
{
    const Theme& theme = m_themes.current();
    const int padding = theme.metric("padding");
    const int iconSize = theme.metric("iconSize");
    const QRect row = option.rect;

    const bool isSelected = option.state.testFlag(QStyle::State_Selected);
    if (isSelected) {
        QLinearGradient gradient(row.topLeft(), row.bottomLeft());
        gradient.setColorAt(0, theme.color("selection"));
        gradient.setColorAt(1, theme.color("selectionEnd"));
        painter->fillRect(row, gradient);
    }

    const QRect iconRect(row.left() + padding * 2, row.center().y() - iconSize / 2 + 1, iconSize,
                         iconSize);
    theme.icon(iconName(contact)).paint(painter, iconRect);

    QFont font = theme.font();
    font.setBold(contact.unreadCount > 0);
    painter->setFont(font);
    painter->setPen(theme.color(isSelected ? "selectionText" : statusColorKey(contact.status)));

    const QRect textRect = row.adjusted(padding * 3 + iconSize, 0, -padding, 0);
    const QString name =
        QFontMetrics(font).elidedText(contact.name, Qt::ElideRight, textRect.width());
    painter->drawText(textRect, Qt::AlignVCenter, name);
}
