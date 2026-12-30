#include "app/Application.h"

#include <QApplication>
#include <QStandardPaths>

namespace {

QString groupsFile()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/groups.json";
}

} // namespace

Application::Application()
    : m_groups(groupsFile()), m_contactList(m_service, m_groups, m_themes),
      m_chatWindow(m_service, m_themes)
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
