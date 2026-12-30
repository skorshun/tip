# Темы

Тема — это папка. Имя папки служит её id.

```text
my-theme/
├── theme.json    обязателен
├── style.qss     необязателен
└── icons/        необязательна
```

Чего нет, берётся из «Классики». Тема «Ночь», например, состоит из одного `theme.json`.

## Куда положить

В папку `themes` внутри данных программы, затем перезапустить TIP:

| ОС | Папка |
|---|---|
| macOS | `~/Library/Application Support/tip/tip/themes/` |
| Windows | `%APPDATA%\tip\tip\themes\` |
| Linux | `~/.local/share/tip/tip/themes/` |

Тема с id `classic` или `night` заменит встроенную.

## theme.json

Проще всего скопировать [themes/classic/theme.json](../themes/classic/theme.json) и менять значения. Нужны все ключи: вместо забытого цвета будет ярко-розовый, а в логе появится предупреждение.

| Раздел | Что внутри |
|---|---|
| `name` | Название в меню |
| `font` | `families` (первый найденный шрифт) и `size` в пикселях |
| `colors` | Цвета окон, списка и чата. Пары `base`/`baseEnd`, `selection`/`selectionEnd`, `captionStart`/`captionEnd` — начало и конец градиента |
| `metrics` | `contactRowHeight`, `groupRowHeight`, `iconSize`, `padding` в пикселях |

## style.qss

QSS похож на CSS. Цвета из `theme.json` подставляются через `@`:

```css
QTreeView { border: 1px solid @border; }
```

## Иконки

Формат SVG.

| Где | Имена |
|---|---|
| Статусы | `status-online`, `status-recently`, `status-offline` |
| Сообщения | `message` (входящее), `message-out` (своё) |
| Заголовок списка | `caption-close`, `caption-pin`, `caption-minimize` |
| Кнопки | `app`, `groups`, `group-new`, `about`, `smile`, `clear` |
| Карточка контакта | `avatar` |
| Смайлики | Папка `icons/smileys`, имена как в `themes/classic/icons/smileys` |

## Проверка

`build/debug/tools/tip_screenshots <папка>` снимает оба окна в каждой встроенной теме.
