#include "theme/Theme.h"

#include <QFile>
#include <QTemporaryDir>
#include <QTest>

class ThemeTest : public QObject
{
    Q_OBJECT

private slots:
    // Если в классику добавили цвет, а в «Ночь» забыли, тест это заметит.
    void builtInThemesHaveSameKeys()
    {
        const auto classic = Theme::load(":/themes/classic");
        const auto night = Theme::load(":/themes/night");
        QVERIFY(classic && night);
        QCOMPARE(sorted(night->colorKeys()), sorted(classic->colorKeys()));
        QCOMPARE(sorted(night->metricKeys()), sorted(classic->metricKeys()));
    }

    void colorsAreInsertedIntoStyleSheet()
    {
        const auto theme = Theme::load(":/themes/classic");
        QVERIFY(theme);
        QVERIFY(theme->styleSheet().contains(theme->color("border").name()));
        QVERIFY(!theme->styleSheet().contains("@border"));
    }

    void missingIconIsTakenFromClassic()
    {
        const auto night = Theme::load(":/themes/night");
        QVERIFY(night);
        QVERIFY(!night->icon("message").pixmap(16).isNull());
    }

    void brokenThemeIsRejected()
    {
        const QTemporaryDir directory;
        QFile file(directory.filePath("theme.json"));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("{ это не json");
        file.close();

        QTest::ignoreMessage(QtWarningMsg, QRegularExpression("ошибка в"));
        QVERIFY(!Theme::load(directory.path()));
    }

private:
    static QStringList sorted(QStringList list)
    {
        list.sort();
        return list;
    }
};

QTEST_MAIN(ThemeTest)
#include "tst_theme.moc"
