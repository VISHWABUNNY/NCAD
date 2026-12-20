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

    const QSize iconSz(14, 14);
    ui->homeButton->setIcon(icons::home());
    ui->homeButton->setIconSize(iconSz);
    ui->dataPanelButton->setIcon(icons::dataPanel());
    ui->dataPanelButton->setIconSize(iconSz);
    ui->fileMenuButton->setIcon(icons::fileMenu());
    ui->fileMenuButton->setIconSize(iconSz);
    ui->saveButton->setIcon(icons::save());
    ui->saveButton->setIconSize(iconSz);
    ui->undoButton->setIcon(icons::undo());
    ui->undoButton->setIconSize(iconSz);
    ui->redoButton->setIcon(icons::redo());
    ui->redoButton->setIconSize(iconSz);
    ui->newTabButton->setIcon(icons::plus());
    ui->newTabButton->setIconSize(QSize(13, 13));
    ui->syncButton->setIcon(icons::syncStatus());
    ui->syncButton->setIconSize(QSize(15, 15));
    ui->extensionsButton->setIcon(icons::extensions());
    ui->extensionsButton->setIconSize(iconSz);
    ui->pluginsButton->setIcon(icons::plugins());
    ui->pluginsButton->setIconSize(iconSz);
    ui->jobsButton->setIcon(icons::jobClock());
    ui->jobsButton->setIconSize(QSize(13, 13));
    ui->notificationsButton->setIcon(icons::bell());
    ui->notificationsButton->setIconSize(iconSz);
    ui->helpButton->setIcon(icons::helpCircle());
    ui->helpButton->setIconSize(QSize(15, 15));
}

void TopBarWidget::buildMenus()
{
    auto *fileMenu = new QMenu(ui->fileMenuButton);
    connect(fileMenu->addAction(QStringLiteral("New Design")), &QAction::triggered, this, &TopBarWidget::newDocumentRequested);
    connect(fileMenu->addAction(QStringLiteral("Open…")), &QAction::triggered, this, &TopBarWidget::openDocumentRequested);
    fileMenu->addSeparator();
    m_saveAction = fileMenu->addAction(QStringLiteral("Save"));
    m_saveAsAction = fileMenu->addAction(QStringLiteral("Save As…"));
    m_exportAction = fileMenu->addAction(QStringLiteral("Export…"));
    connect(m_saveAction, &QAction::triggered, this, &TopBarWidget::saveRequested);
    connect(m_saveAsAction, &QAction::triggered, this, &TopBarWidget::saveAsRequested);
    connect(m_exportAction, &QAction::triggered, this, &TopBarWidget::exportRequested);
    fileMenu->addSeparator();
    connect(fileMenu->addAction(QStringLiteral("Repeat Last Command")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Repeat Last Command"));
    });
    connect(fileMenu->addAction(QStringLiteral("Command Search…")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Command Search"));
    });
    connect(fileMenu->addAction(QStringLiteral("Cancel Active Command")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Cancel Active Command"));
    });
    connect(fileMenu->addAction(QStringLiteral("Finish Active Edit")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Finish Active Edit"));
    });
    connect(fileMenu->addAction(QStringLiteral("Recompute Design")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Recompute Design"));
    });
    connect(fileMenu->addAction(QStringLiteral("Switch Active Component")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Switch Active Component"));
    });
    fileMenu->addSeparator();
    m_closeActiveAction = fileMenu->addAction(QStringLiteral("Close Active Tab"));
    connect(m_closeActiveAction, &QAction::triggered, this, [this]() {
        if (!m_activeDocId.isEmpty()) {
            emit closeDocumentRequested(m_activeDocId);
        }
    });
    ui->fileMenuButton->setMenu(fileMenu);

    auto *undoMenu = new QMenu(ui->undoButton);
    QAction *undoEmpty = undoMenu->addAction(QStringLiteral("No history yet (backend stub)"));
    undoEmpty->setEnabled(false);
    ui->undoButton->setMenu(undoMenu);

    auto *redoMenu = new QMenu(ui->redoButton);
    QAction *redoEmpty = redoMenu->addAction(QStringLiteral("Nothing to redo (backend stub)"));
    redoEmpty->setEnabled(false);
    ui->redoButton->setMenu(redoMenu);

    auto *jobsMenu = new QMenu(ui->jobsButton);
    QAction *jobItem = jobsMenu->addAction(QStringLiteral("No background jobs (backend not connected)"));
    jobItem->setEnabled(false);
    ui->jobsButton->setMenu(jobsMenu);

    auto *notifMenu = new QMenu(ui->notificationsButton);
    QAction *notifEmpty = notifMenu->addAction(QStringLiteral("No new notifications"));
    notifEmpty->setEnabled(false);
    ui->notificationsButton->setMenu(notifMenu);

    auto *accountMenu = new QMenu(ui->avatarButton);
    connect(accountMenu->addAction(QStringLiteral("Preferences…")), &QAction::triggered, this, &TopBarWidget::settingsRequested);
    connect(accountMenu->addAction(QStringLiteral("Account Profile")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Account Profile"));
    });
    connect(accountMenu->addAction(QStringLiteral("Keyboard Shortcuts")), &QAction::triggered, this, [this]() {
        emit accountActionTriggered(QStringLiteral("Keyboard Shortcuts"));
    });
    ui->avatarButton->setMenu(accountMenu);
}

} // namespace ncad
