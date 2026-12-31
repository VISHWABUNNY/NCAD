#include "ui/ribbon/RibbonWidget.h"
#include "core/DesignTypePolicy.h"
#include "ui_RibbonGroupWidget.h"
#include "ui_RibbonSeparator.h"
#include "ui_RibbonToolButton.h"
#include "ui_RibbonWidget.h"
#include "ui_RibbonCustomizeMenu.h"
#include "ui/icons/MenuIcons.h"

#include "ui/icons/RibbonIcons.h"
#include "ui/ribbon/RibbonCatalog.h"

#include <QAction>
#include <QFrame>
#include <QMenu>
#include <QPushButton>
#include <QSignalBlocker>
#include <QStyle>
#include <QToolButton>
#include <functional>

namespace ncad {

namespace {

QString workspaceLabel(WorkspaceMode mode)
{
    switch (mode) {
    case WorkspaceMode::Design: return QStringLiteral("DESIGN");
    case WorkspaceMode::Render: return QStringLiteral("RENDER");
    case WorkspaceMode::Animation: return QStringLiteral("ANIMATION");
    case WorkspaceMode::Simulation: return QStringLiteral("SIMULATION");
    case WorkspaceMode::Manufacture: return QStringLiteral("MANUFACTURE");
    case WorkspaceMode::Drawing: return QStringLiteral("DRAWING");
    }
    return QStringLiteral("DESIGN");
}

void populateSubmenu(QMenu *menu,
                     const QVector<RibbonMenuItemSpec> &items,
                     const std::function<void(const RibbonMenuItemSpec &)> &onTrigger)
{
    for (const auto &item : items) {
        const QString displayText = item.optionalCapability
            ? QStringLiteral("%1  (Optional)").arg(item.label)
            : item.label;

        const QIcon icon = menu_icons::iconFor(item.iconKey);
        if (!item.children.isEmpty()) {
            QMenu *sub = menu->addMenu(icon, displayText);
            sub->menuAction()->setIconVisibleInMenu(true);
            // Also provide a direct command action at top of submenu so the
            // parent command itself is executable as well as its variants.
            QAction *openMain = sub->addAction(icon, QStringLiteral("%1…").arg(item.label));
            openMain->setIconVisibleInMenu(true);
            openMain->setToolTip(item.optionalCapability
                ? QStringLiteral("Optional capability — requires kernel or translator validation")
                : QStringLiteral("Open %1 command dialog").arg(item.label));
            QObject::connect(openMain, &QAction::triggered, menu, [item, onTrigger]() {
                onTrigger(item);
            });
            sub->addSeparator();
            populateSubmenu(sub, item.children, onTrigger);
        } else {
            QAction *action = menu->addAction(icon, displayText);
            action->setIconVisibleInMenu(true);
            action->setToolTip(item.optionalCapability
                ? QStringLiteral("Optional capability — requires kernel or translator validation")
                : item.label);
            QObject::connect(action, &QAction::triggered, menu, [item, onTrigger]() {
                onTrigger(item);
            });
        }
    }
}

} // namespace

RibbonWidget::RibbonWidget(QWidget *parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::RibbonWidget>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    buildWorkspaceMenu();
    bindTabs();
    applyTabVisibility();
    buildCustomizeMenu();
    rebuildGroups(m_activeTab);
}

RibbonWidget::~RibbonWidget() = default;

void RibbonWidget::setActiveTab(RibbonTab tab)
{
    if (auto *btn = m_tabButtons.value(tab, nullptr)) {
        const QSignalBlocker blocker(btn);
        btn->setChecked(true);
    }
    if (m_activeTab != tab) {
        m_activeTab = tab;
    }
    if (m_workspace != WorkspaceMode::Drawing) {
        rebuildGroups(m_activeTab);
        buildCustomizeMenu();
    }
}

void RibbonWidget::setActiveWorkspace(WorkspaceMode mode)
{
    m_workspace = mode;
    ui->workspaceButton->setText(workspaceLabel(mode));
    applyTabVisibility();
    if (mode == WorkspaceMode::Drawing) {
        const auto &dtabs = drawingCatalog();
        const int idx = qBound(0, m_activeDrawingTab, qMax(0, int(dtabs.size()) - 1));
        rebuildGroupList(dtabs.value(idx).groups);
    } else {
        rebuildGroups(m_activeTab);
    }
}

void RibbonWidget::selectWorkspace(WorkspaceMode mode)
{
    setActiveWorkspace(mode);
    emit workspaceChanged(mode);
}

void RibbonWidget::setDesignType(DesignType type)
{
    m_designType = type;
    const WorkspaceMode ws = defaultWorkspaceFor(type);
    const RibbonTab preferredTab = defaultRibbonTabFor(type);
    m_workspace = ws;
    m_activeTab = preferredTab;
    m_activeDrawingTab = 0;
    ui->workspaceButton->setText(workspaceLabel(ws));
    applyTabVisibility();
    if (auto *btn = m_tabButtons.value(m_activeTab, nullptr)) {
        const QSignalBlocker blocker(btn);
        btn->setChecked(true);
    }
    if (!m_drawingTabButtons.isEmpty()) {
        const QSignalBlocker blocker(m_drawingTabButtons.first());
        m_drawingTabButtons.first()->setChecked(true);
    }
    if (m_workspace == WorkspaceMode::Drawing) {
        rebuildGroupList(drawingCatalog().first().groups);
    } else {
        rebuildGroups(m_activeTab);
    }
    buildCustomizeMenu();
}

void RibbonWidget::applyTabVisibility()
{
    const bool drawing = (m_workspace == WorkspaceMode::Drawing);
    for (auto it = m_tabButtons.cbegin(); it != m_tabButtons.cend(); ++it) {
        const RibbonTab tab = it.key();
        const bool allowed = !m_hiddenTabs.contains(tab) &&
                             policy::isDesignTabVisible(m_designType, m_workspace, tab, m_contextualMode);
        it.value()->setVisible(allowed);
    }
    for (int i = 0; i < m_drawingTabButtons.size(); ++i) {
        m_drawingTabButtons[i]->setVisible(drawing);
    }
}

void RibbonWidget::setActiveToolId(const QString &toolId)
{
    m_activeToolId = toolId;
    for (auto it = m_toolButtons.cbegin(); it != m_toolButtons.cend(); ++it) {
        const QSignalBlocker blocker(it.value());
        it.value()->setChecked(it.key() == toolId);
    }
}

void RibbonWidget::setContextualMode(ContextualMode mode)
{
    m_contextualMode = mode;
    applyTabVisibility();
    if (mode == ContextualMode::SketchEdit && m_designType != DesignType::Assembly && m_designType != DesignType::Drawing) {
        setActiveTab(RibbonTab::Sketch);
    } else if (mode == ContextualMode::FormEdit && m_designType != DesignType::Assembly && m_designType != DesignType::Drawing) {
        setActiveTab(RibbonTab::Form);
    } else if (mode == ContextualMode::FlatPatternEdit && m_designType != DesignType::Assembly && m_designType != DesignType::Drawing) {
        setActiveTab(RibbonTab::SheetMetal);
    } else if (mode == ContextualMode::MeshEdit && m_designType != DesignType::Assembly && m_designType != DesignType::Drawing) {
        setActiveTab(RibbonTab::Mesh);
    } else if (mode == ContextualMode::ConfigurationEdit && m_designType != DesignType::Drawing) {
        setActiveTab(RibbonTab::Manage);
    } else if (mode == ContextualMode::None && (m_activeTab == RibbonTab::Sketch || m_activeTab == RibbonTab::Form)) {
        setActiveTab(defaultRibbonTabFor(m_designType));
    }
    buildCustomizeMenu();
}

void RibbonWidget::buildWorkspaceMenu()
{
    const QVector<QPair<WorkspaceMode, QAction *>> items = {
        {WorkspaceMode::Design, ui->actionWorkspaceDesign},
        {WorkspaceMode::Drawing, ui->actionWorkspaceDrawing},
        {WorkspaceMode::Render, ui->actionWorkspaceRender},
        {WorkspaceMode::Animation, ui->actionWorkspaceAnimation},
        {WorkspaceMode::Simulation, ui->actionWorkspaceSimulation},
        {WorkspaceMode::Manufacture, ui->actionWorkspaceManufacture}
    };
    for (const auto &entry : items) {
        const WorkspaceMode mode = entry.first;
        connect(entry.second, &QAction::triggered, this, [this, mode]() {
            selectWorkspace(mode);
        });
    }
    ui->workspaceButton->setMenu(ui->workspaceMenu);
}

void RibbonWidget::buildCustomizeMenu()
{
    QMenu *old = ui->toolbarCustomizeButton->menu();
    auto *menu = new QMenu(ui->toolbarCustomizeButton);

    Ui::RibbonCustomizeMenu menuUi;
    menuUi.setupUi(menu);
    for (QMenu *sub : {menuUi.modeMenu, menuUi.tabsMenu, menuUi.groupsMenu}) {
        sub->menuAction()->setIconVisibleInMenu(true);
    }
    const QVector<QPair<ContextualMode, QAction *>> modes = {
        {ContextualMode::None, menuUi.actionModeDefault},
        {ContextualMode::SketchEdit, menuUi.actionModeSketch},
        {ContextualMode::FormEdit, menuUi.actionModeForm},
        {ContextualMode::FlatPatternEdit, menuUi.actionModeFlatPattern},
        {ContextualMode::ComponentEdit, menuUi.actionModeComponent},
        {ContextualMode::DirectEdit, menuUi.actionModeDirect},
        {ContextualMode::FeatureEdit, menuUi.actionModeFeature},
        {ContextualMode::ConfigurationEdit, menuUi.actionModeConfiguration},
        {ContextualMode::MeshEdit, menuUi.actionModeMesh},
        {ContextualMode::ReferenceEdit, menuUi.actionModeReference}
    };
    for (const auto &entry : modes) {
        QAction *a = entry.second;
        a->setChecked(entry.first == m_contextualMode);
        const ContextualMode m = entry.first;
        connect(a, &QAction::triggered, this, [this, m]() {
            setContextualMode(m);
            emit contextualModeChanged(m);
        });
    }

    // §3.1 Show / hide tab
    QMenu *tabsMenu = menuUi.tabsMenu;
    for (const auto &spec : ribbonCatalog()) {
        QAction *a = tabsMenu->addAction(menu_icons::iconFor(menu_icons::keyForLabel(spec.title, QStringLiteral("tabs"))), spec.title);
        a->setIconVisibleInMenu(true);
        a->setCheckable(true);
        a->setChecked(!m_hiddenTabs.contains(spec.tab));
        const RibbonTab tab = spec.tab;
        connect(a, &QAction::toggled, this, [this, tab](bool visible) {
            if (visible) {
                m_hiddenTabs.remove(tab);
            } else {
                m_hiddenTabs.insert(tab);
            }
            if (auto *btn = m_tabButtons.value(tab, nullptr)) {
                btn->setVisible(visible);
            }
        });
    }

    // §3.1 Show / hide group on active tab
    QMenu *groupsMenu = menuUi.groupsMenu;
    const RibbonTabSpec &activeSpec = ribbonSpecFor(m_activeTab);
    for (const auto &grp : activeSpec.groups) {
        QAction *a = groupsMenu->addAction(menu_icons::iconFor(menu_icons::keyForLabel(grp.title, QStringLiteral("groups"))), grp.title);
        a->setIconVisibleInMenu(true);
        a->setCheckable(true);
        a->setChecked(!m_hiddenGroups.contains(grp.id));
        const QString gid = grp.id;
        connect(a, &QAction::toggled, this, [this, gid](bool visible) {
            if (visible) {
                m_hiddenGroups.remove(gid);
            } else {
                m_hiddenGroups.insert(gid);
            }
            rebuildGroups(m_activeTab);
        });
    }

    connect(menuUi.pinAction, &QAction::triggered, this, [this]() {
        emit commandTriggered(QStringLiteral("Pin command"));
    });
    connect(menuUi.reorderAction, &QAction::triggered, this, [this]() {
        emit commandTriggered(QStringLiteral("Reorder commands"));
    });
    connect(menuUi.shortcutsAction, &QAction::triggered, this, [this]() {
        emit commandTriggered(QStringLiteral("Keyboard shortcuts"));
    });
    connect(menuUi.resetAction, &QAction::triggered, this, [this]() {
        m_hiddenTabs.clear();
        m_hiddenGroups.clear();
        applyTabVisibility();
        if (m_workspace == WorkspaceMode::Drawing) {
            const auto &dtabs = drawingCatalog();
            const int idx = qBound(0, m_activeDrawingTab, qMax(0, int(dtabs.size()) - 1));
            rebuildGroupList(dtabs.value(idx).groups);
        } else {
            rebuildGroups(m_activeTab);
        }
        buildCustomizeMenu();
        emit commandTriggered(QStringLiteral("Reset toolbar"));
    });

    ui->toolbarCustomizeButton->setMenu(menu);
    if (old) {
        old->deleteLater();
    }
}

void RibbonWidget::bindTabs()
{
    m_tabButtons = {
        {RibbonTab::Solid, ui->tabSolid},
        {RibbonTab::Sketch, ui->tabSketch},
        {RibbonTab::Surface, ui->tabSurface},
        {RibbonTab::Mesh, ui->tabMesh},
        {RibbonTab::Form, ui->tabForm},
        {RibbonTab::SheetMetal, ui->tabSheetMetal},
        {RibbonTab::Plastic, ui->tabPlastic},
        {RibbonTab::Assembly, ui->tabAssembly},
        {RibbonTab::Manage, ui->tabManage},
        {RibbonTab::Utilities, ui->tabUtilities},
        {RibbonTab::Automation, ui->tabAutomation},
        {RibbonTab::Spectrum, ui->tabSpectrum}
    };

    for (auto it = m_tabButtons.cbegin(); it != m_tabButtons.cend(); ++it) {
        const RibbonTab tab = it.key();
        QPushButton *btn = it.value();
        btn->setChecked(tab == m_activeTab);
        connect(btn, &QPushButton::clicked, this, [this, tab]() {
            if (m_activeTab != tab) {
                m_activeTab = tab;
                rebuildGroups(tab);
                buildCustomizeMenu();
                emit tabChanged(tab);
            }
        });
    }

    // Create Drawing workspace tabs inside tabsContainer (hidden unless WorkspaceMode::Drawing).
    const int stretchIdx = ui->tabsLayout->indexOf(ui->tabsStretch);
    const auto &dtabs = drawingCatalog();
    for (int i = 0; i < dtabs.size(); ++i) {
        auto *btn = new QPushButton(dtabs[i].title, ui->tabsContainer);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setCheckable(true);
        btn->setAutoExclusive(true);
        btn->setChecked(i == m_activeDrawingTab);
        btn->setVisible(false);
        ui->tabsLayout->insertWidget(stretchIdx >= 0 ? stretchIdx + i : -1, btn);
        connect(btn, &QPushButton::clicked, this, [this, i]() {
            if (m_activeDrawingTab != i) {
                m_activeDrawingTab = i;
                rebuildGroupList(drawingCatalog()[i].groups);
            }
        });
        m_drawingTabButtons.append(btn);
    }
}

void RibbonWidget::rebuildGroups(RibbonTab tab)
{
    if (m_workspace == WorkspaceMode::Drawing) {
        const auto &dtabs = drawingCatalog();
        const int idx = qBound(0, m_activeDrawingTab, qMax(0, int(dtabs.size()) - 1));
        rebuildGroupList(dtabs.value(idx).groups);
        return;
    }
    rebuildGroupList(ribbonSpecFor(tab).groups);
}

void RibbonWidget::rebuildGroupList(const QVector<RibbonGroupSpec> &groups)
{
    m_toolButtons.clear();
    while (QLayoutItem *item = ui->groupsLayout->takeAt(0)) {
        if (QWidget *w = item->widget()) {
            w->hide();
            w->setParent(nullptr);
            w->deleteLater();
        }
        delete item;
    }

    int visibleCount = 0;
    for (const RibbonGroupSpec &group : groups) {
        if (m_hiddenGroups.contains(group.id)) {
            continue;
        }
        if (visibleCount > 0) {
            auto *sep = new QFrame(ui->groupsContainer);
            Ui::RibbonSeparator sepUi;
            sepUi.setupUi(sep);
            ui->groupsLayout->addWidget(sep);
        }
        ++visibleCount;

        auto *groupWidget = new QWidget(ui->groupsContainer);
        Ui::RibbonGroupWidget groupUi;
        groupUi.setupUi(groupWidget);

        for (const RibbonToolSpec &tool : group.tools) {
            auto *btn = new QToolButton(groupWidget);
            Ui::RibbonToolButton btnUi;
            btnUi.setupUi(btn);
            btn->setProperty("highlighted", tool.highlight);
            btn->style()->unpolish(btn);
            btn->style()->polish(btn);
            btn->setIcon(ribbon_icons::iconFor(tool.iconKey));
            btn->setToolTip(tool.tooltip);
            btn->setChecked(tool.id == m_activeToolId);

            const QString id = tool.id;
            const QString label = tool.label;
            connect(btn, &QToolButton::clicked, this, [this, id, label]() {
                emit toolTriggered(id, label);
            });

            m_toolButtons.insert(id, btn);
            groupUi.iconsRow->addWidget(btn);
        }

        groupUi.labelBtn->setText(group.title);
        auto *menu = new QMenu(groupUi.labelBtn);
        populateSubmenu(menu, group.menuTree, [this](const RibbonMenuItemSpec &item) {
            emit toolTriggered(item.id, item.label);
        });
        groupUi.labelBtn->setMenu(menu);

        ui->groupsLayout->addWidget(groupWidget);
    }

    ui->groupsLayout->addStretch(1);
}

} // namespace ncad
