#include "ui/ribbon/RibbonWidget.h"
#include "ui_RibbonGroupWidget.h"
#include "ui_RibbonSeparator.h"
#include "ui_RibbonToolButton.h"
#include "ui_RibbonWidget.h"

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

        if (!item.children.isEmpty()) {
            QMenu *sub = menu->addMenu(displayText);
            // Also provide a direct command action at top of submenu so the
            // parent command itself is executable as well as its variants.
            QAction *openMain = sub->addAction(QStringLiteral("%1…").arg(item.label));
            openMain->setToolTip(item.optionalCapability
                ? QStringLiteral("Optional capability — requires kernel or translator validation")
                : QStringLiteral("Open %1 command dialog").arg(item.label));
            QObject::connect(openMain, &QAction::triggered, menu, [item, onTrigger]() {
                onTrigger(item);
            });
            sub->addSeparator();
            populateSubmenu(sub, item.children, onTrigger);
        } else {
            QAction *action = menu->addAction(displayText);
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
        rebuildGroups(tab);
        buildCustomizeMenu();
    }
}

void RibbonWidget::setActiveWorkspace(WorkspaceMode mode)
{
    ui->workspaceButton->setText(workspaceLabel(mode));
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
    if (mode == ContextualMode::SketchEdit) {
        setActiveTab(RibbonTab::Sketch);
    } else if (mode == ContextualMode::FormEdit) {
        setActiveTab(RibbonTab::Form);
    } else if (mode == ContextualMode::FlatPatternEdit) {
        setActiveTab(RibbonTab::SheetMetal);
    } else if (mode == ContextualMode::MeshEdit) {
        setActiveTab(RibbonTab::Mesh);
    } else if (mode == ContextualMode::ConfigurationEdit) {
        setActiveTab(RibbonTab::Manage);
    } else if (mode == ContextualMode::None && (m_activeTab == RibbonTab::Sketch || m_activeTab == RibbonTab::Form)) {
        setActiveTab(RibbonTab::Solid);
    }
    buildCustomizeMenu();
}

void RibbonWidget::buildWorkspaceMenu()
{
    auto *menu = new QMenu(ui->workspaceButton);
    const QVector<QPair<WorkspaceMode, QString>> items = {
        {WorkspaceMode::Design, QStringLiteral("Design")},
        {WorkspaceMode::Drawing, QStringLiteral("Drawing")},
        {WorkspaceMode::Render, QStringLiteral("Render")},
        {WorkspaceMode::Animation, QStringLiteral("Animation")},
        {WorkspaceMode::Simulation, QStringLiteral("Simulation (External)")},
        {WorkspaceMode::Manufacture, QStringLiteral("Manufacture (External)")}
    };

    for (const auto &entry : items) {
        const WorkspaceMode mode = entry.first;
        QAction *action = menu->addAction(entry.second);
        connect(action, &QAction::triggered, this, [this, mode]() {
            setActiveWorkspace(mode);
            emit workspaceChanged(mode);
        });
    }
    ui->workspaceButton->setMenu(menu);
}

void RibbonWidget::buildCustomizeMenu()
{
    QMenu *old = ui->toolbarCustomizeButton->menu();
    auto *menu = new QMenu(ui->toolbarCustomizeButton);

    // §3.1 / §3.15 Contextual Modes
    QMenu *modeMenu = menu->addMenu(QStringLiteral("Contextual Mode"));
    const QVector<QPair<ContextualMode, QString>> modes = {
        {ContextualMode::None, QStringLiteral("Default (Design)")},
        {ContextualMode::SketchEdit, QStringLiteral("Sketch editing")},
        {ContextualMode::FormEdit, QStringLiteral("Form editing")},
        {ContextualMode::FlatPatternEdit, QStringLiteral("Flat Pattern editing")},
        {ContextualMode::ComponentEdit, QStringLiteral("Component editing")},
        {ContextualMode::DirectEdit, QStringLiteral("Direct editing")},
        {ContextualMode::FeatureEdit, QStringLiteral("Feature editing")},
        {ContextualMode::ConfigurationEdit, QStringLiteral("Configuration editing")},
        {ContextualMode::MeshEdit, QStringLiteral("Mesh editing")},
        {ContextualMode::ReferenceEdit, QStringLiteral("Reference editing")}
    };
    for (const auto &entry : modes) {
        QAction *a = modeMenu->addAction(entry.second);
        a->setCheckable(true);
        a->setChecked(entry.first == m_contextualMode);
        const ContextualMode m = entry.first;
        connect(a, &QAction::triggered, this, [this, m]() {
            setContextualMode(m);
            emit contextualModeChanged(m);
        });
    }

    menu->addSeparator();

    // §3.1 Show / hide tab
    QMenu *tabsMenu = menu->addMenu(QStringLiteral("Show / Hide Tabs"));
    for (const auto &spec : ribbonCatalog()) {
        QAction *a = tabsMenu->addAction(spec.title);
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
    QMenu *groupsMenu = menu->addMenu(QStringLiteral("Show / Hide Groups"));
    const RibbonTabSpec &activeSpec = ribbonSpecFor(m_activeTab);
    for (const auto &grp : activeSpec.groups) {
        QAction *a = groupsMenu->addAction(grp.title);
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

    menu->addSeparator();
    connect(menu->addAction(QStringLiteral("Pin / Unpin Command…")), &QAction::triggered, this, [this]() {
        emit commandTriggered(QStringLiteral("Pin command"));
    });
    connect(menu->addAction(QStringLiteral("Reorder Commands…")), &QAction::triggered, this, [this]() {
        emit commandTriggered(QStringLiteral("Reorder commands"));
    });
    connect(menu->addAction(QStringLiteral("Keyboard Shortcuts…")), &QAction::triggered, this, [this]() {
        emit commandTriggered(QStringLiteral("Keyboard shortcuts"));
    });
    menu->addSeparator();
    connect(menu->addAction(QStringLiteral("Reset Toolbar")), &QAction::triggered, this, [this]() {
        m_hiddenTabs.clear();
        m_hiddenGroups.clear();
        for (auto it = m_tabButtons.cbegin(); it != m_tabButtons.cend(); ++it) {
            it.value()->setVisible(true);
        }
        rebuildGroups(m_activeTab);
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
}

void RibbonWidget::rebuildGroups(RibbonTab tab)
{
    m_toolButtons.clear();
    while (QLayoutItem *item = ui->groupsLayout->takeAt(0)) {
        if (QWidget *w = item->widget()) {
            w->deleteLater();
        }
        delete item;
    }

    const RibbonTabSpec &tabSpec = ribbonSpecFor(tab);
    int visibleCount = 0;
    for (const RibbonGroupSpec &group : tabSpec.groups) {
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
