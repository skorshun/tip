#pragma once

#include "core/ChatService.h"

#include <QHash>
#include <QWidget>

class ChatTab;
class QTabWidget;
class ThemeManager;

// Окно сообщений: по вкладке на каждого собеседника.
class ChatWindow : public QWidget
{
    Q_OBJECT

public:
    ChatWindow(ChatService& service, ThemeManager& themes, QWidget* parent = nullptr);

    void openChat(const Contact& contact);

protected:
    void changeEvent(QEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private:
    void updateContact(const Contact& contact);
    void addMessage(const Message& message);
    void closeTab(int index);
    void showCurrentTab();
    void markCurrentAsRead();
    void updateTab(ChatTab* tab);
    void updateAllTabs();
    ChatTab* currentTab() const;

    ChatService& m_service;
    ThemeManager& m_themes;
    QTabWidget* m_tabWidget;
    QHash<ContactId, ChatTab*> m_tabs;
};
