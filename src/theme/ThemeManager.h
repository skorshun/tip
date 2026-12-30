#pragma once

#include "theme/Theme.h"

#include <QMap>
#include <QObject>

// Находит темы, применяет выбранную и помнит её между запусками.
class ThemeManager : public QObject
{
    Q_OBJECT

public:
    explicit ThemeManager(QObject* parent = nullptr);

    // Ключ: id темы (имя папки).
    const QMap<QString, Theme>& themes() const { return m_themes; }
    const Theme& current() const { return m_current; }
    QString currentId() const { return m_currentId; }

    void setTheme(const QString& id);

    // Сюда пользователь кладёт свои скины.
    static QString userThemesDirectory();

signals:
    void themeChanged();

private:
    void restoreSavedTheme();
    void findThemes(const QString& directory);

    QMap<QString, Theme> m_themes;
    Theme m_current;
    QString m_currentId;
};
