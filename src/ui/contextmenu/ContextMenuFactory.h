#pragma once

#include "ui/contextmenu/ContextMenuCatalog.h"

#include <QString>
#include <functional>

class QWidget;

namespace ncad {

struct ContextMenuState {
    QString lastCommandLabel;
    DesignType designType = DesignType::Part;
    bool canUndo = false;
    bool canRedo = false;
    bool hasSelection = false;
    bool hasFaceSelection = false;
    bool canAccept = false;
    bool canCancel = false;
    bool sketchActive = false;
};

// Builds NCAD dark context menus for any ContextTarget
// defined in ContextMenuCatalog. Pure frontend presenter—invokes callback with
// the selected command ID and label so controllers or backend services handle it.
class ContextMenuFactory final {
public:
    using ActionCallback = std::function<void(const QString &commandId,
                                              const QString &label,
                                              const ContextMenuRequest &request)>;

    static void show(const ContextMenuRequest &request,
                     const ContextMenuState &state,
                     QWidget *parent,
                     const ActionCallback &onAction);
};

} // namespace ncad
