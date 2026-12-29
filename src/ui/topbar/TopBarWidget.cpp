#include "ui/topbar/TopBarWidget.h"
#include "ui_TopBarWidget.h"

#include "ui/topbar/DocumentTabBar.h"

#include <QAction>
#include <QMenu>
#include <QPixmap>
#include <QSignalBlocker>
#include <QFileInfo>
#include <QKeySequence>
#include <QRegularExpression>
#include <functional>

namespace ncad {

TopBarWidget::TopBarWidget(QWidget *parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::TopBarWidget>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    // DocumentTabBar is promoted directly inside TopBarWidget.ui.
    m_tabBar = ui->tabsContainer;

    applyScaledLogo();
    buildMenus();

    connect(ui->homeButton, &QToolButton::clicked, this, [this]() {
        // A repeated Home click must not toggle the active indicator off.
        ui->homeButton->setChecked(true);
        emit homeClicked();
    });
    connect(ui->dataPanelButton, &QToolButton::toggled, this, &TopBarWidget::dataPanelToggled);
    connect(ui->saveButton, &QToolButton::clicked, this, &TopBarWidget::saveRequested);
    connect(ui->undoButton, &QToolButton::clicked, this, &TopBarWidget::undoRequested);
    connect(ui->redoButton, &QToolButton::clicked, this, &TopBarWidget::redoRequested);
    connect(ui->newTabButton, &QToolButton::clicked, this, &TopBarWidget::newDocumentRequested);
    connect(ui->syncButton, &QToolButton::clicked, this, &TopBarWidget::syncClicked);
    connect(ui->helpButton, &QToolButton::clicked, this, &TopBarWidget::helpRequested);

    connect(m_tabBar, &DocumentTabBar::tabActivated, this, &TopBarWidget::documentActivated);
    connect(m_tabBar, &DocumentTabBar::tabCloseRequested, this, &TopBarWidget::closeDocumentRequested);
}

TopBarWidget::~TopBarWidget() = default;

void TopBarWidget::setDocuments(const QVector<DocumentInfo> &docs, const QString &activeId)
{
    m_documents = docs;
    m_activeDocId = activeId;
    m_tabBar->setDocuments(m_documents, m_homeActive ? QString() : m_activeDocId);
    updateAvailability();
}

void TopBarWidget::setHomeActive(bool active)
{
    m_homeActive = active;
    const QSignalBlocker blocker(ui->homeButton);
    ui->homeButton->setChecked(active);
    // Browser is a workspace-only panel; preserve its checked state on Home.
    ui->dataPanelButton->setEnabled(!active);
    m_tabBar->setDocuments(m_documents, active ? QString() : m_activeDocId);
    updateAvailability();
}

void TopBarWidget::setUndoRedoEnabled(bool canUndo, bool canRedo)
{
    m_canUndo = canUndo;
    m_canRedo = canRedo;
    updateAvailability();
}

void TopBarWidget::setDataPanelChecked(bool visible)
{
    const QSignalBlocker blocker(ui->dataPanelButton);
    ui->dataPanelButton->setChecked(visible);
}

void TopBarWidget::setJobCount(int count)
{
    ui->jobsButton->setText(count > 0 ? QString::number(count) : QString());
}

void TopBarWidget::updateAvailability()
{
    const bool hasDocument = !m_activeDocId.isEmpty();
    const bool canEdit = hasDocument && !m_homeActive;
    ui->saveButton->setEnabled(hasDocument);
    for (auto *action : {ui->actionSave, ui->actionSaveAs, ui->actionExport, ui->actionClose})
        action->setEnabled(hasDocument);
    ui->actionUndo->setEnabled(canEdit && m_canUndo);
    ui->actionRedo->setEnabled(canEdit && m_canRedo);
    ui->undoButton->setEnabled(ui->actionUndo->isEnabled());
    ui->redoButton->setEnabled(ui->actionRedo->isEnabled());
    ui->actionRecompute->setEnabled(canEdit);
    ui->actionCancel->setEnabled(canEdit && m_canCancelCommand);
    ui->actionDataPanel->setEnabled(canEdit);
    // The backup dialog is available from Home, including when the document list is empty.
}

namespace {
void clearRows(QMenu *menu, QList<QAction *> &rows)
{
    for (auto *row : rows) { menu->removeAction(row); row->deleteLater(); }
    rows.clear();
}
void fillReadOnly(QMenu *menu, QAction *anchor, QList<QAction *> &rows, const QStringList &entries)
{
    clearRows(menu, rows);
    anchor->setVisible(entries.isEmpty());
    for (int i = 0; i < qMin(10, int(entries.size())); ++i) {
        auto *row = new QAction(anchor->icon(), entries[i].left(125).replace(QLatin1Char('&'), QStringLiteral("&&")), menu);
        row->setToolTip(entries[i]);
        row->setEnabled(false);
        menu->insertAction(anchor, row);
        rows.append(row);
    }
}
}

void TopBarWidget::setHistory(const QStringList &undo, const QStringList &redo)
{
    auto fill = [this](QMenu *menu, QAction *anchor, QList<QAction *> &rows, const QStringList &labels, bool forward) {
        clearRows(menu, rows);
        anchor->setVisible(labels.isEmpty());
        for (int i = 0; i < labels.size(); ++i) {
            auto *row = new QAction(anchor->icon(),
                QStringLiteral("%1  %2").arg(i + 1).arg(labels[i]).replace(QLatin1Char('&'), QStringLiteral("&&")), menu);
            menu->insertAction(anchor, row);
            rows.append(row);
            connect(row, &QAction::triggered, this, [this, forward, i]() { emit historyRequested(forward, i + 1); });
        }
    };
    fill(ui->undoMenu, ui->actionUndoEmpty, m_undoRows, undo, false);
    fill(ui->redoMenu, ui->actionRedoEmpty, m_redoRows, redo, true);
}
void TopBarWidget::setRecentFiles(const QStringList &paths)
{
    clearRows(ui->recentMenu, m_recentRows);
    ui->actionRecentEmpty->setVisible(paths.isEmpty());
    ui->actionClearRecent->setEnabled(!paths.isEmpty());
    for (const auto &path : paths) {
        auto *row = new QAction(ui->actionOpen->icon(), QFileInfo(path).fileName().replace(QLatin1Char('&'), QStringLiteral("&&")), ui->recentMenu);
        row->setToolTip(path);
        ui->recentMenu->insertAction(ui->actionRecentEmpty, row);
        m_recentRows.append(row);
        connect(row, &QAction::triggered, this, [this, path]() { emit recentFileRequested(path); });
    }
}
void TopBarWidget::setActivity(const QStringList &entries)
{
    fillReadOnly(ui->jobsMenu, ui->actionJobsEmpty, m_activityRows, entries);
}
void TopBarWidget::setNotifications(const QStringList &entries)
{
    fillReadOnly(ui->notificationsMenu, ui->actionNotificationsEmpty, m_notificationRows, entries);
    ui->actionClearNotifications->setEnabled(!entries.isEmpty());
    ui->notificationsButton->setToolTip(QStringLiteral("Notifications (%1)").arg(entries.size()));
}
void TopBarWidget::setProfileName(const QString &name)
{
    const auto parts = name.simplified().split(QLatin1Char(' '), Qt::SkipEmptyParts);
    QString initials = parts.isEmpty() ? QStringLiteral("L") : parts.first().left(1);
    if (parts.size() > 1) initials += parts.last().left(1);
    ui->avatarButton->setText(initials.toUpper());
    ui->avatarButton->setToolTip(QStringLiteral("Local profile: %1").arg(name.toHtmlEscaped()));
}
void TopBarWidget::setCommandCancellationAvailable(bool available)
{
    m_canCancelCommand = available;
    updateAvailability();
}
QList<QAction *> TopBarWidget::commandActions() const
{
    return {ui->actionHome, ui->actionDataPanel, ui->actionNewDesign, ui->actionOpen, ui->actionImport,
            ui->actionSave, ui->actionSaveAs, ui->actionExport, ui->actionClose,
            ui->actionUndo, ui->actionRedo, ui->actionRecompute, ui->actionCancel, ui->actionBackup,
            ui->actionPreferences, ui->actionAccount, ui->actionShortcuts, ui->actionHelp};
}

void TopBarWidget::applyScaledLogo()
{
    const QPixmap logo(QStringLiteral(":/brand/ncad_logo.png"));
    if (!logo.isNull()) {
        const qreal dpr = devicePixelRatioF();
        QPixmap scaled = logo.scaledToHeight(qRound(12 * dpr), Qt::SmoothTransformation);
        scaled.setDevicePixelRatio(dpr);
        ui->logoMark->setPixmap(scaled);
        ui->logoMark->setToolTip(QStringLiteral("NCAD"));
    }

}

void TopBarWidget::buildMenus()
{
    // Menu hierarchy, action labels, icons and default enabled states are
    // defined in TopBarWidget.ui. C++ only attaches menus and routes actions.
    ui->fileMenuButton->setMenu(ui->fileMenu);
    ui->undoButton->setMenu(ui->undoMenu);
    ui->redoButton->setMenu(ui->redoMenu);
    ui->jobsButton->setMenu(ui->jobsMenu);
    ui->notificationsButton->setMenu(ui->notificationsMenu);
    ui->avatarButton->setMenu(ui->accountMenu);

    m_saveAction = ui->actionSave;
    m_saveAsAction = ui->actionSaveAs;
    m_exportAction = ui->actionExport;
    m_closeActiveAction = ui->actionClose;
    connect(ui->actionNewDesign, &QAction::triggered, this, &TopBarWidget::newDocumentRequested);
    connect(ui->actionOpen, &QAction::triggered, this, &TopBarWidget::openDocumentRequested);
    connect(ui->actionImport, &QAction::triggered, this, &TopBarWidget::importDocumentRequested);
    // Register form-authored shortcuts on the persistent top bar.
    for (auto *action : commandActions()) addAction(action);
    addAction(ui->actionSearch);
    ui->actionRedo->setShortcuts({QKeySequence(QStringLiteral("Ctrl+Y")), QKeySequence(QStringLiteral("Ctrl+Shift+Z"))});
    connect(ui->actionUndo, &QAction::triggered, this, &TopBarWidget::undoRequested);
    connect(ui->actionRedo, &QAction::triggered, this, &TopBarWidget::redoRequested);
    connect(ui->actionDataPanel, &QAction::triggered, ui->dataPanelButton, &QToolButton::click);
    connect(ui->actionCancel, &QAction::triggered, this, &TopBarWidget::cancelCommandRequested);
    connect(ui->actionHome, &QAction::triggered, this, &TopBarWidget::homeClicked);
    connect(ui->actionBackup, &QAction::triggered, this, &TopBarWidget::syncClicked);
    connect(ui->actionHelp, &QAction::triggered, this, &TopBarWidget::helpRequested);
    connect(ui->actionRecompute, &QAction::triggered, this, &TopBarWidget::recomputeRequested);
    connect(ui->actionClearRecent, &QAction::triggered, this, &TopBarWidget::clearRecentRequested);
    connect(ui->actionActivity, &QAction::triggered, this, &TopBarWidget::viewActivityRequested);
    connect(ui->actionNotificationHistory, &QAction::triggered, this, &TopBarWidget::viewNotificationsRequested);
    connect(ui->actionClearNotifications, &QAction::triggered, this, &TopBarWidget::clearNotificationsRequested);
    connect(m_saveAction, &QAction::triggered, this, &TopBarWidget::saveRequested);
    connect(m_saveAsAction, &QAction::triggered, this, &TopBarWidget::saveAsRequested);
    connect(m_exportAction, &QAction::triggered, this, &TopBarWidget::exportRequested);
    connect(m_closeActiveAction, &QAction::triggered, this, [this]() {
        if (!m_activeDocId.isEmpty()) emit closeDocumentRequested(m_activeDocId);
    });
    connect(ui->actionPreferences, &QAction::triggered, this, &TopBarWidget::settingsRequested);

    const QVector<QPair<QAction *, QString>> commands = {
        {ui->actionSearch, QStringLiteral("Command Search")},
        {ui->actionAccount, QStringLiteral("Account Profile")},
        {ui->actionShortcuts, QStringLiteral("Keyboard Shortcuts")}
    };
    for (const auto &entry : commands)
        connect(entry.first, &QAction::triggered, this,
                [this, command = entry.second]() { emit accountActionTriggered(command); });
    updateAvailability();
}

} // namespace ncad
