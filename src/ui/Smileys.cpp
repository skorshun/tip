#include "ui/Smileys.h"

#include <QHash>
#include <QRegularExpression>

namespace {

// Есть эмодзи, у которых в конце невидимый символ «рисовать цветным». Присылают их и с ним, и без.
constexpr QChar colorMark(0xFE0F);

// То, что люди набирают руками.
const QHash<QString, QString>& typedSmileys()
{
    static const QHash<QString, QString> map{
        {":)", "smile"}, {":-)", "smile"}, {";)", "wink"},  {";-)", "wink"},  {":(", "sad"},
        {":-(", "sad"},  {":D", "grin"},   {":-D", "grin"}, {":P", "tongue"}, {":-P", "tongue"},
    };
    return map;
}

QString imageTag(const QString& name)
{
    return QStringLiteral("<img src=\"smileys/%1\" width=\"20\" height=\"20\" "
                          "style=\"vertical-align:middle\">")
        .arg(name);
}

// Все, что нужно заменить: эмодзи и текст в качестве ключа, имя картинки в качестве значения.
QHash<QString, QString> namesByText()
{
    QHash<QString, QString> names = typedSmileys();
    for (const Smiley& smiley : Smileys::all()) {
        names.insert(QString(smiley.emoji).remove(colorMark), smiley.name);
    }
    return names;
}

QRegularExpression createPattern()
{
    QStringList emojis;
    for (const Smiley& smiley : Smileys::all()) {
        emojis.append(QRegularExpression::escape(QString(smiley.emoji).remove(colorMark)));
    }
    QStringList typed;
    for (auto it = typedSmileys().begin(); it != typedSmileys().end(); ++it) {
        typed.append(QRegularExpression::escape(it.key()));
    }

    // Составные эмодзи (склеены символом 200D) и руки с цветом кожи не трогаем: их рисует система.
    const QString emojiPattern =
        QStringLiteral("(?<!\\x{200D})(%1)\\x{FE0F}?+(?![\\x{200D}\\x{1F3FB}-\\x{1F3FF}])")
            .arg(emojis.join('|'));
    // :) заменяем, только если вокруг пробелы, иначе испортим ссылки и код.
    const QString typedPattern = QStringLiteral("(?<!\\S)(%1)(?!\\S)").arg(typed.join('|'));
    return QRegularExpression(emojiPattern + '|' + typedPattern);
}

} // namespace

const QList<Smiley>& Smileys::all()
{
    static const QList<Smiley> smileys{
        {"smile", "🙂", "Улыбка"},
        {"grin", "😀", "Радость"},
        {"laugh", "😂", "Смех до слёз"},
        {"wink", "😉", "Подмигивает"},
        {"blush", "😊", "Смущён"},
        {"love", "😍", "Влюблён"},
        {"kiss", "😘", "Поцелуй"},
        {"tongue", "😜", "Дразнится"},
        {"cool", "😎", "Крутой"},
        {"think", "🤔", "Думает"},
        {"neutral", "😐", "Без эмоций"},
        {"smirk", "😏", "Ухмылка"},
        {"sleep", "😴", "Спит"},
        {"surprise", "😮", "Удивлён"},
        {"sad", "🙁", "Грустит"},
        {"tear", "😢", "Слеза"},
        {"cry", "😭", "Рыдает"},
        {"angry", "😡", "Злой"},
        {"scared", "😱", "В ужасе"},
        {"shock", "😳", "Шок"},
        {"sick", "🤢", "Тошнит"},
        {"angel", "😇", "Ангел"},
        {"devil", "😈", "Чертёнок"},
        {"nerd", "🤓", "Умник"},
        {"party", "🥳", "Праздник"},
        {"quiet", "🤫", "Тихо"},
        {"yes", "👍", "Да"},
        {"no", "👎", "Нет"},
        {"heart", "❤️", "Сердце"},
        {"broken-heart", "💔", "Разбитое сердце"},
        {"rose", "🌹", "Роза"},
        {"beer", "🍺", "Пиво"},
        {"music", "🎵", "Музыка"},
        {"bomb", "💣", "Бомба"},
        {"fire", "🔥", "Огонь"},
    };
    return smileys;
}

QString Smileys::iconName(const Smiley& smiley)
{
    return "smileys/" + smiley.name;
}

QString Smileys::emojiForIcon(const QString& iconName)
{
    for (const Smiley& smiley : all()) {
        if (Smileys::iconName(smiley) == iconName) {
            return smiley.emoji;
        }
    }
    return {};
}

QString Smileys::toHtml(const QString& escapedText)
{
    static const QRegularExpression pattern = createPattern();
    static const QHash<QString, QString> names = namesByText();

    QString html;
    qsizetype end = 0;
    auto matches = pattern.globalMatch(escapedText);
    while (matches.hasNext()) {
        const QRegularExpressionMatch match = matches.next();
        const QString found =
            match.captured(1) + match.captured(2); // сработает только один вариант
        html += escapedText.mid(end, match.capturedStart() - end) + imageTag(names.value(found));
        end = match.capturedEnd();
    }
    return html + escapedText.mid(end);
}
