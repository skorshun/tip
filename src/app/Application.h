#pragma once

#include "core/FakeChatService.h"
#include "core/GroupStore.h"
#include "theme/ThemeManager.h"
#include "ui/ChatWindow.h"
#include "ui/ContactListWindow.h"

// Собирает программу из частей и соединяет их сигналами.
// Это единственное место, где известно, какой именно ChatService используется.
class Application : public QObject
{
    Q_OBJECT

public:
    Application();

    void start();

private:
    // Порядок важен: окна пользуются сервисом и темами, поэтому создаются после них.
    ThemeManager m_themes;
    FakeChatService m_service;
    GroupStore m_groups;
    ContactListWindow m_contactList;
    ChatWindow m_chatWindow;
};
