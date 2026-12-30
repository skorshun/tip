# TIP: Telegram Internet Pager

Нативный клиент Telegram для Windows, macOS и Linux в духе мессенджеров 2005 года: узкий список контактов, окно с вкладками, ничего лишнего. C++20 и Qt Widgets, без браузера внутри.

> **Состояние:** этап 1 из 5. Окна работают с выдуманными контактами, к Telegram программа пока не подключается.

## Запуск на macOS

```bash
brew install cmake ninja qtbase qtsvg
cmake --preset debug
cmake --build --preset debug
open build/debug/src/tip.app
```

Тесты: `ctest --preset debug`. Другие системы и подробности: [docs/infrastructure.md](docs/infrastructure.md).

## Документация

Начни с [docs/README.md](docs/README.md). Чтобы разобраться в коде, открой [экскурсию по коду](docs/code-tour.md).

TIP — неофициальный клиент. Он не связан с Telegram и авторами QIP.
