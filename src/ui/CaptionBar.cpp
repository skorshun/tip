#include "ui/CaptionBar.h"

#include "theme/ThemeManager.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QToolButton>
#include <QWindow>

CaptionBar::CaptionBar(ThemeManager& themes, QWidget* parent)
    : QFrame(parent), m_themes(themes), m_title(new QLabel), m_closeButton(new QToolButton),
      m_pinButton(new QToolButton), m_minimizeButton(new QToolButton)
{
    m_closeButton->setToolTip("Закрыть");
    m_pinButton->setToolTip("Поверх всех окон");
    m_pinButton->setCheckable(true);
    m_minimizeButton->setToolTip("Свернуть");
    m_title->setAttribute(Qt::WA_TransparentForMouseEvents); // чтобы тянуть окно и за текст

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(3, 2, 3, 2);
    layout->setSpacing(2);
    layout->addWidget(m_closeButton);
    layout->addWidget(m_title, 1);
    layout->addWidget(m_pinButton);
    layout->addWidget(m_minimizeButton);

    connect(m_closeButton, &QToolButton::clicked, this, &CaptionBar::closeClicked);
    connect(m_pinButton, &QToolButton::toggled, this, &CaptionBar::pinToggled);
    connect(m_minimizeButton, &QToolButton::clicked, this, &CaptionBar::minimizeClicked);
    connect(&m_themes, &ThemeManager::themeChanged, this, &CaptionBar::applyTheme);
    applyTheme();
}

void CaptionBar::setTitle(const QString& title)
{
    m_title->setText(title);
}

void CaptionBar::setPinned(bool pinned)
{
    m_pinButton->setChecked(pinned);
}

void CaptionBar::mousePressEvent(QMouseEvent* event)
{
    // Двигает окно сама система, поэтому это работает на всех ОС, включая Wayland.
    if (event->button() == Qt::LeftButton) {
        window()->windowHandle()->startSystemMove();
    }
}

void CaptionBar::applyTheme()
{
    const Theme& theme = m_themes.current();
    m_closeButton->setIcon(theme.icon("caption-close"));
    m_pinButton->setIcon(theme.icon("caption-pin"));
    m_minimizeButton->setIcon(theme.icon("caption-minimize"));
}
