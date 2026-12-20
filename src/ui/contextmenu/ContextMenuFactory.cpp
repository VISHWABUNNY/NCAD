#include "ui/contextmenu/ContextMenuFactory.h"
#include "ui/icons/MenuIcons.h"

#include <QAction>
#include <QMenu>

namespace ncad {

void ContextMenuFactory::show(const ContextMenuRequest &request,
                              const QString &lastCommandLabel,
                              QWidget *parent,
                              const ActionCallback &onAction)
{
    QMenu menu(parent);

    if (request.target != ContextTarget::EmptyViewport) {
        const QString title = request.entityName.isEmpty()
            ? contextTargetDisplayName(request.target).toUpper()
            : QStringLiteral("%1  ·  %2").arg(contextTargetDisplayName(request.target).toUpper(), request.entityName);
        QAction *header = menu.addAction(title);
        header->setEnabled(false);
        menu.addSeparator();
    }

    const auto &items = contextMenuItemsFor(request.target);
    for (const auto &spec : items) {
        if (spec.separatorBefore) {
            menu.addSeparator();
        }

        QString text = spec.label;
        bool enabled = true;
        if (spec.isRepeatLast) {
            if (lastCommandLabel.isEmpty()) {
                enabled = false;
            } else {
                text = QStringLiteral("Repeat %1").arg(lastCommandLabel);
            }
        }

        QAction *action = menu.addAction(menu_icons::iconFor(menu_icons::keyForLabel(spec.label)), text);
        action->setIconVisibleInMenu(true);
        action->setEnabled(enabled);
        action->setData(spec.id);
    }

    QAction *chosen = menu.exec(request.globalPos);
    if (!chosen || !chosen->isEnabled() || !onAction) {
        return;
    }

    const QString cmdId = chosen->data().toString();
    onAction(cmdId, chosen->text(), request);
}

} // namespace ncad
