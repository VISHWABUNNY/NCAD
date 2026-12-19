#pragma once

#include "core/Types.h"

#include <QObject>

namespace ncad {

class ICommandService;
class RibbonWidget;

class RibbonController final : public QObject {
    Q_OBJECT
public:
    RibbonController(RibbonWidget *ribbon, ICommandService *commands, QObject *parent = nullptr);

private:
    void notifyContextChanged();

    RibbonWidget *m_ribbon = nullptr;
    ICommandService *m_commands = nullptr;
    WorkspaceMode m_workspace = WorkspaceMode::Design;
    RibbonTab m_tab = RibbonTab::Solid;
};

} // namespace ncad
