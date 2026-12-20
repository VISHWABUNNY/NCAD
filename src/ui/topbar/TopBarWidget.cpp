#include "ui/topbar/TopBarWidget.h"
#include "ui_TopBarWidget.h"

#include "ui/icons/TopBarIcons.h"
#include "ui/topbar/DocumentTabBar.h"

#include <QAction>
#include <QMenu>
#include <QPixmap>
#include <QSignalBlocker>

namespace ncad {

TopBarWidget::TopBarWidget(QWidget *parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::TopBarWidget>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    // DocumentTabBar is promoted directly inside TopBarWidget.ui.
    m_tabBar = ui->tabsContainer;

    applyIconsAndLogo();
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
    connect(ui->extensionsButton, &QToolButton::clicked, this, &TopBarWidget::extensionsClicked);
    connect(ui->pluginsButton, &QToolButton::clicked, this, &TopBarWidget::pluginsClicked);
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
    const bool hasDocument = !m_activeDocId.isEmpty();
    ui->saveButton->setEnabled(hasDocument);
    for (QAction *action : {m_saveAction, m_saveAsAction, m_exportAction, m_closeActiveAction}) {
        if (action) {
            action->setEnabled(hasDocument);
        }
    }
}

void TopBarWidget::setHomeActive(bool active)
{
    m_homeActive = active;
    const QSignalBlocker blocker(ui->homeButton);
    ui->homeButton->setChecked(active);
    // Browser is a workspace-only panel; preserve its checked state on Home.
    ui->dataPanelButton->setEnabled(!active);
    m_tabBar->setDocuments(m_documents, active ? QString() : m_activeDocId);
}

void TopBarWidget::setUndoRedoEnabled(bool canUndo, bool canRedo)
{
    ui->undoButton->setEnabled(canUndo);
    ui->redoButton->setEnabled(canRedo);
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

void TopBarWidget::applyIconsAndLogo()
{
    const QPixmap logo(QStringLiteral(":/brand/ncad_logo.png"));
    if (!logo.isNull()) {
        const qreal dpr = devicePixelRatioF();
        QPixmap scaled = logo.scaledToHeight(qRound(12 * dpr), Qt::SmoothTransformation);
        scaled.setDevicePixelRatio(dpr);
        ui->logoMark->setPixmap(scaled);
        ui->logoMark->setToolTip(QStringLiteral("NCAD"));
    }

    ui->homeButton->setIcon(icons::home());
    ui->dataPanelButton->setIcon(icons::dataPanel());
    ui->fileMenuButton->setIcon(icons::fileMenu());
    ui->saveButton->setIcon(icons::save());
    ui->undoButton->setIcon(icons::undo());
    ui->redoButton->setIcon(icons::redo());
    ui->newTabButton->setIcon(icons::plus());
    ui->syncButton->setIcon(icons::syncStatus());
    ui->extensionsButton->setIcon(icons::extensions());
    ui->pluginsButton->setIcon(icons::plugins());
    ui->jobsButton->setIcon(icons::jobClock());
    ui->notificationsButton->setIcon(icons::bell());
    ui->helpButton->setIcon(icons::helpCircle());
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
    connect(m_saveAction, &QAction::triggered, this, &TopBarWidget::saveRequested);
    connect(m_saveAsAction, &QAction::triggered, this, &TopBarWidget::saveAsRequested);
    connect(m_exportAction, &QAction::triggered, this, &TopBarWidget::exportRequested);
    connect(m_closeActiveAction, &QAction::triggered, this, [this]() {
        if (!m_activeDocId.isEmpty()) emit closeDocumentRequested(m_activeDocId);
    });
    connect(ui->actionPreferences, &QAction::triggered, this, &TopBarWidget::settingsRequested);

    const QVector<QPair<QAction *, QString>> commands = {
        {ui->actionRepeat, QStringLiteral("Repeat Last Command")},
        {ui->actionSearch, QStringLiteral("Command Search")},
        {ui->actionCancel, QStringLiteral("Cancel Active Command")},
        {ui->actionFinish, QStringLiteral("Finish Active Edit")},
        {ui->actionRecompute, QStringLiteral("Recompute Design")},
        {ui->actionSwitch, QStringLiteral("Switch Active Component")},
        {ui->actionAccount, QStringLiteral("Account Profile")},
        {ui->actionShortcuts, QStringLiteral("Keyboard Shortcuts")}
    };
    for (const auto &entry : commands) {
        connect(entry.first, &QAction::triggered, this,
                [this, command = entry.second]() { emit accountActionTriggered(command); });
    }
}

} // namespace ncad
