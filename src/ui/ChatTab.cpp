#include "ui/ChatTab.h"

#include "theme/ThemeManager.h"
#include "ui/MessageFormatter.h"
#include "ui/MessageInput.h"

#include <QPushButton>
#include <QScrollBar>
#include <QSplitter>
#include <QTextBrowser>
#include <QVBoxLayout>

ChatTab::ChatTab(const Contact& contact, const ThemeManager& themes, QWidget* parent)
    : QWidget(parent), m_contact(contact), m_themes(themes), m_historyView(new QTextBrowser),
      m_input(new MessageInput)
{
    m_historyView->setOpenExternalLinks(true);

    auto* splitter = new QSplitter(Qt::Vertical);
    splitter->addWidget(m_historyView);
    splitter->addWidget(m_input);
    splitter->setChildrenCollapsible(false);
    splitter->setStretchFactor(0, 1); // при растягивании окна растёт история, а не поле ввода
    splitter->setSizes({260, 70});

    auto* sendButton = new QPushButton("Отправить");

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);
    layout->addWidget(splitter);
    layout->addWidget(sendButton, 0, Qt::AlignRight);

    connect(m_input, &MessageInput::sendPressed, this, &ChatTab::send);
    connect(sendButton, &QPushButton::clicked, this, &ChatTab::send);
    connect(&m_themes, &ThemeManager::themeChanged, this, &ChatTab::renderAll);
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
    for (const Message& message : std::as_const(m_messages)) {
        m_historyView->append(MessageFormatter::toHtml(message, m_themes.current()));
    }
    QScrollBar* scrollBar = m_historyView->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}
