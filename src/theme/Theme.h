#pragma once

#include <QColor>
#include <QFont>
#include <QHash>
#include <QIcon>
#include <QPalette>
#include <QString>

#include <optional>

// Одна тема (скин): папка с theme.json, style.qss и иконками.
// Формат описан в docs/themes.md.
class Theme
{
public:
    // Вернёт пустое значение, если папка не похожа на тему. Причина будет в логе.
    static std::optional<Theme> load(const QString& directory);

    QString name() const { return m_name; }
    QFont font() const { return m_font; }
    QString styleSheet() const { return m_styleSheet; }
    QPalette palette() const;

    QColor color(const QString& key) const;
    int metric(const QString& key) const;
    QIcon icon(const QString& name) const;

    QStringList colorKeys() const { return m_colors.keys(); }
    QStringList metricKeys() const { return m_metrics.keys(); }

private:
    QString m_directory;
    QString m_name;
    QFont m_font;
    QString m_styleSheet;
    QHash<QString, QColor> m_colors;
    QHash<QString, int> m_metrics;
};
