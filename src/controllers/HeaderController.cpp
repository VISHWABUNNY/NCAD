#include "controllers/HeaderController.h"
#include "ui_AboutDialog.h"
#include "ui_HeaderSettingsDialog.h"
#include "ui_HeaderCommandDialog.h"
#include "ui_HeaderTextDialog.h"
#include "ui_LocalBackupDialog.h"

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
#include <QAction>
#include <QApplication>
#include <QDesktopServices>
#include <QElapsedTimer>
#include <QKeySequence>
#include <QRegularExpression>
#include <QUrl>
#include <exception>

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
    connect(m_topBar, &TopBarWidget::syncClicked, this, &HeaderController::showBackupDialog);
    connect(m_topBar, &TopBarWidget::settingsRequested, this, [this]() { showSettings(false); });
    connect(m_topBar, &TopBarWidget::helpRequested, this, &HeaderController::showAboutDialog);
    connect(m_topBar, &TopBarWidget::accountActionTriggered, this, [this](const QString &label) {
        if (label == QStringLiteral("Command Search")) showCommandSearch();
        else if (label == QStringLiteral("Account Profile")) showSettings(true);
        else if (label == QStringLiteral("Keyboard Shortcuts")) showShortcuts();
    });
    connect(m_topBar, &TopBarWidget::historyRequested, this, [this](bool forward, int steps) {
        if (m_homeActive || steps < 1) return;
        for (int i = 0; i < steps; ++i) {
            if (forward && m_documents->canRedo()) m_documents->redo();
            else if (!forward && m_documents->canUndo()) m_documents->undo();
            else break;
        }
    });
    connect(m_topBar, &TopBarWidget::recentFileRequested, this, &HeaderController::openPath);
    connect(m_topBar, &TopBarWidget::clearRecentRequested, this, [this]() {
        m_local.clearRecentFiles(); refreshLocalMenus();
    });
    connect(m_topBar, &TopBarWidget::viewActivityRequested, this, [this]() {
        showTextDialog(QStringLiteral("File activity"), m_local.activity());
    });
    connect(m_topBar, &TopBarWidget::viewNotificationsRequested, this, [this]() {
        showTextDialog(QStringLiteral("Notifications"), m_local.notifications());
    });
    connect(m_topBar, &TopBarWidget::clearNotificationsRequested, this, [this]() {
        m_local.clearNotifications(); refreshLocalMenus();
    });
    connect(m_topBar, &TopBarWidget::recomputeRequested, this, [this]() {
        runFileOperation(QStringLiteral("Recompute body geometry"), [this]() { return m_documents->recompute(); });
    });
    refreshLocalMenus();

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
FileResult HeaderController::runFileOperation(const QString &operation, const std::function<FileResult()> &work)
{
    QElapsedTimer timer;
    timer.start();
    m_topBar->setJobCount(1);
    emit statusMessage(operation + QStringLiteral("…"));
    FileResult result;
    {
        QApplication::setOverrideCursor(Qt::WaitCursor);
        struct RestoreCursor { ~RestoreCursor() { QApplication::restoreOverrideCursor(); } } restore;
        try { result = work(); }
        catch (const std::exception &e) { result = {false, QString::fromUtf8(e.what())}; }
        catch (...) { result = {false, QStringLiteral("Unexpected CAD operation failure.")}; }
    }
    m_topBar->setJobCount(0);
    m_local.record(operation, result, timer.elapsed());
    refreshLocalMenus();
    if (!result.ok) showFileError(result.error);
    else emit statusMessage(operation + QStringLiteral(" completed."));
    return result;
}
void HeaderController::refreshLocalMenus()
{
    m_topBar->setRecentFiles(m_local.recentFiles());
    m_topBar->setActivity(m_local.activity());
    m_topBar->setNotifications(m_local.notifications());
    m_topBar->setProfileName(m_local.preferences().displayName);
}
void HeaderController::openPath(const QString &path)
{
    if (path.isEmpty()) return;
    const auto result = runFileOperation(QStringLiteral("Open %1").arg(QFileInfo(path).fileName()),
        [this, path]() { return m_documents->openFile(path); });
    if (!result.ok) return;
    m_local.rememberFile(path);
    refreshLocalMenus();
    emit fileDocumentReady();
}
void HeaderController::openDesign()
{
    openPath(QFileDialog::getOpenFileName(m_window, QStringLiteral("Open CAD design"), m_local.lastDirectory(), cad::inputFilter()));
}
void HeaderController::importDesign()
{
    QString filters = cad::inputFilter();
    filters.replace(QStringLiteral("*.ncad "), QString());
    filters.replace(QStringLiteral("NCAD project (*.ncad);;"), QString());
    const auto path = QFileDialog::getOpenFileName(m_window, QStringLiteral("Import CAD geometry"), m_local.lastDirectory(), filters);
    if (path.isEmpty()) return;
    if (QFileInfo(path).suffix().compare(QStringLiteral("ncad"), Qt::CaseInsensitive) == 0) {
        showFileError(QStringLiteral("Use Open for NCAD projects."));
        return;
    }
    // From Home, import into a new unsaved design; never mutate a hidden previously active tab.
    const auto result = runFileOperation(QStringLiteral("Import %1").arg(QFileInfo(path).fileName()), [this, path]() {
        return m_homeActive ? m_documents->openFile(path) : m_documents->importFile(path);
    });
    if (result.ok) emit fileDocumentReady();
}
bool HeaderController::saveActive(bool choosePath)
{
    const auto doc=m_documents->activeDocument();
    if(doc.id.isEmpty()) return false;
    QString path=doc.filePath;
    if(choosePath||path.isEmpty()) {
        const QString suggested=path.isEmpty()?QDir(m_local.lastDirectory()).filePath(doc.name+QStringLiteral(".ncad")):path;
        path=QFileDialog::getSaveFileName(m_window,QStringLiteral("Save NCAD project"),suggested,cad::nativeFilter(),nullptr,QFileDialog::DontConfirmOverwrite);
        if(path.isEmpty()) return false;
        if(QFileInfo(path).suffix().isEmpty()) path+=QStringLiteral(".ncad");
        if(QFileInfo::exists(path)&&QMessageBox::question(m_window,QStringLiteral("Replace project"),
              QStringLiteral("Replace the existing file?\n%1").arg(path),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return false;
    }
    const auto result = runFileOperation(QStringLiteral("Save %1").arg(QFileInfo(path).fileName()),
        [this, path]() { return m_documents->saveAs(path); });
    if (result.ok) { m_local.rememberFile(path); refreshLocalMenus(); }
    return result.ok;
}
void HeaderController::exportActive()
{
    const auto doc=m_documents->activeDocument(); if(doc.id.isEmpty()) return;
    QString selected;
    const QString suggested=doc.filePath.isEmpty()?QDir(m_local.lastDirectory()).filePath(doc.name):QFileInfo(doc.filePath).absolutePath()+QStringLiteral("/")+doc.name;
    QString path=QFileDialog::getSaveFileName(m_window,QStringLiteral("Export CAD geometry"),suggested,cad::outputFilter(),&selected,QFileDialog::DontConfirmOverwrite);
    if(path.isEmpty()) return;
    if(QFileInfo(path).suffix().isEmpty()) path+=QStringLiteral(".")+cad::extensionForFilter(selected);
    const auto suffix = QFileInfo(path).suffix().toLower();
    QStringList allowed;
    auto matches = QRegularExpression(QStringLiteral("\\*\\.([a-zA-Z0-9]+)")).globalMatch(selected);
    while (matches.hasNext()) allowed.append(matches.next().captured(1).toLower());
    if (!allowed.contains(suffix)) {
        showFileError(QStringLiteral("The filename extension must match the selected export format."));
        return;
    }
    if(QFileInfo::exists(path)&&QMessageBox::question(m_window,QStringLiteral("Replace export"),
        QStringLiteral("Replace the existing file?\n%1").arg(path),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return;
    if(QFileInfo(path).suffix().compare(QStringLiteral("dxf"),Qt::CaseInsensitive)==0 &&
       QMessageBox::question(m_window,QStringLiteral("DXF wireframe export"),
         QStringLiteral("DXF export writes edges and points, not solids or feature history. Curves are approximated by line segments. Continue?"),
         QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return;
    runFileOperation(QStringLiteral("Export %1").arg(QFileInfo(path).fileName()),
        [this, path]() { return m_documents->exportFile(path); });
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
    m_topBar->setHistory(m_documents->undoHistory(), m_documents->redoHistory());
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

void HeaderController::showSettings(bool profile)
{
    QDialog dialog(m_window);
    Ui::HeaderSettingsDialog ui;
    ui.setupUi(&dialog);
    const auto current = m_local.preferences();
    ui.nameEdit->setText(current.displayName);
    ui.unitsCombo->setCurrentText(current.defaultUnits);
    ui.backupFolderEdit->setText(current.backupFolder);
    ui.browserCheck->setChecked(current.browserVisible);
    ui.tabs->setCurrentIndex(profile ? 0 : 1);
    connect(ui.browseButton, &QPushButton::clicked, &dialog, [&]() {
        const auto path = QFileDialog::getExistingDirectory(&dialog, QStringLiteral("Choose a backup folder"), ui.backupFolderEdit->text());
        if (!path.isEmpty()) ui.backupFolderEdit->setText(path);
    });
    connect(ui.buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(ui.buttonBox, &QDialogButtonBox::accepted, &dialog, [&]() {
        const auto result = m_local.savePreferences({ui.nameEdit->text(), ui.unitsCombo->currentText(),
            ui.backupFolderEdit->text(), ui.browserCheck->isChecked()});
        if (!result.ok) { QMessageBox::warning(&dialog, QStringLiteral("NCAD Settings"), result.error); return; }
        dialog.accept();
    });
    if (dialog.exec() == QDialog::Accepted) {
        refreshLocalMenus();
        emit preferencesApplied(m_local.preferences().browserVisible);
        emit statusMessage(QStringLiteral("Local preferences saved."));
    }
}
void HeaderController::showBackupDialog()
{
    QDialog dialog(m_window);
    Ui::LocalBackupDialog ui;
    ui.setupUi(&dialog);
    auto refresh = [&]() {
        ui.folderEdit->setText(m_local.preferences().backupFolder);
        ui.backupButton->setEnabled(!m_documents->openDocuments().isEmpty());
    };
    refresh();
    ui.statusLabel->setText(QStringLiteral("%1 open design(s). Backups are local only. Restore a copy using File > Open.").arg(m_documents->openDocuments().size()));
    connect(ui.closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(ui.settingsButton, &QPushButton::clicked, &dialog, [&]() { showSettings(false); refresh(); });
    connect(ui.openFolderButton, &QPushButton::clicked, &dialog, [&]() {
        const auto folder = m_local.preferences().backupFolder;
        if (!QDir().mkpath(folder) || !QDesktopServices::openUrl(QUrl::fromLocalFile(folder)))
            ui.statusLabel->setText(QStringLiteral("Could not open the backup folder."));
    });
    connect(ui.backupButton, &QPushButton::clicked, &dialog, [&]() {
        QString published;
        const auto result = runFileOperation(QStringLiteral("Local backup"), [&]() {
            return m_local.backupAll(*m_documents, published);
        });
        ui.statusLabel->setText(result.ok ? QStringLiteral("Backup created:\n%1").arg(published) : result.error);
    });
    dialog.exec();
}
void HeaderController::showTextDialog(const QString &title, const QStringList &lines)
{
    QDialog dialog(m_window);
    Ui::HeaderTextDialog ui;
    ui.setupUi(&dialog);
    dialog.setWindowTitle(title);
    ui.detailsEdit->setPlainText(lines.isEmpty() ? QStringLiteral("No entries yet.") : lines.join(QLatin1Char('\n')));
    connect(ui.buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    dialog.exec();
}
void HeaderController::showShortcuts()
{
    QStringList lines;
    for (auto *action : m_topBar->commandActions()) {
        QStringList shortcuts;
        for (const auto &key : action->shortcuts()) shortcuts.append(key.toString(QKeySequence::NativeText));
        if (!shortcuts.isEmpty()) lines.append(action->text() + QStringLiteral("  —  ") + shortcuts.join(QStringLiteral(" / ")));
    }
    lines.append(QStringLiteral("Command Search  —  Ctrl+K"));
    showTextDialog(QStringLiteral("Keyboard Shortcuts"), lines);
}
void HeaderController::showCommandSearch()
{
    QDialog dialog(m_window);
    Ui::HeaderCommandDialog ui;
    ui.setupUi(&dialog);
    const auto actions = m_topBar->commandActions();
    auto populate = [&](const QString &query) {
        ui.commandList->clear();
        for (int i = 0; i < actions.size(); ++i) {
            auto *action = actions[i];
            if (!action->isEnabled() || !action->text().contains(query, Qt::CaseInsensitive)) continue;
            const QString shortcut = action->shortcut().toString(QKeySequence::NativeText);
            auto *item = new QListWidgetItem(action->icon(), action->text() +
                (shortcut.isEmpty() ? QString() : QStringLiteral("   ") + shortcut), ui.commandList);
            item->setData(Qt::UserRole, i);
        }
        if (ui.commandList->count()) ui.commandList->setCurrentRow(0);
        ui.buttonBox->button(QDialogButtonBox::Ok)->setEnabled(ui.commandList->count() > 0);
    };
    populate({});
    connect(ui.queryEdit, &QLineEdit::textChanged, &dialog, populate);
    connect(ui.buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(ui.buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(ui.commandList, &QListWidget::itemDoubleClicked, &dialog, [&dialog](QListWidgetItem *) { dialog.accept(); });
    ui.queryEdit->setFocus();
    if (dialog.exec() == QDialog::Accepted) {
        if (const auto *item = ui.commandList->currentItem()) {
            const int index = item->data(Qt::UserRole).toInt();
            if (index >= 0 && index < actions.size() && actions[index]->isEnabled()) actions[index]->trigger();
        }
    }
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
