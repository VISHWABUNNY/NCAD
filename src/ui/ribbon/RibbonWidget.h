#pragma once

#include "core/Types.h"
#include "ui/ribbon/RibbonCatalog.h"

#include <QHash>
#include <QSet>
#include <QWidget>
#include <memory>

class QPushButton;
class QToolButton;

QT_BEGIN_NAMESPACE
namespace Ui {
class RibbonWidget;
}
QT_END_NAMESPACE

namespace ncad {

// Standalone Fusion-style command ribbon backed by RibbonWidget.ui,
// RibbonGroupWidget.ui, RibbonToolButton.ui, and RibbonSeparator.ui.
// Driven by the complete Section 3 command catalog with nested submenus,
// contextual modes (§3.1 / §3.15), and toolbar customization.
class RibbonWidget final : public QWidget {
    Q_OBJECT
public:
    explicit RibbonWidget(QWidget *parent = nullptr);
    ~RibbonWidget() override;

    void setActiveTab(RibbonTab tab);
    void setActiveWorkspace(WorkspaceMode mode);
    void selectWorkspace(WorkspaceMode mode);
    void setDesignType(DesignType type);
    void setActiveToolId(const QString &toolId);
    void setContextualMode(ContextualMode mode);

signals:
    void workspaceChanged(ncad::WorkspaceMode mode);
    void tabChanged(ncad::RibbonTab tab);
    void contextualModeChanged(ncad::ContextualMode mode);
    void toolTriggered(const QString &toolId, const QString &label);
    void commandTriggered(const QString &commandLabel);

private:
    void buildWorkspaceMenu();
    void buildCustomizeMenu();
    void bindTabs();
    void applyTabVisibility();
    void rebuildGroups(RibbonTab tab);
    void rebuildGroupList(const QVector<RibbonGroupSpec> &groups);

    std::unique_ptr<Ui::RibbonWidget> ui;
    QHash<RibbonTab, QPushButton *> m_tabButtons;
    QVector<QPushButton *> m_drawingTabButtons;
    QHash<QString, QToolButton *> m_toolButtons;
    QSet<RibbonTab> m_hiddenTabs;
    QSet<QString> m_hiddenGroups;
    QString m_activeToolId = QStringLiteral("select");
    RibbonTab m_activeTab = RibbonTab::Solid;
    int m_activeDrawingTab = 0;
    WorkspaceMode m_workspace = WorkspaceMode::Design;
    DesignType m_designType = DesignType::Part;
    ContextualMode m_contextualMode = ContextualMode::None;
};

} // namespace ncad
