#pragma once

#include "core/Types.h"

#include <QObject>

namespace ncad {

class ICommandService;
class IDocumentService;
class RibbonWidget;

class RibbonController final : public QObject {
    Q_OBJECT
public:
    RibbonController(RibbonWidget *ribbon,
                     IDocumentService *documents,
                     ICommandService *commands,
                     QObject *parent = nullptr);

private:
    void syncDocumentContext(const DocumentInfo &doc);
    void notifyContextChanged();

    RibbonWidget *m_ribbon = nullptr;
    IDocumentService *m_documents = nullptr;
    ICommandService *m_commands = nullptr;
    WorkspaceMode m_workspace = WorkspaceMode::Design;
    RibbonTab m_tab = RibbonTab::Solid;
};

} // namespace ncad
