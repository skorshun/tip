#include "theme/ThemeManager.h"

#include <QApplication>
#include <QDir>
#include <QSettings>
#include <QStandardPaths>

namespace {
const QString settingsKey = QStringLiteral("theme");
const QString defaultTheme = QStringLiteral("classic");
} // namespace

ThemeManager::ThemeManager(QObject* parent) : QObject(parent)
{
    findThemes(QStringLiteral(":/themes")); // встроенные
    findThemes(userThemesDirectory());      // с тем же id заменит встроенную
    restoreSavedTheme();
}

void ThemeManager::restoreSavedTheme()
{
    const QString savedId = QSettings().value(settingsKey, defaultTheme).toString();
    setTheme(m_themes.contains(savedId) ? savedId : defaultTheme);
}

void ThemeManager::setTheme(const QString& id)
{
    const auto theme = m_themes.constFind(id);
    if (theme == m_themes.constEnd()) {
        qWarning() << "Нет такой темы:" << id;
        return;
    }

    m_current = *theme;
    m_currentId = id;
    QSettings().setValue(settingsKey, id);

    QApplication::setFont(m_current.font());
    QApplication::setPalette(m_current.palette());
    qApp->setStyleSheet(m_current.styleSheet());
    emit themeChanged();
}

QString ThemeManager::userThemesDirectory()
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/themes";
}

void ThemeManager::findThemes(const QString& directory)
{
    const QStringList ids = QDir(directory).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString& id : ids) {
        if (const auto theme = Theme::load(directory + "/" + id)) {
            m_themes.insert(id, *theme);
        }
    }
}
