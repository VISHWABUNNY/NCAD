#include "controllers/HeaderController.h"
#include "ui_AboutDialog.h"

#include "interfaces/IBackendServices.h"
#include "ui/topbar/TopBarWidget.h"
#include "backend/occt/CadExchange.h"

#include <QDialog>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QDir>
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
    setHomeActive(true);
    syncDocuments();
    m_topBar->setUndoRedoEnabled(m_documents->canUndo(), m_documents->canRedo());

    connect(m_topBar, &TopBarWidget::homeClicked, this, &HeaderController::homeRequested);
    connect(m_topBar, &TopBarWidget::dataPanelToggled, this, &HeaderController::dataPanelVisibilityChanged);
    connect(m_topBar, &TopBarWidget::newDocumentRequested, this, &HeaderController::newDesignRequested);
    connect(m_topBar, &TopBarWidget::openDocumentRequested, this, &HeaderController::openDesign);
    connect(m_topBar, &TopBarWidget::importDocumentRequested, this, &HeaderController::importDesign);
    connect(m_topBar, &TopBarWidget::saveRequested, this, [this]() { saveActive(false); });
    connect(m_topBar, &TopBarWidget::saveAsRequested, this, [this]() { saveActive(true); });
    connect(m_topBar, &TopBarWidget::exportRequested, this, &HeaderController::exportActive);
    connect(m_topBar, &TopBarWidget::documentActivated, this, &HeaderController::documentRequested);
    connect(m_topBar, &TopBarWidget::closeDocumentRequested, this, [this](const QString &id) {
        if (confirmCloseDocument(id)) m_documents->closeDocument(id);
    });
    connect(m_topBar, &TopBarWidget::undoRequested, m_documents, &IDocumentService::undo);
    connect(m_topBar, &TopBarWidget::redoRequested, m_documents, &IDocumentService::redo);
    connect(m_topBar, &TopBarWidget::syncClicked, this, [this]() {
        emit statusMessage(QStringLiteral("Sync backend is not connected."));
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
        if (label != QStringLiteral("Command Search")) {
            emit statusMessage(QStringLiteral("%1 (placeholder)").arg(label));
        }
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

void HeaderController::showFileError(const QString &message)
{
    emit statusMessage(message);
    QMessageBox::warning(m_window, QStringLiteral("NCAD file operation"), message);
}
void HeaderController::openDesign()
{
    const QString path = QFileDialog::getOpenFileName(m_window, QStringLiteral("Open CAD design"), {}, cad::inputFilter());
    if (path.isEmpty()) return;
    const auto result = m_documents->openFile(path);
    if (!result.ok) showFileError(result.error);
    else emit fileDocumentReady();
}
void HeaderController::importDesign()
{
    QString filters=cad::inputFilter();
    filters.replace(QStringLiteral("*.ncad "), QString());
    filters.replace(QStringLiteral("NCAD project (*.ncad);;"), QString());
    const QString path=QFileDialog::getOpenFileName(m_window,QStringLiteral("Import CAD geometry"),{},filters);
    if(path.isEmpty()) return;
    const auto result=m_documents->importFile(path);
    if(!result.ok) showFileError(result.error);
    else emit fileDocumentReady();
}
bool HeaderController::saveActive(bool choosePath)
{
    const auto doc=m_documents->activeDocument();
    if(doc.id.isEmpty()) return false;
    QString path=doc.filePath;
    if(choosePath||path.isEmpty()) {
        const QString suggested=path.isEmpty()?QDir::home().filePath(doc.name+QStringLiteral(".ncad")):path;
        path=QFileDialog::getSaveFileName(m_window,QStringLiteral("Save NCAD project"),suggested,cad::nativeFilter(),nullptr,QFileDialog::DontConfirmOverwrite);
        if(path.isEmpty()) return false;
        if(QFileInfo(path).suffix().isEmpty()) path+=QStringLiteral(".ncad");
        if(QFileInfo::exists(path)&&QMessageBox::question(m_window,QStringLiteral("Replace project"),
              QStringLiteral("Replace the existing file?\n%1").arg(path),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return false;
    }
    const auto result=m_documents->saveAs(path);
    if(!result.ok) showFileError(result.error);
    return result.ok;
}
void HeaderController::exportActive()
{
    const auto doc=m_documents->activeDocument(); if(doc.id.isEmpty()) return;
    QString selected;
    const QString suggested=doc.filePath.isEmpty()?QDir::home().filePath(doc.name):QFileInfo(doc.filePath).absolutePath()+QStringLiteral("/")+doc.name;
    QString path=QFileDialog::getSaveFileName(m_window,QStringLiteral("Export CAD geometry"),suggested,cad::outputFilter(),&selected,QFileDialog::DontConfirmOverwrite);
    if(path.isEmpty()) return;
    if(QFileInfo(path).suffix().isEmpty()) path+=QStringLiteral(".")+cad::extensionForFilter(selected);
    if(QFileInfo::exists(path)&&QMessageBox::question(m_window,QStringLiteral("Replace export"),
        QStringLiteral("Replace the existing file?\n%1").arg(path),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return;
    if(QFileInfo(path).suffix().compare(QStringLiteral("dxf"),Qt::CaseInsensitive)==0 &&
       QMessageBox::question(m_window,QStringLiteral("DXF wireframe export"),
         QStringLiteral("DXF export writes edges and points, not solids or feature history. Curves are approximated by line segments. Continue?"),
         QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return;
    const auto result=m_documents->exportFile(path);
    if(!result.ok) showFileError(result.error);
}
bool HeaderController::confirmCloseDocument(const QString &id)
{
    for(const auto &doc:m_documents->openDocuments()) if(doc.id==id&&doc.dirty) {
        const auto choice=QMessageBox::warning(m_window,QStringLiteral("Unsaved design"),
            QStringLiteral("Save changes to %1?").arg(doc.name),QMessageBox::Save|QMessageBox::Discard|QMessageBox::Cancel,QMessageBox::Save);
        if(choice==QMessageBox::Cancel) return false;
        if(choice==QMessageBox::Discard) return true;
        const QString previous=m_documents->activeDocument().id;
        m_documents->switchDocument(id);
        const bool saved=saveActive(false);
        if(previous!=id&&!previous.isEmpty())m_documents->switchDocument(previous);
        return saved;
    }
    return true;
}
bool HeaderController::confirmCloseAll()
{
    for(const auto &doc:m_documents->openDocuments()) if(!confirmCloseDocument(doc.id)) return false;
    return true;
}

void HeaderController::setHomeActive(bool active)
{
    m_homeActive = active;
    m_topBar->setHomeActive(active);
    syncWindowTitle(m_documents->activeDocument());
}

void HeaderController::syncDocuments()
{
    m_topBar->setDocuments(m_documents->openDocuments(), m_documents->activeDocument().id);
}

void HeaderController::syncWindowTitle(const DocumentInfo &doc)
{
    if (m_homeActive || doc.id.isEmpty()) {
        m_window->setWindowTitle(QStringLiteral("Home - NCAD"));
        return;
    }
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
