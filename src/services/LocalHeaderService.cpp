#include "services/LocalHeaderService.h"
#include "interfaces/IBackendServices.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QUuid>

namespace ncad {
namespace {
QString defaultBackupFolder()
{
    QString folder = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (folder.isEmpty()) folder = QDir::homePath();
    return QDir(folder).filePath(QStringLiteral("NCAD Backups"));
}
QString key(const char *name) { return QStringLiteral("header/") + QString::fromLatin1(name); }
FileResult failure(const QString &message) { return {false, message}; }
}

LocalHeaderService::LocalHeaderService()
    : m_settings(QSettings::IniFormat, QSettings::UserScope, QStringLiteral("NCAD"), QStringLiteral("NCAD"))
{
}
LocalHeaderPreferences LocalHeaderService::preferences() const
{
    auto units = m_settings.value(key("units"), QStringLiteral("mm")).toString();
    if (!QStringList{QStringLiteral("mm"), QStringLiteral("cm"), QStringLiteral("m"), QStringLiteral("in")}.contains(units))
        units = QStringLiteral("mm");
    return {m_settings.value(key("name"), QStringLiteral("Local user")).toString(),
            units, m_settings.value(key("backupFolder"), defaultBackupFolder()).toString(),
            m_settings.value(key("browser"), true).toBool()};
}
FileResult LocalHeaderService::savePreferences(const LocalHeaderPreferences &value)
{
    const QString name = value.displayName.trimmed();
    if (name.isEmpty() || name.size() > 80) return failure(QStringLiteral("Enter a display name (1–80 characters)."));
    if (!QStringList{QStringLiteral("mm"), QStringLiteral("cm"), QStringLiteral("m"), QStringLiteral("in")}.contains(value.defaultUnits))
        return failure(QStringLiteral("Choose a supported unit."));
    const QString folder = value.backupFolder.trimmed();
    if (folder.isEmpty() || !QDir::isAbsolutePath(folder))
        return failure(QStringLiteral("Choose an absolute backup folder."));
    if (!QDir().mkpath(folder) || !QFileInfo(folder).isDir() || !QFileInfo(folder).isWritable())
        return failure(QStringLiteral("The backup folder cannot be created or written."));
    m_settings.setValue(key("name"), name);
    m_settings.setValue(key("units"), value.defaultUnits);
    m_settings.setValue(key("backupFolder"), QDir::cleanPath(folder));
    m_settings.setValue(key("browser"), value.browserVisible);
    m_settings.sync();
    return m_settings.status() == QSettings::NoError ? FileResult{true, {}}
        : failure(QStringLiteral("Could not persist your local preferences."));
}
QStringList LocalHeaderService::recentFiles() const { return m_settings.value(key("recent")).toStringList(); }
void LocalHeaderService::rememberFile(const QString &path)
{
    const QFileInfo file(path);
    if (!file.isFile()) return;
    const auto full = file.canonicalFilePath();
    if (full.isEmpty()) return;
    auto recent = recentFiles();
    recent.removeAll(full);
    recent.prepend(full);
    while (recent.size() > 15) recent.removeLast();
    m_settings.setValue(key("recent"), recent);
    m_settings.setValue(key("lastDirectory"), file.absolutePath());
    m_settings.sync();
}
void LocalHeaderService::clearRecentFiles() { m_settings.remove(key("recent")); m_settings.sync(); }
QString LocalHeaderService::lastDirectory() const
{
    const auto path = m_settings.value(key("lastDirectory"), QDir::homePath()).toString();
    return QDir(path).exists() ? path : QDir::homePath();
}
QStringList LocalHeaderService::activity() const { return m_settings.value(key("activity")).toStringList(); }
QStringList LocalHeaderService::notifications() const { return m_settings.value(key("notifications")).toStringList(); }
void LocalHeaderService::record(const QString &operation, const FileResult &result, qint64 durationMs)
{
    const auto entry = QStringLiteral("%1 | %2 | %3 (%4 ms)%5")
        .arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")),
             result.ok ? QStringLiteral("Completed") : QStringLiteral("Failed"), operation)
        .arg(durationMs)
        .arg(result.ok || result.error.isEmpty() ? QString() : QStringLiteral(": ") + result.error);
    for (const auto &storeKey : {key("activity"), key("notifications")}) {
        auto list = m_settings.value(storeKey).toStringList();
        list.prepend(entry);
        while (list.size() > 40) list.removeLast();
        m_settings.setValue(storeKey, list);
    }
    m_settings.sync();
}
void LocalHeaderService::clearNotifications() { m_settings.remove(key("notifications")); m_settings.sync(); }

FileResult LocalHeaderService::backupAll(IDocumentService &documents, QString &publishedFolder)
{
    publishedFolder.clear();
    const auto docs = documents.openDocuments();
    if (docs.isEmpty()) return failure(QStringLiteral("Open or create a design before making a backup."));
    const auto directory = preferences().backupFolder;
    if (!QDir().mkpath(directory)) return failure(QStringLiteral("Cannot create the backup folder."));
    QDir base(directory);
    // Stage the entire batch, including the manifest; publish only after every project succeeds.
    QTemporaryDir staging(base.filePath(QStringLiteral(".ncad-backup-XXXXXX")));
    if (!staging.isValid()) return failure(QStringLiteral("Cannot prepare a temporary backup folder."));
    QJsonArray entries;
    int index = 0;
    for (const auto &doc : docs) {
        QString name = doc.name.left(64);
        name.replace(QRegularExpression(QStringLiteral("[^\\p{L}\\p{N} ._-]")), QStringLiteral("_"));
        name = name.trimmed();
        if (name.isEmpty()) name = QStringLiteral("Design");
        const auto filename = QStringLiteral("%1_%2.ncad").arg(++index, 3, 10, QLatin1Char('0')).arg(name);
        const auto result = documents.backupDocument(doc.id, staging.filePath(filename));
        if (!result.ok) return failure(QStringLiteral("%1: %2").arg(doc.name, result.error));
        entries.append(QJsonObject{{QStringLiteral("file"), filename},
            {QStringLiteral("documentId"), doc.id}, {QStringLiteral("name"), doc.name},
            {QStringLiteral("originalPath"), doc.filePath}, {QStringLiteral("wasUnsaved"), doc.dirty}});
    }
    QSaveFile manifest(staging.filePath(QStringLiteral("manifest.json")));
    const auto bytes = QJsonDocument(QJsonObject{
        {QStringLiteral("format"), QStringLiteral("NCAD local backup")},
        {QStringLiteral("version"), 1},
        {QStringLiteral("createdUtc"), QDateTime::currentDateTimeUtc().toString(Qt::ISODate)},
        {QStringLiteral("documents"), entries}}).toJson(QJsonDocument::Indented);
    if (!manifest.open(QIODevice::WriteOnly) || manifest.write(bytes) != bytes.size() || !manifest.commit())
        return failure(QStringLiteral("Could not write the backup manifest."));
    const auto finalName = QStringLiteral("Backup-%1-%2")
        .arg(QDateTime::currentDateTimeUtc().toString(QStringLiteral("yyyyMMdd-HHmmss")),
             QUuid::createUuid().toString(QUuid::WithoutBraces));
    if (!base.rename(QFileInfo(staging.path()).fileName(), finalName))
        return failure(QStringLiteral("Could not publish the completed backup."));
    staging.setAutoRemove(false);
    publishedFolder = base.absoluteFilePath(finalName);
    return {true, {}};
}

} // namespace ncad
