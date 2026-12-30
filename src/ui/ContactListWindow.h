#pragma once

#include "core/ChatService.h"
#include "ui/ContactFilterModel.h"
#include "ui/ContactListModel.h"

#include <QSet>
#include <QWidget>

class CaptionBar;
class QLabel;
class QMenu;
class QToolButton;
class QTreeView;
class ThemeManager;

// Главное окно: узкая полоска со списком контактов.
class ContactListWindow : public QWidget
{
    Q_OBJECT

public:
    ContactListWindow(ChatService& service, GroupStore& groups, ThemeManager& themes,
                      QWidget* parent = nullptr);

signals:
    void contactActivated(const Contact& contact);
    void closed();

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    QWidget* createToolBar();
    QMenu* createMainMenu();
    void setUpView();
    void connectService();
    void restoreSettings();

    void setConnectionState(ConnectionState state);
    void setPinned(bool pinned);
    void setHideOffline(bool hide);
    void setShowGroups(bool show);

    void activateIndex(const QModelIndex& index);
    void toggleGroup(const QModelIndex& index);
    void expandGroups();
    void showContextMenu(QPoint position);
    void addContactActions(QMenu& menu, const Contact& contact);
    void addGroupActions(QMenu& menu, GroupId groupId, const QString& name);
    void askNewGroup();
    void showAbout();
    void applyTheme();

    ChatService& m_service;
    GroupStore& m_groups;
    ThemeManager& m_themes;
    ContactListModel m_model;
    ContactFilterModel m_filter;
    QSet<GroupId> m_collapsedGroups;

    CaptionBar* m_caption;
    QTreeView* m_view;
    QToolButton* m_hideOfflineButton;
    QToolButton* m_showGroupsButton;
    QToolButton* m_newGroupButton;
    QToolButton* m_aboutButton;
    QToolButton* m_menuButton;
    QLabel* m_stateIcon;
    QLabel* m_stateText;
    ConnectionState m_state = ConnectionState::Offline;
};
