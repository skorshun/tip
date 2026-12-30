# Инфраструктура

Сервера у TIP нет: программа общается с Telegram напрямую. Инфраструктура здесь — это сборка, проверки и выпуск.

## Что нужно

| Инструмент | Версия |
|---|---|
| Qt (модули Base и SVG) | 6.12 или новее |
| CMake | 3.25 или новее |
| Ninja | любая свежая |
| Компилятор с C++20 | Clang, GCC или MSVC |

### macOS

```bash
brew install cmake ninja qtbase qtsvg clang-format
```

### Windows и Linux

Поставь Qt 6.12 официальным установщиком и укажи путь к нему:

```bash
cmake --preset debug -DCMAKE_PREFIX_PATH=/путь/к/Qt/6.12.x/<компилятор>
```

На Windows запускай команды из «Developer PowerShell for VS». Для MSVC AddressSanitizer пока не включается, пресет `debug` соберёт обычную отладочную версию.

## Команды

| Задача | Команда |
|---|---|
| Настроить | `cmake --preset debug` |
| Собрать | `cmake --build --preset debug` |
| Проверить | `ctest --preset debug` |
| Отформатировать | `clang-format -i src/*/*.cpp src/*/*.h tests/*.cpp tools/*.cpp` |

В CLion достаточно открыть папку и включить пресет `debug`.

Пресет `debug` собирается с AddressSanitizer: он сразу показывает место ошибки памяти, но сильно увеличивает расход памяти. Измерять её нужно в `release`.

## CI

`.github/workflows/build.yml` собирает `release` и запускает тесты на Linux, macOS и Windows при каждом pull request и после слияния в `main`.

**Состояние:** файл написан, но ещё ни разу не запускался, потому что репозитория на GitHub пока нет.

## Секреты (этап 2)

`api_id` и `api_hash` получают на [my.telegram.org](https://my.telegram.org). В git они не попадают: локально лежат в файле `*.local.cmake` (он в `.gitignore`), в CI — в GitHub Secrets. Каждый, кто собирает TIP сам, берёт собственные ключи.

## Выпуск (позже)

| ОС | Формат | Что понадобится |
|---|---|---|
| macOS | `.dmg` | Подпись и нотаризация, платный аккаунт Apple Developer |
| Windows | установщик | Сертификат подписи, иначе предупреждение SmartScreen |
| Linux | AppImage или Flatpak | — |

Qt подключаем динамически: так проще выполнить условия LGPL.

## Замеры

| Дата | Сборка | Память (footprint) | RSS |
|---|---|---|---|
| 30.12.2026 | release, macOS arm64, выдуманные контакты, открыт только список | 38 МБ | 125 МБ |

После подключения TDLib цифры вырастут, замер нужно повторить.
