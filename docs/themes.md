# Темы

Тема — это папка. Имя папки служит её id.

```text
my-theme/
├── theme.json    обязателен
├── style.qss     необязателен
└── icons/        необязательна: чего нет, берётся из «Классики»
```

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
| `colors` | Цвета окон, списка и чата |
| `metrics` | `contactRowHeight`, `groupRowHeight`, `iconSize`, `padding` в пикселях |

## style.qss

QSS похож на CSS. Цвета из `theme.json` подставляются через `@`:

```css
QTreeView { border: 1px solid @border; }
```

## Иконки

Формат SVG: `app`, `message`, `status-online`, `status-recently`, `status-offline`.

## Проверка

`build/debug/tools/tip_screenshots <папка>` снимает оба окна в каждой встроенной теме.
