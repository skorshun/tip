# TIP: Telegram Internet Pager

[![Сборка](https://github.com/skorshun/tip/actions/workflows/build.yml/badge.svg)](https://github.com/skorshun/tip/actions/workflows/build.yml)

Нативный клиент Telegram для Windows, macOS и Linux в духе QIP 2005: узкий список контактов, окно с вкладками, ничего лишнего. C++20 и Qt 6 Widgets, без браузера внутри.

> **Проект в начале пути.** Окна уже работают, но с выдуманными контактами. К Telegram программа пока не подключается.

## Что уже есть

- Список контактов с группами, статусами и отметкой о новых сообщениях
- Чаты во вкладках одного окна
- Фильтр «скрыть тех, кто не в сети»
- Темы «Классика» и «Ночь», [свои темы](docs/themes.md) подключаются из папки

## План

- [x] Каркас: окна, темы, тестовые данные
- [ ] Вход в Telegram и настоящий список контактов
- [ ] Переписка в личных чатах, звук, трей
- [ ] Установка и выбор скинов
- [ ] Плагины

Подробнее, включая то, чего в TIP не будет: [docs/prd.md](docs/prd.md).

## Сборка

Нужны Qt 6.12, CMake 3.25, Ninja и компилятор с поддержкой C++20. На macOS:

```bash
brew install cmake ninja qtbase qtsvg
git clone https://github.com/skorshun/tip.git
cd tip
cmake --preset debug
cmake --build --preset debug
open build/debug/src/tip.app
```

Тесты:

```bash
ctest --preset debug
```

Пока проверено только на macOS. Как собрать на Windows и Linux: [docs/infrastructure.md](docs/infrastructure.md).

## Документация

| Хочу | Читать |
|---|---|
| Понять, как всё устроено | [Архитектура](docs/architecture.md) |
| Разобраться в коде, не зная Qt | [Экскурсия по коду](docs/code-tour.md) |
| Сделать свою тему | [Темы](docs/themes.md) |
| Проверить код перед push | [Качество и безопасность](docs/quality.md) |
| Узнать, почему решили именно так | [ADR](docs/adr/README.md) |

Полный список: [docs/README.md](docs/README.md).

## Лицензия

[GPL-3.0](LICENSE).

TIP — неофициальный клиент. Он работает через Telegram API, но не связан ни с Telegram, ни с авторами QIP. Название, иконки и оформление свои.
