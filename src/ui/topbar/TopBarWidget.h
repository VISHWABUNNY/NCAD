#pragma once

#include "core/Types.h"

#include <QVector>
#include <QList>
#include <QStringList>
#include <QWidget>
#include <memory>

QT_BEGIN_NAMESPACE
class QAction;
namespace Ui {
class TopBarWidget;
}
QT_END_NAMESPACE

namespace ncad {

class DocumentTabBar;

// Standalone, self-contained application top bar backed by TopBarWidget.ui.
// Mirrors a modern CAD document header (Home, Data Panel toggle, File menu,
// Save, Undo/Redo with history dropdowns, multi-document tab bar, +, and
// right-side status/jobs/notifications/help/account actions).
class TopBarWidget final : public QWidget {
    Q_OBJECT
public:
    explicit TopBarWidget(QWidget *parent = nullptr);
    ~TopBarWidget() override;

    void setDocuments(const QVector<DocumentInfo> &docs, const QString &activeId);
    void setHomeActive(bool active);
    void setUndoRedoEnabled(bool canUndo, bool canRedo);
    void setDataPanelChecked(bool visible);
    void setJobCount(int count);
    void setHistory(const QStringList &undo, const QStringList &redo);
    void setRecentFiles(const QStringList &paths);
    void setActivity(const QStringList &entries);
    void setNotifications(const QStringList &entries);
    void setProfileName(const QString &displayName);
    void setCommandCancellationAvailable(bool available);
    QList<QAction *> commandActions() const;

signals:
    void homeClicked();
    void dataPanelToggled(bool visible);
    void newDocumentRequested();
    void openDocumentRequested();
    void importDocumentRequested();
    void saveRequested();
    void saveAsRequested();
    void exportRequested();
    void closeDocumentRequested(const QString &documentId);
    void documentActivated(const QString &documentId);
    void undoRequested();
    void redoRequested();
    void syncClicked();
    void settingsRequested();
    void helpRequested();
    void accountActionTriggered(const QString &actionLabel);
    void historyRequested(bool redo, int steps);
    void recentFileRequested(const QString &path);
    void clearRecentRequested();
    void viewActivityRequested();
    void viewNotificationsRequested();
    void clearNotificationsRequested();
    void recomputeRequested();
    void cancelCommandRequested();

private:
    void applyScaledLogo();
    void buildMenus();
    void updateAvailability();

    std::unique_ptr<Ui::TopBarWidget> ui;
    DocumentTabBar *m_tabBar = nullptr;
    QAction *m_saveAction = nullptr;
    QAction *m_saveAsAction = nullptr;
    QAction *m_exportAction = nullptr;
    QAction *m_closeActiveAction = nullptr;
    QVector<DocumentInfo> m_documents;
    QString m_activeDocId;
    bool m_homeActive = false;
    bool m_canUndo = false;
    bool m_canRedo = false;
    bool m_canCancelCommand = false;
    QList<QAction *> m_undoRows, m_redoRows, m_recentRows, m_activityRows, m_notificationRows;
};

} // namespace ncad
