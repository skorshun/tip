#include "theme/Theme.h"

#include <QDebug>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>

namespace {

// Если в скине нет стиля или какой-то иконки, берём их из классической темы.
constexpr auto fallbackDirectory = ":/themes/classic";

// В style.qss можно писать @имяЦвета вместо самого цвета: значение берётся из theme.json.
QString insertColors(QString styleSheet, const Theme& theme)
{
    static const QRegularExpression placeholder(QStringLiteral("@(\\w+)"));

    qsizetype position = 0;
    QRegularExpressionMatch match;
    while ((match = placeholder.match(styleSheet, position)).hasMatch()) {
        const QString color = theme.color(match.captured(1)).name();
        styleSheet.replace(match.capturedStart(), match.capturedLength(), color);
        position = match.capturedStart() + color.size();
    }
    return styleSheet;
}

} // namespace

std::optional<Theme> Theme::load(const QString& directory)
{
    QFile jsonFile(directory + "/theme.json");
    if (!jsonFile.open(QIODevice::ReadOnly)) {
        qWarning() << "Тема: не открывается" << jsonFile.fileName();
        return std::nullopt;
    }

    QJsonParseError error;
    const QJsonObject json = QJsonDocument::fromJson(jsonFile.readAll(), &error).object();
    if (error.error != QJsonParseError::NoError) {
        qWarning() << "Тема: ошибка в" << jsonFile.fileName() << error.errorString();
        return std::nullopt;
    }

    Theme theme;
    theme.m_directory = directory;
    theme.m_name = json["name"].toString();

    const QJsonObject colors = json["colors"].toObject();
    for (auto it = colors.begin(); it != colors.end(); ++it) {
        theme.m_colors.insert(it.key(), QColor(it.value().toString()));
    }

    const QJsonObject metrics = json["metrics"].toObject();
    for (auto it = metrics.begin(); it != metrics.end(); ++it) {
        theme.m_metrics.insert(it.key(), it.value().toInt());
    }

    // Размер в пикселях, а не в пунктах: так текст одинаков на всех ОС.
    const QJsonObject font = json["font"].toObject();
    theme.m_font.setFamilies(font["families"].toVariant().toStringList());
    theme.m_font.setPixelSize(font["size"].toInt(12));

    QString stylePath = directory + "/style.qss";
    if (!QFile::exists(stylePath)) {
        stylePath = QString(fallbackDirectory) + "/style.qss";
    }
    QFile styleFile(stylePath);
    if (styleFile.open(QIODevice::ReadOnly)) {
        theme.m_styleSheet = insertColors(QString::fromUtf8(styleFile.readAll()), theme);
    }
    return theme;
}

QPalette Theme::palette() const
{
    QPalette palette;
    palette.setColor(QPalette::Window, color("window"));
    palette.setColor(QPalette::WindowText, color("text"));
    palette.setColor(QPalette::Base, color("base"));
    palette.setColor(QPalette::AlternateBase, color("window"));
    palette.setColor(QPalette::Text, color("text"));
    palette.setColor(QPalette::PlaceholderText, color("textMuted"));
    palette.setColor(QPalette::Button, color("button"));
    palette.setColor(QPalette::ButtonText, color("text"));
    palette.setColor(QPalette::Highlight, color("selection"));
    palette.setColor(QPalette::HighlightedText, color("selectionText"));
    palette.setColor(QPalette::ToolTipBase, color("base"));
    palette.setColor(QPalette::ToolTipText, color("text"));
    return palette;
}

QColor Theme::color(const QString& key) const
{
    const QColor color = m_colors.value(key);
    if (!color.isValid()) {
        qWarning() << "Тема" << m_name << ": нет цвета" << key;
        return Qt::magenta; // ошибку в скине должно быть видно сразу
    }
    return color;
}

int Theme::metric(const QString& key) const
{
    if (!m_metrics.contains(key)) {
        qWarning() << "Тема" << m_name << ": нет размера" << key;
    }
    return m_metrics.value(key);
}

QIcon Theme::icon(const QString& name) const
{
    const QString file = "/icons/" + name + ".svg";
    const QString ownIcon = m_directory + file;
    return QIcon(QFile::exists(ownIcon) ? ownIcon : fallbackDirectory + file);
}
