#include "ui/ContactListWindow.h"

#include "theme/ThemeManager.h"
#include "ui/CaptionBar.h"
#include "ui/ContactListDelegate.h"

#include <QActionGroup>
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include <QShortcut>
#include <QSizeGrip>
#include <QToolButton>
#include <QTreeView>
#include <QVBoxLayout>

namespace {

QToolButton* createToolButton(const QString& toolTip, bool isCheckable = false)
{
    auto* button = new QToolButton;
    button->setToolTip(toolTip);
    button->setCheckable(isCheckable);
    return button;
}

} // namespace

ContactListWindow::ContactListWindow(ChatService& service, GroupStore& groups, ThemeManager& themes,
                                     QWidget* parent)
    // Рамку и заголовок рисуем сами, поэтому на всех ОС окно выглядит одинаково.
    : QWidget(parent, Qt::Window | Qt::FramelessWindowHint | Qt::WindowMinimizeButtonHint),
      m_service(service), m_groups(groups), m_themes(themes), m_model(groups),
      m_caption(new CaptionBar(themes)), m_view(new QTreeView),
      m_hideOfflineButton(createToolButton("Скрыть тех, кто не в сети", true)),
      m_showGroupsButton(createToolButton("Показывать группы", true)),
      m_newGroupButton(createToolButton("Создать группу")),
      m_aboutButton(createToolButton("О программе")),
      m_menuButton(createToolButton("Главное меню")), m_stateIcon(new QLabel),
      m_stateText(new QLabel)
{
    setObjectName("contactListWindow");
    setAttribute(Qt::WA_StyledBackground); // иначе рамка из style.qss не нарисуется
    setWindowTitle("TIP");
    m_caption->setTitle("TIP");

    setUpView();

    m_menuButton->setObjectName("menuButton");
    m_menuButton->setMenu(createMainMenu());
    m_menuButton->setPopupMode(QToolButton::InstantPopup);
    m_menuButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    auto* statePanel = new QFrame;
    statePanel->setObjectName("statePanel");
    auto* stateLayout = new QHBoxLayout(statePanel);
    stateLayout->setContentsMargins(4, 2, 4, 2);
    stateLayout->addStretch();
    stateLayout->addWidget(m_stateIcon);
    stateLayout->addWidget(m_stateText);
    stateLayout->addStretch();

    // За уголок справа внизу окно меняет размер.
    auto* bottomRow = new QHBoxLayout;
    bottomRow->setSpacing(2);
    bottomRow->addWidget(statePanel, 1);
    bottomRow->addWidget(new QSizeGrip(this), 0, Qt::AlignBottom);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(3, 3, 3, 3);
    layout->setSpacing(2);
    layout->addWidget(m_caption);
    layout->addWidget(createToolBar());
    layout->addWidget(m_view, 1);
    layout->addWidget(m_menuButton);
    layout->addLayout(bottomRow);

    connect(m_caption, &CaptionBar::closeClicked, this, &QWidget::close);
    connect(m_caption, &CaptionBar::minimizeClicked, this, &QWidget::showMinimized);
    connect(m_caption, &CaptionBar::pinToggled, this, &ContactListWindow::setPinned);
    connect(m_hideOfflineButton, &QToolButton::toggled, this, &ContactListWindow::setHideOffline);
    connect(m_showGroupsButton, &QToolButton::toggled, this, &ContactListWindow::setShowGroups);
    connect(m_newGroupButton, &QToolButton::clicked, this, &ContactListWindow::askNewGroup);
    connect(m_aboutButton, &QToolButton::clicked, this, &ContactListWindow::showAbout);
    connect(&m_themes, &ThemeManager::themeChanged, this, &ContactListWindow::applyTheme);
    connectService();

    setConnectionState(ConnectionState::Offline);
    restoreSettings();
    applyTheme();
}

QWidget* ContactListWindow::createToolBar()
{
    auto* toolBar = new QWidget;
    auto* layout = new QHBoxLayout(toolBar);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(1);
    layout->addWidget(m_hideOfflineButton);
    layout->addWidget(m_showGroupsButton);
    layout->addWidget(m_newGroupButton);
    layout->addWidget(m_aboutButton);
    layout->addStretch();
    return toolBar;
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

    menu->addAction("Создать группу…", this, &ContactListWindow::askNewGroup);
    menu->addSeparator();

    // NoRole: иначе macOS унесёт эти пункты в системное меню.
    menu->addAction("О программе", this, &ContactListWindow::showAbout)
        ->setMenuRole(QAction::NoRole);
    menu->addAction("Выход", this, &QWidget::close)->setMenuRole(QAction::NoRole);
    return menu;
}

void ContactListWindow::setUpView()
{
    m_filter.setSourceModel(&m_model);
    m_view->setModel(&m_filter);
    m_view->setItemDelegate(new ContactListDelegate(m_themes, m_view));
    m_view->setHeaderHidden(true);
    m_view->setIndentation(0);
    m_view->setRootIsDecorated(false);
    m_view->setExpandsOnDoubleClick(false);
    m_view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_view->setContextMenuPolicy(Qt::CustomContextMenu);

    // CopyAction: при MoveAction список сам удалил бы строку, не дожидаясь GroupStore.
    m_view->setDragDropMode(QAbstractItemView::DragDrop);
    m_view->setDefaultDropAction(Qt::CopyAction);

    // Группа раскрывается одним щелчком, чат открывается двойным щелчком или Enter.
    connect(m_view, &QTreeView::clicked, this, &ContactListWindow::toggleGroup);
    connect(m_view, &QTreeView::doubleClicked, this, &ContactListWindow::activateIndex);
    connect(new QShortcut(Qt::Key_Return, m_view), &QShortcut::activated, this,
            [this] { activateIndex(m_view->currentIndex()); });
    connect(m_view, &QWidget::customContextMenuRequested, this,
            &ContactListWindow::showContextMenu);

    // Новые строки Qt показывает свёрнутыми, поэтому раскрываем их сами.
    connect(&m_filter, &QAbstractItemModel::rowsInserted, this, &ContactListWindow::expandGroups);
}

void ContactListWindow::connectService()
{
    connect(&m_service, &ChatService::connectionStateChanged, this,
            &ContactListWindow::setConnectionState);
    connect(&m_service, &ChatService::contactsLoaded, &m_model, &ContactListModel::setContacts);
    connect(&m_service, &ChatService::contactChanged, &m_model, &ContactListModel::updateContact);

    // QueuedConnection: список перестроится, только когда закончится само перетаскивание.
    connect(&m_model, &ContactListModel::contactDropped, &m_groups, &GroupStore::moveContact,
            Qt::QueuedConnection);
}

void ContactListWindow::restoreSettings()
{
    resize(220, 560);
    const QSettings settings;
    restoreGeometry(settings.value("contactList/geometry").toByteArray());
    m_hideOfflineButton->setChecked(settings.value("contactList/hideOffline").toBool());
    m_showGroupsButton->setChecked(settings.value("contactList/showGroups", true).toBool());
    m_caption->setPinned(settings.value("contactList/pinned").toBool());

    const QVariantList collapsed = settings.value("contactList/collapsedGroups").toList();
    for (const QVariant& id : collapsed) {
        m_collapsedGroups.insert(id.toInt());
    }
}

void ContactListWindow::closeEvent(QCloseEvent* event)
{
    QVariantList collapsed;
    for (const GroupId id : std::as_const(m_collapsedGroups)) {
        collapsed.append(id);
    }
    QSettings settings;
    settings.setValue("contactList/geometry", saveGeometry());
    settings.setValue("contactList/collapsedGroups", collapsed);
    event->accept();
    emit closed();
}

void ContactListWindow::setConnectionState(ConnectionState state)
{
    m_state = state;
    QString icon;
    switch (state) {
    case ConnectionState::Offline:
        m_stateText->setText("Не в сети");
        icon = "status-offline";
        break;
    case ConnectionState::Connecting:
        m_stateText->setText("Подключение…");
        icon = "status-recently";
        break;
    case ConnectionState::Online:
        m_stateText->setText("В сети");
        icon = "status-online";
        break;
    }
    m_stateIcon->setPixmap(m_themes.current().icon(icon).pixmap(QSize(16, 16), devicePixelRatio()));
}

void ContactListWindow::setPinned(bool pinned)
{
    // Смена этого флага прячет окно, поэтому показываем его снова.
    const bool wasVisible = isVisible();
    setWindowFlag(Qt::WindowStaysOnTopHint, pinned);
    if (wasVisible) {
        show();
    }
    QSettings().setValue("contactList/pinned", pinned);
}

void ContactListWindow::setHideOffline(bool hide)
{
    m_filter.setHideOffline(hide);
    QSettings().setValue("contactList/hideOffline", hide);
}

void ContactListWindow::setShowGroups(bool show)
{
    m_model.setGrouping(show ? ContactListModel::Grouping::ByGroup
                             : ContactListModel::Grouping::ByStatus);
    QSettings().setValue("contactList/showGroups", show);
}

void ContactListWindow::activateIndex(const QModelIndex& index)
{
    if (index.isValid() && !index.data(ContactListModel::IsGroupRole).toBool()) {
        emit contactActivated(index.data(ContactListModel::ContactRole).value<Contact>());
    }
}

void ContactListWindow::toggleGroup(const QModelIndex& index)
{
    if (!index.data(ContactListModel::IsGroupRole).toBool()) {
        return;
    }
    const GroupId id = index.data(ContactListModel::GroupIdRole).toInt();
    if (m_view->isExpanded(index)) {
        m_collapsedGroups.insert(id);
    } else {
        m_collapsedGroups.remove(id);
    }
    expandGroups();
}

void ContactListWindow::expandGroups()
{
    for (int row = 0; row < m_filter.rowCount(); ++row) {
        const QModelIndex group = m_filter.index(row, 0);
        const GroupId id = group.data(ContactListModel::GroupIdRole).toInt();
        m_view->setExpanded(group, !m_collapsedGroups.contains(id));
    }
}

void ContactListWindow::showContextMenu(QPoint position)
{
    const QModelIndex index = m_view->indexAt(position);
    QMenu menu;

    if (index.data(ContactListModel::IsGroupRole).toBool()) {
        if (!index.data(ContactListModel::ByStatusRole).toBool()) {
            addGroupActions(menu, index.data(ContactListModel::GroupIdRole).toInt(),
                            index.data().toString());
        }
    } else if (index.isValid()) {
        addContactActions(menu, index.data(ContactListModel::ContactRole).value<Contact>());
    }

    if (!menu.isEmpty()) {
        menu.addSeparator();
    }
    menu.addAction("Создать группу…", this, &ContactListWindow::askNewGroup);
    menu.exec(m_view->viewport()->mapToGlobal(position));
}

void ContactListWindow::addContactActions(QMenu& menu, const Contact& contact)
{
    menu.addAction("Отправить сообщение", this,
                   [this, contact] { emit contactActivated(contact); });
    menu.addAction("Скопировать UIN", this,
                   [contact] { QApplication::clipboard()->setText(QString::number(contact.id)); });

    QMenu* moveMenu = menu.addMenu("Переместить в группу");
    for (const ContactGroup& group : m_groups.groups()) {
        QAction* action = moveMenu->addAction(group.name, this, [this, contact, id = group.id] {
            m_groups.moveContact(contact.id, id);
        });
        action->setEnabled(group.id != m_groups.groupOf(contact.id));
    }
}

void ContactListWindow::addGroupActions(QMenu& menu, GroupId groupId, const QString& name)
{
    if (groupId == generalGroupId) {
        return; // общую группу нельзя ни переименовать, ни удалить
    }
    menu.addAction("Переименовать…", this, [this, groupId, name] {
        bool accepted = false;
        const QString newName = QInputDialog::getText(
            this, "Группа", "Новое название:", QLineEdit::Normal, name, &accepted);
        if (accepted) {
            m_groups.renameGroup(groupId, newName);
        }
    });
    menu.addAction("Удалить", this, [this, groupId, name] {
        const auto answer = QMessageBox::question(
            this, "Группа",
            QStringLiteral("Удалить группу «%1»?\nКонтакты останутся и переедут в общую группу.")
                .arg(name));
        if (answer == QMessageBox::Yes) {
            m_groups.removeGroup(groupId);
        }
    });
}

void ContactListWindow::askNewGroup()
{
    bool accepted = false;
    const QString name = QInputDialog::getText(
        this, "Группа", "Название новой группы:", QLineEdit::Normal, QString(), &accepted);
    if (accepted) {
        m_groups.createGroup(name);
    }
}

void ContactListWindow::showAbout()
{
    QMessageBox::about(this, "TIP",
                       "TIP " + QCoreApplication::applicationVersion() +
                           "\nTelegram Internet Pager\n\nНеофициальный клиент Telegram.");
}

void ContactListWindow::applyTheme()
{
    const Theme& theme = m_themes.current();
    m_hideOfflineButton->setIcon(theme.icon("status-online"));
    m_showGroupsButton->setIcon(theme.icon("groups"));
    m_newGroupButton->setIcon(theme.icon("group-new"));
    m_aboutButton->setIcon(theme.icon("about"));
    m_menuButton->setIcon(theme.icon("app"));
    setConnectionState(m_state);
    m_view->doItemsLayout(); // высота строк в новой теме может быть другой
}
