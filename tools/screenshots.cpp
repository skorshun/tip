// Сохраняет картинки окон во всех темах. Удобно для проверки скинов.
#include "core/FakeChatService.h"
#include "theme/ThemeManager.h"
#include "ui/ChatWindow.h"
#include "ui/ContactListWindow.h"

#include <QApplication>
#include <QDir>
#include <QStandardPaths>
#include <QTimer>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QStandardPaths::setTestModeEnabled(true); // не трогаем настоящие настройки
    QApplication::setOrganizationName("tip-screenshots");
    QApplication::setApplicationName("tip-screenshots");
    QApplication::setStyle("Fusion");

    const QDir output(app.arguments().value(1, "."));
    ThemeManager themes;
    FakeChatService service;
    ContactListWindow contactList(themes);
    ChatWindow chatWindow(service, themes);

    QObject::connect(&service, &ChatService::contactChanged, &contactList,
                     &ContactListWindow::updateContact);
    QObject::connect(&service, &ChatService::connectionStateChanged, &contactList,
                     &ContactListWindow::setConnectionState);
    QObject::connect(&service, &ChatService::contactsLoaded, &contactList,
                     [&](const QList<Contact>& contacts) {
                         contactList.setContacts(contacts);
                         chatWindow.openChat(contacts.at(1));
                         chatWindow.openChat(contacts.at(0));
                     });

    // К этому моменту контакты и история уже загружены.
    QTimer::singleShot(1500, &app, [&] {
        const QStringList ids = themes.themes().keys();
        for (const QString& id : ids) {
            themes.setTheme(id);
            QApplication::processEvents();
            contactList.grab().save(output.filePath(id + "-contacts.png"));
            chatWindow.grab().save(output.filePath(id + "-chat.png"));
        }
        QApplication::quit();
    });

    contactList.show();
    service.start();
    return QApplication::exec();
}
