cmake_minimum_required(VERSION 3.25)
project(tip VERSION 0.1.0 DESCRIPTION "Telegram Internet Pager" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(TIP_SANITIZE "Ловить ошибки памяти (AddressSanitizer)" OFF)

find_package(Qt6 6.12 REQUIRED COMPONENTS Core Gui Widgets Svg Test)
qt_standard_project_setup()

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(TIP_SANITIZE)
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    endif()
endif()

add_subdirectory(src)
add_subdirectory(tools)

enable_testing()
add_subdirectory(tests)
