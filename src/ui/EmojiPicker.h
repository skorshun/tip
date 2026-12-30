#pragma once

#include <QFrame>

// Всплывающая таблица смайликов. Закрывается сама, если щёлкнуть мимо.
class EmojiPicker : public QFrame
{
    Q_OBJECT

public:
    explicit EmojiPicker(QWidget* parent = nullptr);

    void showAbove(const QWidget* button);

signals:
    void picked(const QString& emoji);
};
