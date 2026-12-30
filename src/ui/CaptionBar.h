#pragma once

#include <QFrame>

class QLabel;
class QToolButton;
class ThemeManager;

// Свой заголовок окна: закрыть слева, «поверх всех окон» и «свернуть» справа.
// За него окно перетаскивают мышью.
class CaptionBar : public QFrame
{
    Q_OBJECT

public:
    explicit CaptionBar(ThemeManager& themes, QWidget* parent = nullptr);

    void setTitle(const QString& title);
    void setPinned(bool pinned);

signals:
    void closeClicked();
    void minimizeClicked();
    void pinToggled(bool pinned);

protected:
    void mousePressEvent(QMouseEvent* event) override;

private:
    void applyTheme();

    ThemeManager& m_themes;
    QLabel* m_title;
    QToolButton* m_closeButton;
    QToolButton* m_pinButton;
    QToolButton* m_minimizeButton;
};
