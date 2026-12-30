# Ядро. Зависит только от Qt Core: про окна оно ничего не знает.
add_library(tip_core STATIC
    core/ChatService.h
    core/Contact.h
    core/FakeChatService.cpp
    core/FakeChatService.h
    core/GroupStore.cpp
    core/GroupStore.h
    core/Message.h
)
target_include_directories(tip_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(tip_core PUBLIC Qt6::Core)

# Окна и темы.
add_library(tip_ui STATIC
    theme/Theme.cpp
    theme/Theme.h
    theme/ThemeManager.cpp
    theme/ThemeManager.h
    ui/CaptionBar.cpp
    ui/CaptionBar.h
    ui/ChatTab.cpp
    ui/ChatTab.h
    ui/ChatWindow.cpp
    ui/ChatWindow.h
    ui/ContactFilterModel.cpp
    ui/ContactFilterModel.h
    ui/ContactListDelegate.cpp
    ui/ContactListDelegate.h
    ui/ContactListModel.cpp
    ui/ContactListModel.h
    ui/ContactListWindow.cpp
    ui/ContactListWindow.h
    ui/EmojiPicker.cpp
    ui/EmojiPicker.h
    ui/HistoryView.cpp
    ui/HistoryView.h
    ui/MessageFormatter.cpp
    ui/MessageFormatter.h
    ui/MessageInput.cpp
    ui/MessageInput.h
    ui/Smileys.cpp
    ui/Smileys.h
)
target_link_libraries(tip_ui PUBLIC tip_core Qt6::Widgets Qt6::Svg)

# Встроенные темы попадают внутрь программы по адресу :/themes/<id>/...
file(GLOB_RECURSE TIP_THEME_FILES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/themes/*)
list(FILTER TIP_THEME_FILES EXCLUDE REGEX "\\.DS_Store$")
qt_add_resources(tip_ui "themes"
    PREFIX "/themes"
    BASE ${PROJECT_SOURCE_DIR}/themes
    FILES ${TIP_THEME_FILES}
)

# Сама программа.
qt_add_executable(tip
    app/Application.cpp
    app/Application.h
    app/main.cpp
)
target_link_libraries(tip PRIVATE tip_ui)
set_target_properties(tip PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
    MACOSX_BUNDLE_BUNDLE_NAME "TIP"
    MACOSX_BUNDLE_GUI_IDENTIFIER "org.tip.messenger"
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
)
