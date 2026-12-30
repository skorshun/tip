#include "core/FakeChatService.h"
#include "theme/ThemeManager.h"
#include "ui/ChatTab.h"
#include "ui/HistoryView.h"
#include "ui/MessageFormatter.h"
#include "ui/MessageInput.h"
#include "ui/Smileys.h"

#include <QApplication>
#include <QClipboard>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTest>
#include <QTextBrowser>

class ChatTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        // Чтобы тесты не трогали настоящие настройки TIP.
        QStandardPaths::setTestModeEnabled(true);
        QCoreApplication::setOrganizationName("tip-tests");
        QCoreApplication::setApplicationName("tip-tests");
    }

    void foreignHtmlIsEscaped()
    {
        const ThemeManager themes;
        const QString html =
            MessageFormatter::toHtml(message(1, "<img src=x> %1\nпривет"), themes.current());
        QVERIFY(!html.contains("<img src=x>"));
        QVERIFY(html.contains("&lt;img src=x&gt; %1<br>привет"));
    }

    void smileysBecomeImages()
    {
        const QString image = "smileys/smile";
        QVERIFY(Smileys::toHtml("привет 🙂").contains(image));
        QVERIFY(Smileys::toHtml("привет :)").contains(image));
        QVERIFY(Smileys::toHtml("❤️").contains("smileys/heart"));
        QVERIFY(Smileys::toHtml("❤").contains("smileys/heart"));
    }

    void otherTextIsNotTouched_data()
    {
        QTest::addColumn<QString>("text");
        QTest::newRow("ссылка") << "http://a.b/:)x";
        QTest::newRow("код") << "f(a:D)";
        QTest::newRow("составной эмодзи") << "❤️‍🔥";
        QTest::newRow("цвет кожи") << "👍🏽";
        QTest::newRow("чужой эмодзи") << "🦄";
    }

    void otherTextIsNotTouched()
    {
        QFETCH(const QString, text);
        QCOMPARE(Smileys::toHtml(text), text);
    }

    void everySmileyHasPicture()
    {
        for (const Smiley& smiley : Smileys::all()) {
            const QString file = ":/themes/classic/icons/" + Smileys::iconName(smiley) + ".svg";
            QVERIFY2(QFile::exists(file), qPrintable(file));
        }
    }

    void copiedSmileyIsEmojiAgain()
    {
        const ThemeManager themes;
        ChatTab tab({1, "Лёха"}, themes);
        tab.addMessage(message(1, "го гулять 🔥"));

        auto* view = tab.findChild<QTextBrowser*>();
        view->selectAll();
        view->copy();
        QVERIFY(QApplication::clipboard()->text().endsWith("го гулять 🔥"));
    }

    void historyLoadsNoForeignImages()
    {
        const ThemeManager themes;
        HistoryView view(themes);
        QVERIFY(view.loadResource(QTextDocument::ImageResource, QUrl("message")).isValid());
        QVERIFY(
            !view.loadResource(QTextDocument::ImageResource, QUrl("file:///etc/hosts")).isValid());
        QVERIFY(!view.loadResource(QTextDocument::ImageResource, QUrl("../secret")).isValid());
    }

    void historyIsOrderedAndHasNoDuplicates()
    {
        const ThemeManager themes;
        ChatTab tab({1, "Лёха"}, themes);

        // Новое сообщение успело прийти раньше, чем загрузилась история.
        tab.addMessage(message(3, "третье"));
        tab.addHistory({message(1, "первое"), message(2, "второе"), message(3, "третье")});

        const QString text = tab.findChild<QTextBrowser*>()->toPlainText();
        QCOMPARE(text.count("третье"), 1);
        QVERIFY(text.indexOf("первое") < text.indexOf("второе"));
        QVERIFY(text.indexOf("второе") < text.indexOf("третье"));
    }

    void enterSendsAndShiftEnterAddsLine()
    {
        const ThemeManager themes;
        ChatTab tab({1, "Лёха"}, themes);
        QSignalSpy sent(&tab, &ChatTab::sendRequested);
        auto* input = tab.findChild<MessageInput*>();

        QTest::keyClicks(input, "one");
        QTest::keyClick(input, Qt::Key_Return, Qt::ShiftModifier);
        QTest::keyClicks(input, "two");
        QCOMPARE(sent.count(), 0);

        QTest::keyClick(input, Qt::Key_Return);
        QCOMPARE(sent.count(), 1);
        QCOMPARE(sent.first().at(1).toString(), "one\ntwo");
        QVERIFY(input->toPlainText().isEmpty());
    }

    void sentMessageComesBackAndGetsReply()
    {
        FakeChatService service;
        QSignalSpy added(&service, &ChatService::messageAdded);

        service.sendMessage(100200301, "привет");
        QCOMPARE(added.count(), 1);
        QVERIFY(added.first().first().value<Message>().isOutgoing);

        QTRY_COMPARE(added.count(), 2);
        QVERIFY(!added.last().first().value<Message>().isOutgoing);
    }

private:
    static Message message(qint64 id, const QString& text)
    {
        return {id, 1, "Лёха", QDateTime::currentDateTime(), text, false};
    }
};

QTEST_MAIN(ChatTest)
#include "tst_chat.moc"
