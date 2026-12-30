#include "app/Application.h"

#include <QApplication>

Application::Application() : m_contactList(m_themes), m_chatWindow(m_service, m_themes)
{
    connect(&m_service, &ChatService::connectionStateChanged, &m_contactList,
            &ContactListWindow::setConnectionState);
    connect(&m_service, &ChatService::contactsLoaded, &m_contactList,
            &ContactListWindow::setContacts);
    connect(&m_service, &ChatService::contactChanged, &m_contactList,
            &ContactListWindow::updateContact);

    connect(&m_contactList, &ContactListWindow::contactActivated, &m_chatWindow,
            &ChatWindow::openChat);
    connect(&m_contactList, &ContactListWindow::closed, qApp, &QApplication::quit);
}

void Application::start()
{
    m_contactList.show();
    m_service.start();
}
