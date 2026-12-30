cmake_minimum_required(VERSION 3.25)
project(tip VERSION 0.1.0 DESCRIPTION "Telegram Internet Pager" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # нужен линтеру

option(TIP_SANITIZE "Ловить ошибки памяти (AddressSanitizer)" OFF)
option(TIP_WERROR "Считать предупреждения ошибками (для CI)" OFF)

find_package(Qt6 6.12 REQUIRED COMPONENTS Core Gui Widgets Svg Test)
qt_standard_project_setup()

if(MSVC)
    add_compile_options(/W4 /utf-8)
    if(TIP_WERROR)
        add_compile_options(/WX)
    endif()
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor)
    if(TIP_WERROR)
        add_compile_options(-Werror)
    endif()
    if(TIP_SANITIZE)
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    endif()
endif()

include(cmake/Hardening.cmake)

add_subdirectory(src)
add_subdirectory(tools)

enable_testing()
add_subdirectory(tests)
