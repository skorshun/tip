# Снимает окна во всех темах: tip_screenshots <папка>
qt_add_executable(tip_screenshots screenshots.cpp)
target_link_libraries(tip_screenshots PRIVATE tip_ui)
