#pragma once

#include <QTextBrowser>

class ThemeManager;

// История чата. Обычный QTextBrowser плюс две вещи:
// картинки берутся только из темы, а смайлики копируются как эмодзи.
class HistoryView : public QTextBrowser
{
    Q_OBJECT

public:
    explicit HistoryView(const ThemeManager& themes, QWidget* parent = nullptr);

    QVariant loadResource(int type, const QUrl& name) override;

protected:
    QMimeData* createMimeDataFromSelection() const override;

private:
    const ThemeManager& m_themes;
};
