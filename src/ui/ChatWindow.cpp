#include "ui/ChatWindow.h"

#include "theme/ThemeManager.h"
#include "ui/ChatTab.h"
#include "ui/ContactListDelegate.h"

#include <QEvent>
#include <QSettings>
#include <QShortcut>
#include <QTabBar>
#include <QTabWidget>
#include <QVBoxLayout>

ChatWindow::ChatWindow(ChatService& service, ThemeManager& themes, QWidget* parent)
    : QWidget(parent), m_service(service), m_themes(themes), m_tabWidget(new QTabWidget)
{
    m_tabWidget->setTabsClosable(true);
    m_tabWidget->setMovable(true);
    m_tabWidget->setDocumentMode(true);
    m_tabWidget->tabBar()->setDrawBase(false); // без чёрной линии под вкладками

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_tabWidget);

    connect(m_tabWidget, &QTabWidget::tabCloseRequested, this, &ChatWindow::closeTab);
    connect(m_tabWidget, &QTabWidget::currentChanged, this, &ChatWindow::showCurrentTab);
    connect(new QShortcut(Qt::Key_Escape, this), &QShortcut::activated, this,
            [this] { closeTab(m_tabWidget->currentIndex()); });

    connect(&m_service, &ChatService::contactChanged, this, &ChatWindow::updateContact);
    connect(&m_service, &ChatService::messageAdded, this, &ChatWindow::addMessage);
    connect(&m_service, &ChatService::historyLoaded, this,
            [this](ContactId id, const QList<Message>& messages) {
                if (ChatTab* tab = m_tabs.value(id)) {
                    tab->addHistory(messages);
                }
            });
    connect(&m_themes, &ThemeManager::themeChanged, this, &ChatWindow::updateAllTabs);

    resize(500, 440);
    restoreGeometry(QSettings().value("chatWindow/geometry").toByteArray());
}

void ChatWindow::openChat(const Contact& contact)
{
    ChatTab* tab = m_tabs.value(contact.id);
    if (!tab) {
        tab = new ChatTab(contact, m_themes);
        m_tabs.insert(contact.id, tab);
        connect(tab, &ChatTab::sendRequested, &m_service, &ChatService::sendMessage);
        connect(tab, &ChatTab::closeRequested, this,
                [this, tab] { closeTab(m_tabWidget->indexOf(tab)); });
        m_tabWidget->addTab(tab, QString());
        updateTab(tab);
        m_service.requestHistory(contact.id);
    }

    m_tabWidget->setCurrentWidget(tab);
    show();
    raise();
    activateWindow();
    tab->focusInput();
}

void ChatWindow::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::ActivationChange) {
        markCurrentAsRead();
    }
    QWidget::changeEvent(event);
}

void ChatWindow::hideEvent(QHideEvent* event)
{
    QSettings().setValue("chatWindow/geometry", saveGeometry());
    QWidget::hideEvent(event);
}

void ChatWindow::updateContact(const Contact& contact)
{
    if (ChatTab* tab = m_tabs.value(contact.id)) {
        tab->setContact(contact);
        updateTab(tab);
    }
}

void ChatWindow::addMessage(const Message& message)
{
    if (ChatTab* tab = m_tabs.value(message.contactId)) {
        tab->addMessage(message);
        markCurrentAsRead();
    }
}

void ChatWindow::closeTab(int index)
{
    auto* tab = qobject_cast<ChatTab*>(m_tabWidget->widget(index));
    if (!tab) {
        return;
    }

    m_tabs.remove(tab->contact().id);
    m_tabWidget->removeTab(index);
    tab->deleteLater(); // удалится чуть позже, когда закончится обработка текущего события

    if (m_tabs.isEmpty()) {
        hide();
    }
}

void ChatWindow::showCurrentTab()
{
    if (ChatTab* tab = currentTab()) {
        setWindowTitle(tab->contact().name + " - Окно сообщений");
        tab->focusInput();
        markCurrentAsRead();
    }
}

// Прочитанным считаем только то, что человек действительно видит:
// вкладка открыта, а окно активно.
void ChatWindow::markCurrentAsRead()
{
    ChatTab* tab = currentTab();
    if (tab && isVisible() && isActiveWindow()) {
        m_service.markAsRead(tab->contact().id);
    }
}

void ChatWindow::updateTab(ChatTab* tab)
{
    const int index = m_tabWidget->indexOf(tab);
    const QString icon = ContactListDelegate::iconName(tab->contact());
    m_tabWidget->setTabText(index, tab->contact().name);
    m_tabWidget->setTabIcon(index, m_themes.current().icon(icon));
}

void ChatWindow::updateAllTabs()
{
    for (ChatTab* tab : std::as_const(m_tabs)) {
        updateTab(tab);
    }
}

ChatTab* ChatWindow::currentTab() const
{
    return qobject_cast<ChatTab*>(m_tabWidget->currentWidget());
}
