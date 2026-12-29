#pragma once

#include "core/Types.h"
#include "services/LocalHeaderService.h"
#include <functional>

#include <QObject>
#include <QVector>

class QMainWindow;

namespace ncad {

class IDocumentService;
class TopBarWidget;

class HeaderController final : public QObject {
    Q_OBJECT
public:
    HeaderController(QMainWindow *window,
                     TopBarWidget *topBar,
                     IDocumentService *documents,
                     QObject *parent = nullptr);

    void setHomeActive(bool active);
    void openDesign();
    void importDesign();
    bool confirmCloseAll();
    LocalHeaderPreferences preferences() const { return m_local.preferences(); }

signals:
    void statusMessage(const QString &message);
    void homeRequested();
    void newDesignRequested();
    void documentRequested(const QString &documentId);
    void dataPanelVisibilityChanged(bool visible);
    void preferencesApplied(bool browserVisible);
    void fileDocumentReady();

private:
    void showAboutDialog();
    void openPath(const QString &path);
    void showSettings(bool profile);
    void showBackupDialog();
    void showCommandSearch();
    void showShortcuts();
    void showTextDialog(const QString &title, const QStringList &lines);
    void refreshLocalMenus();
    FileResult runFileOperation(const QString &operation, const std::function<FileResult()> &work);
    bool saveActive(bool choosePath);
    void exportActive();
    bool confirmCloseDocument(const QString &id);
    void showFileError(const QString &message);
    void syncDocuments();
    void syncWindowTitle(const DocumentInfo &doc);

    QMainWindow *m_window = nullptr;
    TopBarWidget *m_topBar = nullptr;
    IDocumentService *m_documents = nullptr;
    bool m_homeActive = true;
    LocalHeaderService m_local;
};

} // namespace ncad
