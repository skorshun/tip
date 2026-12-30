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

Нужны Xcode Command Line Tools (`xcode-select --install`) и [Homebrew](https://brew.sh). Остальное делает одна команда:

```bash
scripts/setup.sh
```

Она ставит зависимости из `Brewfile`, включает проверки при коммите, собирает проект и запускает тесты. Её можно запускать повторно, уже установленное она не обновляет.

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
| Отформатировать | `scripts/format.sh` |
| Проверить всё перед push | `scripts/check.sh` |
| Проверить под Linux | `scripts/check-linux.sh` |

В CLion достаточно открыть папку и включить пресет `debug`.

Пресет `debug` собирается с AddressSanitizer: он сразу показывает место ошибки памяти, но сильно увеличивает расход памяти. Измерять её нужно в `release`.

## Docker: проверка под Linux

`scripts/check-linux.sh` повторяет на своём компьютере обе Linux-задачи из CI: сборку GCC с тестами и задачу «качество». Нужен запущенный Docker Desktop.

```mermaid
flowchart LR
    code["Код проекта, только чтение"] --> container
    subgraph container["Контейнер tip-linux: Ubuntu 24.04, Qt 6.12"]
        copy[Рабочая копия] --> gcc["GCC, release, тесты"]
        copy --> clang["Clang, debug, утечки, линтер"]
    end
    container <--> volume["Том tip-linux-build: сборка между запусками"]
```

- Первый запуск долгий: собирается образ с Qt. Дальше быстро.
- Для разработки Docker не нужен: TIP — программа с окнами, запускаем её прямо на Mac. Почему так: [ADR 0009](adr/0009-native-dev-docker-for-linux.md).
- Версии Qt и `aqtinstall` указаны и в `docker/linux.Dockerfile`, и в `.github/workflows/build.yml`. Меняем вместе.
- На Mac с Apple Silicon контейнер работает на ARM, а CI — на x86. Поэтому CI остаётся последним словом.
- Удалить всё: `docker image rm tip-linux && docker volume rm tip-linux-build`.

## CI

`.github/workflows/build.yml` собирает `release` и запускает тесты. Рядом с ним идёт задача «качество», а CodeQL работает отдельно в фоне: [quality.md](quality.md).

| Когда | Где | Ждать? |
|---|---|---|
| Pull request | Linux и Windows | Да, перед слиянием |
| После слияния в `main` | Linux, Windows и macOS | Нет, смотрим, только если упало |
| Изменились только `.md` | Не запускается | Нет |

Очередь на macOS у GitHub бывает долгой, поэтому на Mac проверяем локально до push.

**Состояние на 30.12.2026**

| ОС | Результат |
|---|---|
| Linux | Сборка и тесты проходят |
| macOS | Сборка и тесты проходят |
| Windows | Сборка и тесты проходят |

Установщик Qt (`aqtinstall`) временно берём из master с закреплённым коммитом: в версии 3.3.0 нет поддержки Qt 6.12 для Windows. По той же причине закреплён Python 3.14: для 3.15 на Windows нет нужных пакетов.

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
