# Защита готовой программы: если ошибка памяти всё же проскочит,
# приложение остановится, а не даст злоумышленнику выполнить свой код.
if(NOT CMAKE_BUILD_TYPE STREQUAL "Release")
    return()
endif()

if(MSVC)
    add_compile_options(/sdl /guard:cf)
    add_link_options(/guard:cf)
else()
    add_compile_options(-fstack-protector-strong -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=3)
    # Проверка границ в стандартной библиотеке: первая строка для GCC, вторая для Clang.
    add_compile_definitions(
        _GLIBCXX_ASSERTIONS
        _LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_FAST
    )
endif()
