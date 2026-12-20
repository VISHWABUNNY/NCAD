#pragma once

#include "core/Types.h"

#include <QVector>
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
    void extensionsClicked();
    void pluginsClicked();
    void settingsRequested();
    void helpRequested();
    void accountActionTriggered(const QString &actionLabel);

private:
    void applyScaledLogo();
    void buildMenus();

    std::unique_ptr<Ui::TopBarWidget> ui;
    DocumentTabBar *m_tabBar = nullptr;
    QAction *m_saveAction = nullptr;
    QAction *m_saveAsAction = nullptr;
    QAction *m_exportAction = nullptr;
    QAction *m_closeActiveAction = nullptr;
    QVector<DocumentInfo> m_documents;
    QString m_activeDocId;
    bool m_homeActive = false;
};

} // namespace ncad
