#pragma once

#include "ui/contextmenu/ContextMenuCatalog.h"

#include <QString>
#include <functional>

class QWidget;

namespace ncad {

// Builds and displays Fusion-styled dark context menus for any ContextTarget
// defined in ContextMenuCatalog. Pure frontend presenter—invokes callback with
// the selected command ID and label so controllers or backend services handle it.
class ContextMenuFactory final {
public:
    using ActionCallback = std::function<void(const QString &commandId,
                                              const QString &label,
                                              const ContextMenuRequest &request)>;

    static void show(const ContextMenuRequest &request,
                     const QString &lastCommandLabel,
                     QWidget *parent,
                     const ActionCallback &onAction);
};

} // namespace ncad
