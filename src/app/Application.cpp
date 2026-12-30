#include "app/Application.h"

#include <QApplication>

Application::Application() : m_contactList(m_service, m_themes), m_chatWindow(m_service, m_themes)
{
    connect(&m_contactList, &ContactListWindow::contactActivated, &m_chatWindow,
            &ChatWindow::openChat);
    connect(&m_contactList, &ContactListWindow::closed, qApp, &QApplication::quit);
}

void Application::start()
{
    m_contactList.show();
    m_service.start();
}
