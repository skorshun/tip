#include "ui/EmojiPicker.h"

#include "theme/ThemeManager.h"
#include "ui/Smileys.h"

#include <QGridLayout>
#include <QToolButton>

EmojiPicker::EmojiPicker(const ThemeManager& themes, QWidget* parent)
    : QFrame(parent, Qt::Popup), m_themes(themes)
{
    constexpr int columns = 7;
    auto* grid = new QGridLayout(this);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setSpacing(1);

    for (const Smiley& smiley : Smileys::all()) {
        auto* button = new QToolButton;
        button->setToolTip(smiley.toolTip);
        button->setIconSize({24, 24});
        const int index = static_cast<int>(m_buttons.size());
        grid->addWidget(button, index / columns, index % columns);
        m_buttons.append(button);
        connect(button, &QToolButton::clicked, this, [this, emoji = smiley.emoji] {
            emit picked(emoji);
            close();
        });
    }

    connect(&m_themes, &ThemeManager::themeChanged, this, &EmojiPicker::applyTheme);
    applyTheme();
}

void EmojiPicker::showAbove(const QWidget* button)
{
    adjustSize();
    move(button->mapToGlobal(QPoint(0, -height() - 2)));
    show();
}

void EmojiPicker::applyTheme()
{
    for (qsizetype i = 0; i < m_buttons.size(); ++i) {
        const QString icon = Smileys::iconName(Smileys::all().at(i));
        m_buttons.at(i)->setIcon(m_themes.current().icon(icon));
    }
}
