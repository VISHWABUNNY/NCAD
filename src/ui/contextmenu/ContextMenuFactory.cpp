#include "ui/contextmenu/ContextMenuFactory.h"
#include "ui/icons/MenuIcons.h"
#include "ui_ViewportContextMenu.h"
#include "ui_ViewportQuickActions.h"

#include <QAction>
#include <QMenu>
#include <QToolButton>
#include <QVariant>
#include <QWidgetAction>

namespace ncad {
namespace {

void showViewportMenu(const ContextMenuRequest &request,
                      const ContextMenuState &state,
                      QWidget *parent,
                      const ContextMenuFactory::ActionCallback &onAction)
{
    QString quickCommand;
    QString quickLabel;
    QMenu menu(parent);
    Ui::ViewportContextMenu menuUi;
    menuUi.setupUi(&menu);
    menu.setToolTipsVisible(true);

    auto *quickAction = new QWidgetAction(&menu);
    auto *panel = new QWidget(&menu);
    Ui::ViewportQuickActions panelUi;
    panelUi.setupUi(panel);
    quickAction->setDefaultWidget(panel);
    menu.insertAction(menu.actions().value(0), quickAction);

    panelUi.repeatButton->setEnabled(!state.lastCommandLabel.isEmpty());
    panelUi.repeatButton->setToolTip(state.lastCommandLabel.isEmpty()
        ? QStringLiteral("No previous command")
        : QStringLiteral("Repeat %1").arg(state.lastCommandLabel));
    panelUi.undoButton->setEnabled(state.canUndo);
    panelUi.redoButton->setEnabled(state.canRedo);
    panelUi.deleteButton->setEnabled(state.hasSelection);
    panelUi.moveButton->setEnabled(state.hasSelection);

    // A body selection is not a picked face. Future geometry hit-testing can
    // supply ContextTarget::Face on a viewport request.
    panelUi.pressPullButton->setEnabled(state.hasFaceSelection);
    panelUi.holeButton->setEnabled(state.hasFaceSelection);
    if (!state.hasFaceSelection) {
        panelUi.pressPullButton->setToolTip(QStringLiteral("Select a face to use Press Pull"));
        panelUi.holeButton->setToolTip(QStringLiteral("Select a face to create a hole"));
    }

    menuUi.actionAccept->setEnabled(state.canAccept);
    menuUi.actionCancel->setEnabled(state.canCancel);
    menuUi.actionRemove->setEnabled(state.hasSelection);
    menuUi.actionLine->setEnabled(state.sketchActive);
    menuUi.actionRectangle->setEnabled(state.sketchActive);
    menuUi.actionCircle->setEnabled(state.sketchActive);
    menuUi.actionArc->setEnabled(state.sketchActive);
    menuUi.actionFinishSketch->setEnabled(state.sketchActive && state.canAccept);

    for (QToolButton *button : panel->findChildren<QToolButton *>()) {
        QObject::connect(button, &QToolButton::clicked, &menu, [&menu, &quickCommand, &quickLabel, button]() {
            quickCommand = button->property("commandId").toString();
            quickLabel = button->text();
            menu.close();
        });
    }

    // Both the native list/submenus and the quick-action panel share one
    // dispatch point. QMenu handles monitor-edge placement and dismissal.
    QAction *chosen = menu.exec(request.globalPos);
    if (!onAction) return;
    if (!quickCommand.isEmpty()) {
        onAction(quickCommand, quickLabel, request);
    } else if (chosen && chosen->isEnabled()) {
        const QString command = chosen->property("commandId").toString();
        if (!command.isEmpty()) onAction(command, chosen->text(), request);
    }
}

} // namespace

void ContextMenuFactory::show(const ContextMenuRequest &request,
                              const ContextMenuState &state,
                              QWidget *parent,
                              const ActionCallback &onAction)
{
    if (request.fromViewport || request.target == ContextTarget::EmptyViewport) {
        showViewportMenu(request, state, parent, onAction);
        return;
    }

    QMenu menu(parent);
    const QString &lastCommandLabel = state.lastCommandLabel;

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
