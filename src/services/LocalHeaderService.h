#pragma once

#include "core/Types.h"
#include <QSettings>

namespace ncad {
class IDocumentService;

struct LocalHeaderPreferences {
    QString displayName;
    QString defaultUnits;
    QString backupFolder;
    bool browserVisible = true;
};

// Local-only preferences and project snapshots. No account authentication or network IO.
class LocalHeaderService final {
public:
    LocalHeaderService();
    LocalHeaderPreferences preferences() const;
    FileResult savePreferences(const LocalHeaderPreferences &preferences);
    QStringList recentFiles() const;
    void rememberFile(const QString &path);
    void clearRecentFiles();
    QString lastDirectory() const;
    QStringList activity() const;
    QStringList notifications() const;
    void record(const QString &operation, const FileResult &result, qint64 durationMs);
    void clearNotifications();
    FileResult backupAll(IDocumentService &documents, QString &publishedFolder);
private:
    QSettings m_settings;
};

} // namespace ncad
