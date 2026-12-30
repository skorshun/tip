#include "ui/ChatTab.h"

#include "theme/ThemeManager.h"
#include "ui/EmojiPicker.h"
#include "ui/MessageFormatter.h"
#include "ui/MessageInput.h"

#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollBar>
#include <QSplitter>
#include <QTextBrowser>
#include <QToolButton>
#include <QVBoxLayout>

namespace {

QLineEdit* createReadOnlyField()
{
    auto* field = new QLineEdit;
    field->setReadOnly(true); // текст можно выделить и скопировать, но не изменить
    return field;
}

QString statusText(ContactStatus status)
{
    switch (status) {
    case ContactStatus::Online:
        return "В сети";
    case ContactStatus::Recently:
        return "Был(а) недавно";
    case ContactStatus::Offline:
        break;
    }
    return "Не в сети";
}

} // namespace

ChatTab::ChatTab(const Contact& contact, const ThemeManager& themes, QWidget* parent)
    : QWidget(parent), m_themes(themes), m_avatar(new QLabel), m_name(createReadOnlyField()),
      m_uin(createReadOnlyField()), m_status(createReadOnlyField()),
      m_historyView(new QTextBrowser), m_counter(new QLabel("0")), m_emojiButton(new QToolButton),
      m_clearButton(new QToolButton), m_emojiPicker(new EmojiPicker(this)),
      m_input(new MessageInput), m_closeButton(new QPushButton("Закрыть")),
      m_sendButton(new QPushButton("Отправить"))
{
    m_historyView->setOpenExternalLinks(true);

    auto* splitter = new QSplitter(Qt::Vertical);
    splitter->addWidget(m_historyView);
    splitter->addWidget(createInputArea());
    splitter->setChildrenCollapsible(false);
    splitter->setStretchFactor(0, 1); // при растягивании окна растёт история, а не поле ввода
    splitter->setSizes({230, 120});

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);
    layout->addWidget(createContactCard());
    layout->addWidget(splitter, 1);
    layout->addWidget(createButtons());

    connect(m_input, &MessageInput::sendPressed, this, &ChatTab::send);
    connect(m_input, &QPlainTextEdit::textChanged, this,
            [this] { m_counter->setText(QString::number(m_input->toPlainText().size())); });
    connect(m_sendButton, &QPushButton::clicked, this, &ChatTab::send);
    connect(m_closeButton, &QPushButton::clicked, this, &ChatTab::closeRequested);
    connect(m_clearButton, &QToolButton::clicked, m_input, &QPlainTextEdit::clear);
    connect(m_emojiButton, &QToolButton::clicked, this,
            [this] { m_emojiPicker->showAbove(m_emojiButton); });
    connect(m_emojiPicker, &EmojiPicker::picked, m_input, &QPlainTextEdit::insertPlainText);
    connect(&m_themes, &ThemeManager::themeChanged, this, &ChatTab::applyTheme);

    setContact(contact);
    applyTheme();
}

QWidget* ChatTab::createContactCard()
{
    m_avatar->setObjectName("avatar");

    auto* card = new QWidget;
    auto* grid = new QGridLayout(card);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(3);
    grid->addWidget(m_avatar, 0, 0, 2, 1);
    grid->addWidget(new QLabel("Имя:"), 0, 1, Qt::AlignRight);
    grid->addWidget(m_name, 0, 2);
    grid->addWidget(new QLabel("UIN:"), 0, 3);
    grid->addWidget(m_uin, 0, 4);
    grid->addWidget(new QLabel("Статус:"), 1, 1, Qt::AlignRight);
    grid->addWidget(m_status, 1, 2, 1, 3);
    grid->setColumnStretch(2, 2);
    grid->setColumnStretch(4, 1);
    return card;
}

QWidget* ChatTab::createInputArea()
{
    m_counter->setObjectName("counter");
    m_counter->setAlignment(Qt::AlignCenter);
    m_counter->setToolTip("Символов в сообщении");
    m_emojiButton->setToolTip("Смайлики");
    m_clearButton->setToolTip("Очистить поле ввода");

    auto* tools = new QHBoxLayout;
    tools->setSpacing(4);
    tools->addWidget(m_counter);
    tools->addWidget(m_emojiButton);
    tools->addStretch();
    tools->addWidget(m_clearButton);

    auto* area = new QWidget;
    auto* layout = new QVBoxLayout(area);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);
    layout->addLayout(tools);
    layout->addWidget(m_input);
    return area;
}

QWidget* ChatTab::createButtons()
{
    m_closeButton->setToolTip("Esc");
    m_sendButton->setToolTip("Enter");

    auto* buttons = new QWidget;
    auto* layout = new QHBoxLayout(buttons);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_closeButton);
    layout->addStretch();
    layout->addWidget(m_sendButton);
    return buttons;
}

void ChatTab::setContact(const Contact& contact)
{
    m_contact = contact;
    m_name->setText(contact.name);
    m_uin->setText(QString::number(contact.id));
    m_status->setText(statusText(contact.status));
}

void ChatTab::addMessage(const Message& message)
{
    const bool isNewest = m_messages.isEmpty() || message.id > m_messages.lastKey();
    m_messages.insert(message.id, message);

    if (isNewest) {
        m_historyView->append(MessageFormatter::toHtml(message, m_themes.current()));
    } else {
        renderAll();
    }
}

void ChatTab::addHistory(const QList<Message>& messages)
{
    for (const Message& message : messages) {
        m_messages.insert(message.id, message);
    }
    renderAll();
}

void ChatTab::focusInput()
{
    m_input->setFocus();
}

void ChatTab::send()
{
    const QString text = m_input->toPlainText().trimmed();
    if (text.isEmpty()) {
        return;
    }
    // В историю сами ничего не пишем: сообщение вернётся сигналом messageAdded.
    emit sendRequested(m_contact.id, text);
    m_input->clear();
    m_input->setFocus();
}

void ChatTab::renderAll()
{
    m_historyView->clear();

    // Иконки сообщений: в HTML они указаны по имени, а картинки берутся отсюда.
    const QStringList iconNames = MessageFormatter::iconNames();
    for (const QString& name : iconNames) {
        const QPixmap pixmap =
            m_themes.current().icon(name).pixmap(QSize(16, 16), devicePixelRatio());
        m_historyView->document()->addResource(QTextDocument::ImageResource, QUrl(name), pixmap);
    }

    for (const Message& message : std::as_const(m_messages)) {
        m_historyView->append(MessageFormatter::toHtml(message, m_themes.current()));
    }
    QScrollBar* scrollBar = m_historyView->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}

void ChatTab::applyTheme()
{
    const Theme& theme = m_themes.current();
    m_avatar->setPixmap(theme.icon("avatar").pixmap(QSize(40, 40), devicePixelRatio()));
    m_emojiButton->setIcon(theme.icon("smile"));
    m_clearButton->setIcon(theme.icon("clear"));
    m_closeButton->setIcon(theme.icon("clear"));
    m_sendButton->setIcon(theme.icon("message-out"));
    renderAll();
}
