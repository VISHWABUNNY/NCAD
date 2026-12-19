#include "controllers/RibbonController.h"

#include "interfaces/IBackendServices.h"
#include "ui/ribbon/RibbonWidget.h"

namespace ncad {

RibbonController::RibbonController(RibbonWidget *ribbon, ICommandService *commands, QObject *parent)
    : QObject(parent)
    , m_ribbon(ribbon)
    , m_commands(commands)
{
    m_ribbon->setActiveWorkspace(m_workspace);
    m_ribbon->setActiveTab(m_tab);
    m_ribbon->setActiveToolId(m_commands->activeToolId());

    connect(m_ribbon, &RibbonWidget::workspaceChanged, this, [this](WorkspaceMode mode) {
        m_workspace = mode;
        notifyContextChanged();
    });

    connect(m_ribbon, &RibbonWidget::tabChanged, this, [this](RibbonTab tab) {
        m_tab = tab;
        notifyContextChanged();
    });

    connect(m_ribbon, &RibbonWidget::toolTriggered, this, [this](const QString &toolId, const QString &label) {
        const QString low = label.toLower();
        if (low == QStringLiteral("create sketch") || low == QStringLiteral("edit sketch")) {
            m_ribbon->setContextualMode(ContextualMode::SketchEdit);
        } else if (low == QStringLiteral("finish sketch") || low == QStringLiteral("cancel sketch") ||
                   low == QStringLiteral("finish form") || low == QStringLiteral("cancel form")) {
            m_ribbon->setContextualMode(ContextualMode::None);
        }
        m_commands->setActiveTool(toolId);
        m_commands->executeCommand(label);
    });

    connect(m_ribbon, &RibbonWidget::contextualModeChanged, this, [this](ContextualMode /*mode*/) {
        notifyContextChanged();
    });

    connect(m_ribbon, &RibbonWidget::commandTriggered, this, [this](const QString &commandLabel) {
        m_commands->executeCommand(commandLabel);
    });

    connect(m_commands, &ICommandService::activeToolChanged, m_ribbon, &RibbonWidget::setActiveToolId);
}

void RibbonController::notifyContextChanged()
{
    m_commands->setWorkspaceContext(m_workspace, m_tab);
}

} // namespace ncad
