#include "ui/home/HomeDashboardWidget.h"

#include "ui/icons/TopBarIcons.h"

#include <QAction>
#include <QButtonGroup>
#include <QComboBox>
#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLinearGradient>
#include <QLineEdit>
#include <QListWidget>
#include <QListView>
#include <QMenu>
#include <QPainter>
#include <QPaintEvent>
#include <QPixmap>
#include <QPolygon>
#include <QPushButton>
#include <QSize>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolButton>
#include <QVBoxLayout>

namespace ncad {
namespace {

void drawCube(QPainter &painter, const QPoint &center, int halfSize)
{
    const QPoint top(center.x(), center.y() - halfSize);
    const QPoint left(center.x() - halfSize, center.y() - halfSize / 2);
    const QPoint middle(center.x(), center.y());
    const QPoint right(center.x() + halfSize, center.y() - halfSize / 2);
    const QPoint bottomLeft(center.x() - halfSize, center.y() + halfSize / 2);
    const QPoint bottom(center.x(), center.y() + halfSize);
    const QPoint bottomRight(center.x() + halfSize, center.y() + halfSize / 2);

    QPolygon topFace;
    topFace << top << left << middle << right;
    QPolygon leftFace;
    leftFace << left << bottomLeft << bottom << middle;
    QPolygon rightFace;
    rightFace << middle << bottom << bottomRight << right;

    painter.setPen(QPen(QColor(QStringLiteral("#28364a")), 1.2));
    painter.setBrush(QColor(QStringLiteral("#9aacc8")));
    painter.drawPolygon(topFace);
    painter.setBrush(QColor(QStringLiteral("#7185a5")));
    painter.drawPolygon(leftFace);
    painter.setBrush(QColor(QStringLiteral("#8195b5")));
    painter.drawPolygon(rightFace);
}

QPixmap createFeatureArt(bool assembly)
{
    QPixmap art(126, 84);
    art.fill(Qt::transparent);
    QPainter painter(&art);
    painter.setRenderHint(QPainter::Antialiasing);

    if (assembly) {
        drawCube(painter, QPoint(51, 34), 15);
        drawCube(painter, QPoint(70, 50), 15);
        drawCube(painter, QPoint(50, 64), 12);
    } else {
        drawCube(painter, QPoint(63, 48), 25);
        painter.setPen(QPen(QColor(202, 217, 238, 90), 1));
        painter.drawEllipse(QRect(31, 12, 64, 64));
    }

    return art;
}

class HomeBannerWidget final : public QWidget {
public:
    explicit HomeBannerWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setObjectName(QStringLiteral("homeBanner"));
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        QLinearGradient background(rect().topLeft(), rect().bottomRight());
        background.setColorAt(0.0, QColor(QStringLiteral("#53617a")));
        background.setColorAt(1.0, QColor(QStringLiteral("#424f65")));
        painter.fillRect(rect(), background);

        painter.setPen(QPen(QColor(215, 225, 241, 18), 1));
        for (int x = -40; x < width() + 80; x += 74) {
            painter.drawLine(x, 0, x + 48, height());
        }
        painter.drawEllipse(QRect(width() / 4, -38, 100, 92));
        painter.drawEllipse(QRect(width() * 3 / 4, -58, 132, 108));
        painter.drawRect(QRect(width() / 2 - 210, 8, 92, 54));
        painter.setPen(QPen(QColor(QStringLiteral("#59677b")), 1));
        painter.drawLine(0, height() - 1, width(), height() - 1);
    }
};

} // namespace

HomeDashboardWidget::HomeDashboardWidget(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("homeDashboard"));
    setStyleSheet(QString::fromUtf8(R"(
QWidget#homeDashboard {
    background: #414d61;
    color: #e8edf5;
    font: 12px "Segoe UI";
}
QWidget#appToolbar {
    background: #202630;
    border-bottom: 1px solid #171c24;
}
QFrame#homeSidebar {
    background: #2e3541;
    border-right: 1px solid #29313c;
}
QLabel#brandLabel {
    color: #f3f5f8;
    font: 700 20px "Segoe UI";
}
QLabel#sideCaption {
    color: #a4afbf;
    font: 600 9px "Segoe UI";
}
QLabel#sectionCaption {
    color: #c2cad6;
    font: 600 10px "Segoe UI";
}
QLabel#pageTitle {
    color: #f3f5f8;
    font: 600 18px "Segoe UI";
}
QLabel#sectionTitle {
    color: #f0f3f8;
    font: 600 13px "Segoe UI";
}
QLabel#secondaryText {
    color: #c1cad8;
}
QToolButton#chromeIconButton {
    background: transparent;
    border: none;
    border-radius: 2px;
    color: #c7cfdb;
    min-width: 22px;
    min-height: 20px;
    padding: 1px 3px;
}
QToolButton#chromeIconButton:hover {
    background: #3b4554;
    color: #ffffff;
}
QToolButton#chromeHomeButton {
    background: #354e6d;
    border: 1px solid #486381;
    border-radius: 2px;
    min-width: 22px;
    min-height: 20px;
    padding: 1px 3px;
}
QToolButton#accountButton {
    background: #694db0;
    border: none;
    border-radius: 10px;
    color: #ffffff;
    font: 600 9px "Segoe UI";
    min-width: 20px;
    max-width: 20px;
    min-height: 20px;
    max-height: 20px;
}
QFrame#toolbarSeparator {
    background: #46505e;
    border: none;
    max-width: 1px;
}
QPushButton#sidebarAction {
    background: transparent;
    border: 1px solid #69768a;
    border-radius: 2px;
    color: #e4e9f1;
    padding: 5px 8px;
    text-align: left;
}
QPushButton#sidebarAction:hover {
    background: #3b4658;
}
QPushButton#sidebarNavActive {
    background: #424e61;
    border: none;
    border-left: 3px solid #20a5cf;
    color: #ffffff;
    padding: 6px 10px;
    text-align: left;
}
QPushButton#sidebarNavButton {
    background: transparent;
    border: none;
    color: #d3dae4;
    padding: 5px 13px;
    text-align: left;
}
QPushButton#sidebarNavButton:hover {
    background: #3a4556;
}
QWidget#homeBanner {
    border-bottom: 1px solid #59677b;
}
QLineEdit#searchField, QLineEdit#recentSearchField {
    background: #293342;
    border: 1px solid #252e3b;
    border-radius: 2px;
    color: #edf1f7;
    padding: 5px 9px;
}
QLineEdit#searchField {
    min-width: 290px;
    max-width: 420px;
}
QLineEdit#recentSearchField {
    min-width: 210px;
    max-width: 330px;
}
QLineEdit#searchField:focus, QLineEdit#recentSearchField:focus {
    border-color: #54a4cc;
}
QPushButton#bannerSearchButton {
    background: #455369;
    border: 1px solid #78869a;
    border-radius: 2px;
    color: #f0f3f8;
    padding: 4px 11px;
}
QPushButton#bannerSearchButton:hover {
    background: #53647c;
}
QFrame#featureCard {
    background: #3c485b;
    border: 1px solid #4f5c70;
    border-radius: 2px;
}
QLabel#cardTitle {
    color: #f2f4f8;
    font: 600 13px "Segoe UI";
}
QPushButton#featureActionPrimary, QPushButton#actionPrimary {
    background: #159bc5;
    border: 1px solid #20aed9;
    border-radius: 2px;
    color: #ffffff;
    padding: 4px 11px;
}
QPushButton#featureActionPrimary:hover, QPushButton#actionPrimary:hover {
    background: #1aaed8;
}
QPushButton#featureAction, QPushButton#actionButton {
    background: transparent;
    border: 1px solid #8794a7;
    border-radius: 2px;
    color: #f0f3f8;
    padding: 4px 11px;
}
QPushButton#featureAction:hover, QPushButton#actionButton:hover {
    background: #505d71;
}
QPushButton#actionButton:disabled {
    color: #8994a4;
    border-color: #667286;
}
QLabel#recentCount {
    color: #c4ccda;
    font: 10px "Segoe UI";
}
QToolButton#viewToggle {
    background: transparent;
    border: none;
    border-radius: 2px;
    color: #d4dce7;
    min-width: 22px;
    min-height: 22px;
    font: 15px "Segoe UI Symbol";
}
QToolButton#viewToggle:checked {
    background: #2f8db4;
    color: #ffffff;
}
QToolButton#refreshButton {
    background: transparent;
    border: none;
    color: #d4dce7;
    padding: 3px 7px;
}
QToolButton#refreshButton:hover {
    background: #536075;
}
QComboBox#recentFilter {
    background: #303a4a;
    border: 1px solid #56647a;
    border-radius: 2px;
    color: #eef2f7;
    padding: 3px 6px;
    min-width: 95px;
}
QTableWidget#recentTable {
    background: #3b4658;
    alternate-background-color: #404b5f;
    border: 1px solid #59667a;
    color: #edf1f7;
    gridline-color: transparent;
    selection-background-color: #276f91;
    outline: none;
}
QHeaderView::section {
    background: #303a4a;
    border: none;
    border-bottom: 1px solid #59667a;
    color: #e1e6ee;
    font: 600 10px "Segoe UI";
    padding: 6px 9px;
}
QTableWidget::item {
    border-bottom: 1px solid #4b5769;
    padding: 5px 9px;
}
QTableWidget::item:hover {
    background: #4a586d;
}
QTableWidget::item:selected {
    background: #276f91;
    color: #ffffff;
}
QListWidget#recentGrid {
    background: #3b4658;
    border: 1px solid #59667a;
    color: #edf1f7;
}
QListWidget#recentGrid::item {
    background: #414d61;
    border: 1px solid #59667a;
    padding: 6px;
}
QListWidget#recentGrid::item:selected {
    background: #276f91;
}
QLabel#emptyState {
    background: #3b4658;
    border: 1px solid #59667a;
    color: #c1cad8;
    padding: 20px;
}
QLabel#statusMessage {
    color: #ffe0a0;
    padding: 2px 0;
}
QFrame#exploreCard {
    background: transparent;
    border: none;
}
QLabel#exploreTitle {
    color: #e7ebf2;
    font: 600 10px "Segoe UI";
}
QLabel#exploreDescription {
    color: #c1cad8;
    font: 9px "Segoe UI";
}
)"));

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto *appToolbar = new QWidget(this);
    appToolbar->setObjectName(QStringLiteral("appToolbar"));
    appToolbar->setFixedHeight(26);
    auto *appToolbarLayout = new QHBoxLayout(appToolbar);
    appToolbarLayout->setContentsMargins(8, 2, 8, 2);
    appToolbarLayout->setSpacing(3);

    const auto addIconButton = [appToolbar, appToolbarLayout](const QString &tooltip, const QIcon &icon) {
        auto *button = new QToolButton(appToolbar);
        button->setObjectName(QStringLiteral("chromeIconButton"));
        button->setToolTip(tooltip);
        button->setIcon(icon);
        button->setIconSize(QSize(16, 16));
        button->setAutoRaise(true);
        appToolbarLayout->addWidget(button);
        return button;
    };

    auto *homeTool = new QToolButton(appToolbar);
    homeTool->setObjectName(QStringLiteral("chromeHomeButton"));
    homeTool->setToolTip(QStringLiteral("Home"));
    homeTool->setIcon(icons::home(QColor(QStringLiteral("#e4f2ff"))));
    homeTool->setIconSize(QSize(16, 16));
    homeTool->setAutoRaise(true);
    appToolbarLayout->addWidget(homeTool);

    auto *dataPanelButton = addIconButton(QStringLiteral("Projects"), icons::dataPanel());
    auto *fileMenuButton = addIconButton(QStringLiteral("File menu"), icons::fileMenu());
    auto *fileMenu = new QMenu(fileMenuButton);
    QAction *newDesignAction = fileMenu->addAction(QStringLiteral("New Design"));
    QAction *openDesignAction = fileMenu->addAction(QStringLiteral("Open..."));
    fileMenu->addSeparator();
    QAction *saveAction = fileMenu->addAction(QStringLiteral("Save"));
    fileMenuButton->setMenu(fileMenu);
    fileMenuButton->setPopupMode(QToolButton::InstantPopup);

    auto *saveButton = addIconButton(QStringLiteral("Save"), icons::save());
    m_undoButton = addIconButton(QStringLiteral("Undo"), icons::undo());
    m_redoButton = addIconButton(QStringLiteral("Redo"), icons::redo());
    m_undoButton->setEnabled(false);
    m_redoButton->setEnabled(false);

    auto *separator = new QFrame(appToolbar);
    separator->setObjectName(QStringLiteral("toolbarSeparator"));
    separator->setFrameShape(QFrame::VLine);
    appToolbarLayout->addWidget(separator);
    appToolbarLayout->addStretch(1);

    auto *plusButton = addIconButton(QStringLiteral("New Design"), icons::plus());
    auto *syncButton = addIconButton(QStringLiteral("Refresh"), icons::syncStatus());
    auto *extensionsButton = addIconButton(QStringLiteral("Extensions"), icons::extensions());
    auto *pluginsButton = addIconButton(QStringLiteral("Plugins"), icons::plugins());
    auto *jobsButton = addIconButton(QStringLiteral("Background jobs"), icons::jobClock());
    auto *notificationsButton = addIconButton(QStringLiteral("Notifications"), icons::bell());
    auto *helpButton = addIconButton(QStringLiteral("Help"), icons::helpCircle());
    auto *accountButton = new QToolButton(appToolbar);
    accountButton->setObjectName(QStringLiteral("accountButton"));
    accountButton->setText(QStringLiteral("NC"));
    accountButton->setToolTip(QStringLiteral("Account"));
    appToolbarLayout->addWidget(accountButton);
    rootLayout->addWidget(appToolbar);

    auto *body = new QWidget(this);
    auto *bodyLayout = new QHBoxLayout(body);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);

    auto *sidebar = new QFrame(body);
    sidebar->setObjectName(QStringLiteral("homeSidebar"));
    sidebar->setFixedWidth(178);
    auto *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(16, 27, 16, 16);
    sidebarLayout->setSpacing(8);

    auto *brand = new QLabel(QStringLiteral("NCAD"), sidebar);
    brand->setObjectName(QStringLiteral("brandLabel"));
    sidebarLayout->addWidget(brand);
    auto *caption = new QLabel(QStringLiteral("DESIGN WORKSPACE"), sidebar);
    caption->setObjectName(QStringLiteral("sideCaption"));
    sidebarLayout->addWidget(caption);

    auto *sidebarRule = new QFrame(sidebar);
    sidebarRule->setObjectName(QStringLiteral("sidebarRule"));
    sidebarRule->setFrameShape(QFrame::HLine);
    sidebarLayout->addWidget(sidebarRule);
    auto *openButton = new QPushButton(QStringLiteral("Open..."), sidebar);
    openButton->setObjectName(QStringLiteral("sidebarAction"));
    sidebarLayout->addWidget(openButton);
    auto *newButton = new QPushButton(QStringLiteral("New..."), sidebar);
    newButton->setObjectName(QStringLiteral("sidebarAction"));
    sidebarLayout->addWidget(newButton);

    auto *navCaption = new QLabel(QStringLiteral("MY NCAD"), sidebar);
    navCaption->setObjectName(QStringLiteral("sectionCaption"));
    sidebarLayout->addWidget(navCaption);
    auto *homeButton = new QPushButton(QStringLiteral("My NCAD"), sidebar);
    homeButton->setObjectName(QStringLiteral("sidebarNavActive"));
    homeButton->setEnabled(false);
    sidebarLayout->addWidget(homeButton);
    auto *projectsButton = new QPushButton(QStringLiteral("Projects"), sidebar);
    projectsButton->setObjectName(QStringLiteral("sidebarNavButton"));
    sidebarLayout->addWidget(projectsButton);
    auto *samplesButton = new QPushButton(QStringLiteral("Samples"), sidebar);
    samplesButton->setObjectName(QStringLiteral("sidebarNavButton"));
    sidebarLayout->addWidget(samplesButton);
    sidebarLayout->addStretch(1);
    bodyLayout->addWidget(sidebar);

    auto *mainColumn = new QWidget(body);
    auto *mainLayout = new QVBoxLayout(mainColumn);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    auto *banner = new HomeBannerWidget(mainColumn);
    banner->setFixedHeight(48);
    auto *bannerLayout = new QHBoxLayout(banner);
    bannerLayout->setContentsMargins(18, 7, 18, 7);
    m_searchField = new QLineEdit(banner);
    m_searchField->setObjectName(QStringLiteral("searchField"));
    m_searchField->setPlaceholderText(QStringLiteral("Search recent designs"));
    m_searchField->setFixedWidth(370);
    auto *bannerSearchButton = new QPushButton(QStringLiteral("Search"), banner);
    bannerSearchButton->setObjectName(QStringLiteral("bannerSearchButton"));
    bannerLayout->addStretch(1);
    bannerLayout->addWidget(m_searchField);
    bannerLayout->addWidget(bannerSearchButton);
    bannerLayout->addStretch(1);
    mainLayout->addWidget(banner);

    auto *content = new QWidget(mainColumn);
    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(20, 13, 26, 12);
    contentLayout->setSpacing(7);

    auto *title = new QLabel(QStringLiteral("Hi, welcome to NCAD"), content);
    title->setObjectName(QStringLiteral("pageTitle"));
    contentLayout->addWidget(title);

    auto *widgetsHeader = new QHBoxLayout();
    auto *widgetsChevron = new QLabel(QStringLiteral("⌄"), content);
    widgetsChevron->setObjectName(QStringLiteral("sectionTitle"));
    widgetsHeader->addWidget(widgetsChevron);
    auto *widgetsTitle = new QLabel(QStringLiteral("Widgets"), content);
    widgetsTitle->setObjectName(QStringLiteral("sectionTitle"));
    widgetsHeader->addWidget(widgetsTitle);
    widgetsHeader->addStretch(1);
    contentLayout->addLayout(widgetsHeader);

    auto *featureRow = new QHBoxLayout();
    featureRow->setSpacing(10);

    auto *workspaceCard = new QFrame(content);
    workspaceCard->setObjectName(QStringLiteral("featureCard"));
    workspaceCard->setMinimumHeight(88);
    auto *workspaceLayout = new QHBoxLayout(workspaceCard);
    workspaceLayout->setContentsMargins(10, 8, 10, 8);
    workspaceLayout->setSpacing(10);
    auto *workspaceCopy = new QVBoxLayout();
    workspaceCopy->setSpacing(3);
    auto *workspaceTitle = new QLabel(QStringLiteral("NCAD design workspace"), workspaceCard);
    workspaceTitle->setObjectName(QStringLiteral("cardTitle"));
    workspaceCopy->addWidget(workspaceTitle);
    auto *workspaceDescription = new QLabel(
        QStringLiteral("Create and explore designs in the full-screen 3D workspace."), workspaceCard);
    workspaceDescription->setObjectName(QStringLiteral("secondaryText"));
    workspaceDescription->setWordWrap(true);
    workspaceCopy->addWidget(workspaceDescription);
    auto *workspaceAction = new QPushButton(QStringLiteral("New design"), workspaceCard);
    workspaceAction->setObjectName(QStringLiteral("featureActionPrimary"));
    workspaceCopy->addWidget(workspaceAction, 0, Qt::AlignLeft);
    workspaceLayout->addLayout(workspaceCopy, 1);
    auto *workspaceArt = new QLabel(workspaceCard);
    workspaceArt->setPixmap(createFeatureArt(false));
    workspaceLayout->addWidget(workspaceArt);
    featureRow->addWidget(workspaceCard, 1);

    auto *sessionCard = new QFrame(content);
    sessionCard->setObjectName(QStringLiteral("featureCard"));
    sessionCard->setMinimumHeight(88);
    auto *sessionLayout = new QHBoxLayout(sessionCard);
    sessionLayout->setContentsMargins(10, 8, 10, 8);
    sessionLayout->setSpacing(10);
    auto *sessionCopy = new QVBoxLayout();
    sessionCopy->setSpacing(3);
    auto *sessionTitle = new QLabel(QStringLiteral("What's in NCAD"), sessionCard);
    sessionTitle->setObjectName(QStringLiteral("cardTitle"));
    sessionCopy->addWidget(sessionTitle);
    auto *sessionDescription = new QLabel(
        QStringLiteral("Explore the viewport, feature timeline and design tools."), sessionCard);
    sessionDescription->setObjectName(QStringLiteral("secondaryText"));
    sessionDescription->setWordWrap(true);
    sessionCopy->addWidget(sessionDescription);
    m_continueCardButton = new QPushButton(QStringLiteral("Continue design"), sessionCard);
    m_continueCardButton->setObjectName(QStringLiteral("featureAction"));
    sessionCopy->addWidget(m_continueCardButton, 0, Qt::AlignLeft);
    sessionLayout->addLayout(sessionCopy, 1);
    auto *sessionArt = new QLabel(sessionCard);
    sessionArt->setPixmap(createFeatureArt(true));
    sessionLayout->addWidget(sessionArt);
    featureRow->addWidget(sessionCard, 1);
    contentLayout->addLayout(featureRow);

    auto *startTitle = new QLabel(QStringLiteral("Start working"), content);
    startTitle->setObjectName(QStringLiteral("sectionTitle"));
    contentLayout->addWidget(startTitle);

    auto *actionsLayout = new QHBoxLayout();
    actionsLayout->setSpacing(6);
    auto *newAction = new QPushButton(QStringLiteral("+ New"), content);
    newAction->setObjectName(QStringLiteral("actionPrimary"));
    auto *assemblyAction = new QPushButton(QStringLiteral("New Assembly Design"), content);
    assemblyAction->setObjectName(QStringLiteral("actionButton"));
    auto *projectAction = new QPushButton(QStringLiteral("New Project"), content);
    projectAction->setObjectName(QStringLiteral("actionButton"));
    projectAction->setEnabled(false);
    projectAction->setToolTip(QStringLiteral("Project storage is not connected in this preview."));
    auto *openAction = new QPushButton(QStringLiteral("Open"), content);
    openAction->setObjectName(QStringLiteral("actionButton"));
    auto *uploadAction = new QPushButton(QStringLiteral("Upload"), content);
    uploadAction->setObjectName(QStringLiteral("actionButton"));
    uploadAction->setEnabled(false);
    uploadAction->setToolTip(QStringLiteral("File storage is not connected in this preview."));
    actionsLayout->addWidget(newAction);
    actionsLayout->addWidget(assemblyAction);
    actionsLayout->addWidget(projectAction);
    actionsLayout->addWidget(openAction);
    actionsLayout->addWidget(uploadAction);
    actionsLayout->addStretch(1);
    contentLayout->addLayout(actionsLayout);

    auto *recentHeader = new QHBoxLayout();
    auto *recentTitle = new QLabel(QStringLiteral("Recent"), content);
    recentTitle->setObjectName(QStringLiteral("sectionTitle"));
    recentHeader->addWidget(recentTitle);
    recentHeader->addStretch(1);
    m_recentCount = new QLabel(QStringLiteral("Available in this session"), content);
    m_recentCount->setObjectName(QStringLiteral("recentCount"));
    recentHeader->addWidget(m_recentCount);
    contentLayout->addLayout(recentHeader);

    auto *recentToolbar = new QHBoxLayout();
    recentToolbar->setSpacing(6);
    auto *viewGroup = new QButtonGroup(this);
    viewGroup->setExclusive(true);
    m_listViewButton = new QToolButton(content);
    m_listViewButton->setObjectName(QStringLiteral("viewToggle"));
    m_listViewButton->setText(QStringLiteral("≡"));
    m_listViewButton->setToolTip(QStringLiteral("List view"));
    m_listViewButton->setCheckable(true);
    m_listViewButton->setChecked(true);
    viewGroup->addButton(m_listViewButton);
    recentToolbar->addWidget(m_listViewButton);
    m_gridViewButton = new QToolButton(content);
    m_gridViewButton->setObjectName(QStringLiteral("viewToggle"));
    m_gridViewButton->setText(QStringLiteral("▦"));
    m_gridViewButton->setToolTip(QStringLiteral("Grid view"));
    m_gridViewButton->setCheckable(true);
    viewGroup->addButton(m_gridViewButton);
    recentToolbar->addWidget(m_gridViewButton);
    recentToolbar->addStretch(1);

    m_recentSearchField = new QLineEdit(content);
    m_recentSearchField->setObjectName(QStringLiteral("recentSearchField"));
    m_recentSearchField->setPlaceholderText(QStringLiteral("Search for recent designs"));
    m_recentSearchField->setFixedWidth(300);
    recentToolbar->addWidget(m_recentSearchField);
    m_filterCombo = new QComboBox(content);
    m_filterCombo->setObjectName(QStringLiteral("recentFilter"));
    m_filterCombo->addItem(QStringLiteral("All designs"), QStringLiteral("all"));
    m_filterCombo->addItem(QStringLiteral("Current"), QStringLiteral("current"));
    m_filterCombo->addItem(QStringLiteral("Unsaved"), QStringLiteral("unsaved"));
    recentToolbar->addWidget(m_filterCombo);
    auto *refreshButton = new QToolButton(content);
    refreshButton->setObjectName(QStringLiteral("refreshButton"));
    refreshButton->setText(QStringLiteral("Refresh"));
    refreshButton->setToolTip(QStringLiteral("Refresh session designs"));
    recentToolbar->addWidget(refreshButton);
    contentLayout->addLayout(recentToolbar);

    m_statusMessage = new QLabel(content);
    m_statusMessage->setObjectName(QStringLiteral("statusMessage"));
    contentLayout->addWidget(m_statusMessage);
    m_statusMessage->hide();

    m_recentViews = new QStackedWidget(content);
    m_recentTable = new QTableWidget(m_recentViews);
    m_recentTable->setObjectName(QStringLiteral("recentTable"));
    m_recentTable->setColumnCount(5);
    m_recentTable->setHorizontalHeaderLabels({
        QStringLiteral("Name"),
        QStringLiteral("Type"),
        QStringLiteral("Location"),
        QStringLiteral("Units"),
        QStringLiteral("Status")
    });
    m_recentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_recentTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_recentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_recentTable->setAlternatingRowColors(true);
    m_recentTable->setShowGrid(false);
    m_recentTable->verticalHeader()->setVisible(false);
    m_recentTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_recentTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_recentTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_recentTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_recentTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_recentTable->setMinimumHeight(120);
    m_recentViews->addWidget(m_recentTable);

    m_recentGrid = new QListWidget(m_recentViews);
    m_recentGrid->setObjectName(QStringLiteral("recentGrid"));
    m_recentGrid->setViewMode(QListView::IconMode);
    m_recentGrid->setFlow(QListView::LeftToRight);
    m_recentGrid->setWrapping(true);
    m_recentGrid->setResizeMode(QListView::Adjust);
    m_recentGrid->setMovement(QListView::Static);
    m_recentGrid->setGridSize(QSize(180, 90));
    m_recentGrid->setIconSize(QSize(42, 42));
    m_recentGrid->setSpacing(5);
    m_recentViews->addWidget(m_recentGrid);

    m_emptyState = new QLabel(m_recentViews);
    m_emptyState->setObjectName(QStringLiteral("emptyState"));
    m_emptyState->setAlignment(Qt::AlignCenter);
    m_recentViews->addWidget(m_emptyState);
    contentLayout->addWidget(m_recentViews, 1);

    auto *exploreTitle = new QLabel(QStringLiteral("Ways to explore"), content);
    exploreTitle->setObjectName(QStringLiteral("sectionTitle"));
    contentLayout->addWidget(exploreTitle);
    auto *exploreRow = new QHBoxLayout();
    exploreRow->setSpacing(14);
    const auto addExploreItem = [content, exploreRow](const QString &titleText, const QString &description) {
        auto *item = new QFrame(content);
        item->setObjectName(QStringLiteral("exploreCard"));
        auto *itemLayout = new QVBoxLayout(item);
        itemLayout->setContentsMargins(0, 0, 0, 0);
        itemLayout->setSpacing(2);
        auto *itemTitle = new QLabel(titleText, item);
        itemTitle->setObjectName(QStringLiteral("exploreTitle"));
        itemLayout->addWidget(itemTitle);
        auto *itemDescription = new QLabel(description, item);
        itemDescription->setObjectName(QStringLiteral("exploreDescription"));
        itemDescription->setWordWrap(true);
        itemLayout->addWidget(itemDescription);
        exploreRow->addWidget(item, 1);
    };
    addExploreItem(QStringLiteral("3D viewport"), QStringLiteral("Inspect your design in the workspace."));
    addExploreItem(QStringLiteral("Sketch tools"), QStringLiteral("Create and edit 2D profiles."));
    addExploreItem(QStringLiteral("Design history"), QStringLiteral("Review feature steps on the timeline."));
    addExploreItem(QStringLiteral("Scene browser"), QStringLiteral("Navigate bodies and components."));
    addExploreItem(QStringLiteral("Properties"), QStringLiteral("Adjust settings for a selection."));
    addExploreItem(QStringLiteral("View controls"), QStringLiteral("Change orientation and camera view."));
    contentLayout->addLayout(exploreRow);

    mainLayout->addWidget(content, 1);
    bodyLayout->addWidget(mainColumn, 1);
    rootLayout->addWidget(body, 1);

    connect(openButton, &QPushButton::clicked, this, &HomeDashboardWidget::openDesignRequested);
    connect(homeTool, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QString());
    });
    connect(newButton, &QPushButton::clicked, this, &HomeDashboardWidget::newDesignRequested);
    connect(newAction, &QPushButton::clicked, this, &HomeDashboardWidget::newDesignRequested);
    connect(workspaceAction, &QPushButton::clicked, this, &HomeDashboardWidget::newDesignRequested);
    connect(assemblyAction, &QPushButton::clicked, this, &HomeDashboardWidget::newAssemblyRequested);
    connect(openAction, &QPushButton::clicked, this, &HomeDashboardWidget::openDesignRequested);
    connect(dataPanelButton, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Project storage is not connected in this preview."));
    });
    connect(newDesignAction, &QAction::triggered, this, &HomeDashboardWidget::newDesignRequested);
    connect(openDesignAction, &QAction::triggered, this, &HomeDashboardWidget::openDesignRequested);
    connect(saveAction, &QAction::triggered, this, &HomeDashboardWidget::saveRequested);
    connect(saveButton, &QToolButton::clicked, this, &HomeDashboardWidget::saveRequested);
    connect(m_undoButton, &QToolButton::clicked, this, &HomeDashboardWidget::undoRequested);
    connect(m_redoButton, &QToolButton::clicked, this, &HomeDashboardWidget::redoRequested);
    connect(plusButton, &QToolButton::clicked, this, &HomeDashboardWidget::newDesignRequested);
    connect(syncButton, &QToolButton::clicked, this, &HomeDashboardWidget::refreshRequested);
    connect(extensionsButton, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Extensions are not connected in this preview."));
    });
    connect(pluginsButton, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Plugins are not connected in this preview."));
    });
    connect(jobsButton, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("There are no background jobs."));
    });
    connect(notificationsButton, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("There are no new notifications."));
    });
    connect(helpButton, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Help is not connected in this preview."));
    });
    connect(accountButton, &QToolButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Account services are not connected in this preview."));
    });
    connect(projectsButton, &QPushButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Project storage is not connected in this preview."));
    });
    connect(samplesButton, &QPushButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Sample designs are not available in this preview."));
    });
    connect(m_continueCardButton, &QPushButton::clicked, this, [this]() {
        if (!m_activeDocumentId.isEmpty()) {
            emit documentRequested(m_activeDocumentId);
        }
    });
    connect(bannerSearchButton, &QPushButton::clicked, this, [this]() {
        m_recentTable->setFocus(Qt::OtherFocusReason);
    });
    connect(m_searchField, &QLineEdit::textChanged, this, [this](const QString &text) {
        if (m_recentSearchField->text() != text) {
            const QSignalBlocker blocker(m_recentSearchField);
            m_recentSearchField->setText(text);
        }
        filterRecentDocuments(text);
    });
    connect(m_recentSearchField, &QLineEdit::textChanged, this, [this](const QString &text) {
        if (m_searchField->text() != text) {
            const QSignalBlocker blocker(m_searchField);
            m_searchField->setText(text);
        }
        filterRecentDocuments(text);
    });
    connect(m_filterCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this]() {
        filterRecentDocuments(m_recentSearchField->text());
    });
    connect(m_listViewButton, &QToolButton::clicked, this, [this]() {
        filterRecentDocuments(m_recentSearchField->text());
    });
    connect(m_gridViewButton, &QToolButton::clicked, this, [this]() {
        filterRecentDocuments(m_recentSearchField->text());
    });
    connect(refreshButton, &QToolButton::clicked, this, &HomeDashboardWidget::refreshRequested);
    connect(m_recentTable, &QTableWidget::cellDoubleClicked, this, [this](int row, int) {
        const QTableWidgetItem *item = m_recentTable->item(row, 0);
        if (item) {
            emit documentRequested(item->data(Qt::UserRole).toString());
        }
    });
    connect(m_recentGrid, &QListWidget::itemDoubleClicked, this, [this](const QListWidgetItem *item) {
        emit documentRequested(item->data(Qt::UserRole).toString());
    });
}

void HomeDashboardWidget::setRecentDocuments(const QVector<DocumentInfo> &documents,
                                             const QString &activeDocumentId)
{
    m_documents = documents;
    m_activeDocumentId = activeDocumentId;
    m_continueCardButton->setEnabled(!m_activeDocumentId.isEmpty());
    m_recentTable->setRowCount(m_documents.size());
    m_recentGrid->clear();

    for (int row = 0; row < m_documents.size(); ++row) {
        const DocumentInfo &document = m_documents.at(row);
        const QString status = document.id == m_activeDocumentId
            ? (document.dirty ? QStringLiteral("Current / Unsaved") : QStringLiteral("Current"))
            : (document.dirty ? QStringLiteral("Unsaved") : QStringLiteral("Open"));

        auto *nameItem = new QTableWidgetItem(document.name);
        nameItem->setData(Qt::UserRole, document.id);
        m_recentTable->setItem(row, 0, nameItem);
        m_recentTable->setItem(row, 1, new QTableWidgetItem(document.designType));
        m_recentTable->setItem(row, 2, new QTableWidgetItem(QStringLiteral("Current session")));
        m_recentTable->setItem(row, 3, new QTableWidgetItem(document.units));
        m_recentTable->setItem(row, 4, new QTableWidgetItem(status));

        auto *gridItem = new QListWidgetItem(QIcon(createFeatureArt(false)), document.name);
        gridItem->setData(Qt::UserRole, document.id);
        gridItem->setData(Qt::UserRole + 1,
                          QStringLiteral("%1 %2 %3 %4 %5")
                              .arg(document.name, document.designType, document.units,
                                   QStringLiteral("Current session"), status));
        gridItem->setData(Qt::UserRole + 2, status);
        gridItem->setToolTip(QStringLiteral("%1\n%2 | %3").arg(document.name, document.designType, document.units));
        m_recentGrid->addItem(gridItem);
    }

    filterRecentDocuments(m_recentSearchField->text());
}

void HomeDashboardWidget::setStatusMessage(const QString &message)
{
    m_statusMessage->setText(message);
    m_statusMessage->setVisible(!message.isEmpty());
}

void HomeDashboardWidget::setUndoRedoEnabled(bool canUndo, bool canRedo)
{
    m_undoButton->setEnabled(canUndo);
    m_redoButton->setEnabled(canRedo);
}

void HomeDashboardWidget::filterRecentDocuments(const QString &query)
{
    const QString filter = m_filterCombo->currentData().toString();
    int visibleRows = 0;

    for (int row = 0; row < m_recentTable->rowCount(); ++row) {
        QString searchableText;
        for (int column = 0; column < m_recentTable->columnCount(); ++column) {
            const QTableWidgetItem *item = m_recentTable->item(row, column);
            if (item) {
                searchableText += item->text() + QLatin1Char(' ');
            }
        }
        const QString status = m_recentTable->item(row, 4)->text();
        const bool matchesFilter = filter == QStringLiteral("all")
            || (filter == QStringLiteral("current") && status.contains(QStringLiteral("Current")))
            || (filter == QStringLiteral("unsaved") && status.contains(QStringLiteral("Unsaved")));
        const bool matches = matchesFilter && (query.isEmpty()
            || searchableText.contains(query, Qt::CaseInsensitive));
        m_recentTable->setRowHidden(row, !matches);
        m_recentGrid->item(row)->setHidden(!matches);
        if (matches) {
            ++visibleRows;
        }
    }

    m_recentCount->setText(QStringLiteral("%1 designs in this session").arg(m_documents.size()));
    if (visibleRows == 0) {
        m_emptyState->setText(m_documents.isEmpty()
            ? QStringLiteral("No recent designs yet. Create a new design to get started.")
            : QStringLiteral("No designs match your search or filter."));
        m_recentViews->setCurrentWidget(m_emptyState);
    } else if (m_gridViewButton->isChecked()) {
        m_recentViews->setCurrentWidget(m_recentGrid);
    } else {
        m_recentViews->setCurrentWidget(m_recentTable);
    }
}

} // namespace ncad
