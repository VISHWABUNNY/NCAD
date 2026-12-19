#include "controllers/HeaderController.h"
#include "ui_AboutDialog.h"

#include "interfaces/IBackendServices.h"
#include "ui/topbar/TopBarWidget.h"

#include <QDialog>
#include <QMainWindow>
#include <QPixmap>

namespace ncad {

HeaderController::HeaderController(QMainWindow *window,
                                   TopBarWidget *topBar,
                                   IDocumentService *documents,
                                   QObject *parent)
    : QObject(parent)
    , m_window(window)
    , m_topBar(topBar)
    , m_documents(documents)
{
    syncDocuments();
    syncWindowTitle(m_documents->activeDocument());
    m_topBar->setUndoRedoEnabled(m_documents->canUndo(), m_documents->canRedo());

    connect(m_topBar, &TopBarWidget::homeClicked, this, [this]() {
        emit statusMessage(QStringLiteral("Home dashboard view (frontend placeholder)"));
    });
    connect(m_topBar, &TopBarWidget::dataPanelToggled, this, &HeaderController::dataPanelVisibilityChanged);
    connect(m_topBar, &TopBarWidget::newDocumentRequested, m_documents, &IDocumentService::createDocument);
    connect(m_topBar, &TopBarWidget::openDocumentRequested, this, [this]() {
        emit statusMessage(QStringLiteral("Open document dialog (backend not connected)"));
    });
    connect(m_topBar, &TopBarWidget::saveRequested, m_documents, &IDocumentService::saveDocument);
    connect(m_topBar, &TopBarWidget::saveAsRequested, this, [this]() {
        emit statusMessage(QStringLiteral("Save As requested (backend not connected)"));
    });
    connect(m_topBar, &TopBarWidget::exportRequested, this, [this]() {
        emit statusMessage(QStringLiteral("Export requested (backend not connected)"));
    });
    connect(m_topBar, &TopBarWidget::documentActivated, m_documents, &IDocumentService::switchDocument);
    connect(m_topBar, &TopBarWidget::closeDocumentRequested, m_documents, &IDocumentService::closeDocument);
    connect(m_topBar, &TopBarWidget::undoRequested, m_documents, &IDocumentService::undo);
    connect(m_topBar, &TopBarWidget::redoRequested, m_documents, &IDocumentService::redo);
    connect(m_topBar, &TopBarWidget::syncClicked, this, [this]() {
        emit statusMessage(QStringLiteral("Up to date (sync backend not connected)"));
    });
    connect(m_topBar, &TopBarWidget::extensionsClicked, this, [this]() {
        emit statusMessage(QStringLiteral("Extensions manager (backend not connected)"));
    });
    connect(m_topBar, &TopBarWidget::pluginsClicked, this, [this]() {
        emit statusMessage(QStringLiteral("Add-Ins & Integrations (backend not connected)"));
    });
    connect(m_topBar, &TopBarWidget::settingsRequested, this, &HeaderController::preferencesRequested);
    connect(m_topBar, &TopBarWidget::helpRequested, this, &HeaderController::showAboutDialog);
    connect(m_topBar, &TopBarWidget::accountActionTriggered, this, [this](const QString &label) {
        emit statusMessage(QStringLiteral("%1 (placeholder)").arg(label));
    });

    connect(m_documents, &IDocumentService::documentsChanged, this, [this](const QVector<DocumentInfo> &) {
        syncDocuments();
    });
    connect(m_documents, &IDocumentService::activeDocumentChanged, this, [this](const DocumentInfo &doc) {
        syncDocuments();
        syncWindowTitle(doc);
    });
    connect(m_documents, &IDocumentService::undoRedoStateChanged, m_topBar, &TopBarWidget::setUndoRedoEnabled);
}

void HeaderController::syncDocuments()
{
    m_topBar->setDocuments(m_documents->openDocuments(), m_documents->activeDocument().id);
}

void HeaderController::syncWindowTitle(const DocumentInfo &doc)
{
    const QString marker = doc.dirty ? QStringLiteral(" *") : QString();
    m_window->setWindowTitle(QStringLiteral("%1%2  —  NCAD").arg(doc.name, marker));
}

void HeaderController::showAboutDialog()
{
    QDialog dialog(m_window);
    Ui::AboutDialog dialogUi;
    dialogUi.setupUi(&dialog);

    const QPixmap hero(QStringLiteral(":/brand/ncad_splash.jpg"));
    if (!hero.isNull()) {
        dialogUi.bannerLabel->setPixmap(hero.scaledToWidth(520, Qt::SmoothTransformation));
    }

    connect(dialogUi.closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}

} // namespace ncad
