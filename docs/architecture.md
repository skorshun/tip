# Архитектура

## Общая картина

```mermaid
flowchart LR
    subgraph app["app: сборка частей"]
        Application
    end
    subgraph ui["ui: окна"]
        ContactListWindow
        ChatWindow --> ChatTab
    end
    subgraph theme["theme: темы"]
        ThemeManager --> Theme
    end
    subgraph core["core: ядро"]
        ChatService
        GroupStore
        Fake["FakeChatService (сейчас)"] -.реализует.-> ChatService
        Td["TdChatService (этап 2)"] -.реализует.-> ChatService
    end
    Application --> ui
    Application --> Fake
    ui --> theme
    ui --> ChatService
    ui --> GroupStore
    Td --> TDLib --> Telegram
```

| Папка | За что отвечает | От чего зависит |
|---|---|---|
| `src/core` | Контакты, сообщения, группы, источник данных | только Qt Core |
| `src/theme` | Загрузка и переключение тем | Qt Widgets |
| `src/ui` | Окна и всё, что видно на экране | `core`, `theme` |
| `src/app` | Создаёт части и соединяет их | всё выше |

## Главное правило

**Окна не знают, откуда берутся данные.** Они видят только `ChatService`. Поэтому на этапе 2 мы напишем `TdChatService`, поменяем один тип в `Application.h`, а окна останутся прежними.

Второе следствие: типы TDLib не выходят за пределы своей реализации. Её заголовки очень большие, и если подключать их везде, сборка станет медленной.

## Как проходит сообщение

Окно просит сервис, а ответ приходит позже сигналом. Сигналы Qt похожи на Events и Listeners в Laravel.

```mermaid
sequenceDiagram
    actor Человек
    participant ChatTab
    participant ChatService
    participant ChatWindow
    participant ContactListWindow
    Человек->>ChatTab: Enter
    ChatTab->>ChatService: sendMessage(id, текст)
    ChatService-->>ChatWindow: messageAdded (наше сообщение)
    ChatWindow->>ChatTab: addMessage
    Note over ChatService: собеседник отвечает
    ChatService-->>ContactListWindow: contactChanged (конверт)
    ChatService-->>ChatWindow: messageAdded (ответ)
    ChatWindow->>ChatTab: addMessage
    ChatWindow->>ChatService: markAsRead, если вкладка видна
```

`ChatTab` не рисует отправленное сообщение сам, а ждёт `messageAdded`. Так на экране всегда то, что приняло ядро.

## Группы

Telegram о группах не знает, ими владеет `GroupStore`. Он хранит список групп и то, кто в какой состоит, и сразу записывает каждое изменение в `groups.json`.

Окно меняет группы через `GroupStore`, тот сообщает `changed`, и `ContactListModel` перестраивает список. Перетаскивание мышью устроено так же: модель не двигает строку сама, а сообщает `contactDropped`.

## Смайлики

`Smileys` знает, какой картинке соответствует какой эмодзи. `MessageFormatter` сначала экранирует текст, потом подставляет картинки. `HistoryView` берёт картинки только из темы: сообщение не может заставить программу открыть файл или адрес.

## Прочитанное

Чат отмечается прочитанным, только если его вкладка открыта **и** окно активно. Логика в одном месте: `ChatWindow::markCurrentAsRead`.

## Потоки

Сейчас всё работает в одном потоке. На этапе 2 появится второй: он ждёт ответы TDLib и передаёт их в главный поток через очередь событий Qt. Виджеты можно трогать только из главного потока.

## Кто чем владеет

- Части программы — обычные поля класса `Application`, они удаляются вместе с ним.
- Виджетами владеет родительский виджет Qt. Поэтому в коде есть `new` без `delete`: это нормально.
- Закрытую вкладку удаляет `deleteLater()`, когда закончится текущее событие.

## Что хранится на диске

- **Настройки** (`QSettings`): тема, положение окон, свёрнутые группы, кнопки списка контактов.
- **Группы**: `groups.json` в папке данных программы, рядом с папкой `themes` ([где она](themes.md#куда-положить)).

На этапе 2 добавится база TDLib. Её ключ шифрования положим в системное хранилище паролей, а не в файл настроек.
