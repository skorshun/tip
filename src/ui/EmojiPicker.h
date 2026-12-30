#pragma once

#include <QFrame>

class QToolButton;
class ThemeManager;

// Всплывающая таблица смайликов. Закрывается сама, если щёлкнуть мимо.
class EmojiPicker : public QFrame
{
    Q_OBJECT

public:
    explicit EmojiPicker(const ThemeManager& themes, QWidget* parent = nullptr);

    void showAbove(const QWidget* button);

signals:
    void picked(const QString& emoji);

private:
    void applyTheme();

    const ThemeManager& m_themes;
    QList<QToolButton*> m_buttons; // в том же порядке, что и Smileys::all()
};
