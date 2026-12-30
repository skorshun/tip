#include "ui/EmojiPicker.h"

#include <QGridLayout>
#include <QToolButton>

EmojiPicker::EmojiPicker(QWidget* parent) : QFrame(parent, Qt::Popup)
{
    static const QStringList emojis{
        "🙂", "😀", "😂", "😉", "😊", "😍", "😘", //
        "😜", "😎", "🤔", "😐", "😏", "😴", "🥱", //
        "🙁", "😢", "😭", "😡", "😱", "😳", "🤢", //
        "😇", "😈", "🤓", "🥳", "🤗", "🤫", "🤦", //
        "👍", "👎", "👌", "👋", "👏", "🙏", "💪", //
        "❤️",  "💔", "🌹", "🍺", "🎵", "💣", "🔥", //
    };
    constexpr int columns = 7;

    auto* grid = new QGridLayout(this);
    grid->setContentsMargins(4, 4, 4, 4);
    grid->setSpacing(1);

    QFont font = this->font();
    font.setPixelSize(18);
    for (int i = 0; i < emojis.size(); ++i) {
        auto* button = new QToolButton;
        button->setText(emojis.at(i));
        button->setFont(font);
        button->setFixedSize(30, 28);
        grid->addWidget(button, i / columns, i % columns);
        connect(button, &QToolButton::clicked, this, [this, emoji = emojis.at(i)] {
            emit picked(emoji);
            close();
        });
    }
}

void EmojiPicker::showAbove(const QWidget* button)
{
    adjustSize();
    move(button->mapToGlobal(QPoint(0, -height() - 2)));
    show();
}
