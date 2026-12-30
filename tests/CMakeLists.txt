# Один файл tst_*.cpp = одна тестовая программа.
function(tip_add_test name)
    qt_add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE tip_ui Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

tip_add_test(tst_chat)
tip_add_test(tst_contactlist)
tip_add_test(tst_theme)
