#pragma once

#include "core/ChatService.h"
#include "ui/ContactFilterModel.h"
#include "ui/ContactListModel.h"

#include <QWidget>

class QLabel;
class QMenu;
class QToolButton;
class QTreeView;
class ThemeManager;

// Главное окно: узкая полоска со списком контактов и кнопками внизу.
class ContactListWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ContactListWindow(ThemeManager& themes, QWidget* parent = nullptr);

    void setContacts(const QList<Contact>& contacts);
    void updateContact(const Contact& contact);
    void setConnectionState(ConnectionState state);

signals:
    void contactActivated(const Contact& contact);
    void closed();

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    QMenu* createMainMenu();
    void activateIndex(const QModelIndex& index);
    void setHideOffline(bool hide);
    void applyTheme();

    ThemeManager& m_themes;
    ContactListModel m_model;
    ContactFilterModel m_filter;
    QTreeView* m_view;
    QToolButton* m_menuButton;
    QToolButton* m_hideOfflineButton;
    QLabel* m_stateLabel;
};
