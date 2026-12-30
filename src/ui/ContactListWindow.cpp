#include "ui/ContactListWindow.h"

#include "theme/ThemeManager.h"
#include "ui/ContactListDelegate.h"

#include <QActionGroup>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include <QShortcut>
#include <QToolButton>
#include <QTreeView>
#include <QVBoxLayout>

ContactListWindow::ContactListWindow(ThemeManager& themes, QWidget* parent)
    : QWidget(parent), m_themes(themes), m_view(new QTreeView), m_menuButton(new QToolButton),
      m_hideOfflineButton(new QToolButton), m_stateLabel(new QLabel)
{
    setWindowTitle("TIP");

    m_filter.setSourceModel(&m_model);
    m_view->setModel(&m_filter);
    m_view->setItemDelegate(new ContactListDelegate(m_themes, m_view));
    m_view->setHeaderHidden(true);
    m_view->setIndentation(0);
    m_view->setRootIsDecorated(false);
    m_view->setExpandsOnDoubleClick(false);
    m_view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_menuButton->setText("TIP");
    m_menuButton->setMenu(createMainMenu());
    m_menuButton->setPopupMode(QToolButton::InstantPopup);

    m_hideOfflineButton->setCheckable(true);
    m_hideOfflineButton->setToolTip("Скрыть тех, кто не в сети");

    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(2);
    buttons->addWidget(m_menuButton);
    buttons->addWidget(m_hideOfflineButton);
    buttons->addStretch();
    buttons->addWidget(m_stateLabel);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(3, 3, 3, 3);
    layout->setSpacing(3);
    layout->addWidget(m_view);
    layout->addLayout(buttons);

    // Группа раскрывается одним щелчком, чат открывается двойным щелчком или Enter.
    connect(m_view, &QTreeView::clicked, this, [this](const QModelIndex& index) {
        if (index.data(ContactListModel::IsGroupRole).toBool()) {
            m_view->setExpanded(index, !m_view->isExpanded(index));
        }
    });
    connect(m_view, &QTreeView::doubleClicked, this, &ContactListWindow::activateIndex);
    connect(new QShortcut(Qt::Key_Return, m_view), &QShortcut::activated, this,
            [this] { activateIndex(m_view->currentIndex()); });

    connect(m_hideOfflineButton, &QToolButton::toggled, this, &ContactListWindow::setHideOffline);
    connect(&m_themes, &ThemeManager::themeChanged, this, &ContactListWindow::applyTheme);

    resize(210, 520);
    const QSettings settings;
    restoreGeometry(settings.value("contactList/geometry").toByteArray());
    m_hideOfflineButton->setChecked(settings.value("contactList/hideOffline").toBool());
    setConnectionState(ConnectionState::Offline);
    applyTheme();
}

void ContactListWindow::setContacts(const QList<Contact>& contacts)
{
    m_model.setContacts(contacts);
    m_view->expandAll();
}

void ContactListWindow::updateContact(const Contact& contact)
{
    m_model.updateContact(contact);
}

void ContactListWindow::setConnectionState(ConnectionState state)
{
    switch (state) {
    case ConnectionState::Offline:
        m_stateLabel->setText("Не в сети");
        break;
    case ConnectionState::Connecting:
        m_stateLabel->setText("Подключение…");
        break;
    case ConnectionState::Online:
        m_stateLabel->setText("В сети");
        break;
    }
}

void ContactListWindow::closeEvent(QCloseEvent* event)
{
    QSettings().setValue("contactList/geometry", saveGeometry());
    event->accept();
    emit closed();
}

QMenu* ContactListWindow::createMainMenu()
{
    auto* menu = new QMenu(this);

    QMenu* themesMenu = menu->addMenu("Тема");
    auto* group = new QActionGroup(themesMenu); // отмечена может быть только одна тема
    const auto& themes = m_themes.themes();
    for (auto it = themes.begin(); it != themes.end(); ++it) {
        QAction* action = themesMenu->addAction(it->name());
        action->setCheckable(true);
        action->setChecked(it.key() == m_themes.currentId());
        group->addAction(action);
        connect(action, &QAction::triggered, this,
                [this, id = it.key()] { m_themes.setTheme(id); });
    }

    // NoRole: иначе macOS унесёт эти пункты в системное меню.
    QAction* about = menu->addAction("О программе", this, [this] {
        QMessageBox::about(this, "TIP",
                           "TIP " + QCoreApplication::applicationVersion() +
                               "\nTelegram Internet Pager\n\nНеофициальный клиент Telegram.");
    });
    about->setMenuRole(QAction::NoRole);

    menu->addSeparator();
    QAction* quit = menu->addAction("Выход", this, &QWidget::close);
    quit->setMenuRole(QAction::NoRole);
    return menu;
}

void ContactListWindow::activateIndex(const QModelIndex& index)
{
    if (index.isValid() && !index.data(ContactListModel::IsGroupRole).toBool()) {
        emit contactActivated(index.data(ContactListModel::ContactRole).value<Contact>());
    }
}

void ContactListWindow::setHideOffline(bool hide)
{
    m_filter.setHideOffline(hide);
    QSettings().setValue("contactList/hideOffline", hide);
}

void ContactListWindow::applyTheme()
{
    const Theme& theme = m_themes.current();
    m_menuButton->setIcon(theme.icon("app"));
    m_menuButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_hideOfflineButton->setIcon(theme.icon("status-offline"));
    m_view->doItemsLayout(); // высота строк в новой теме может быть другой
}
