#include "ui/bottombar/ViewportNavBar.h"
#include "ui_ViewportNavBar.h"

#include "ui/icons/BottomBarIcons.h"

#include <QAction>
#include <QMenu>
#include <QSignalBlocker>

namespace ncad {

ViewportNavBar::ViewportNavBar(QWidget *parent)
    : QFrame(parent)
    , ui(std::make_unique<Ui::ViewportNavBar>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    ui->orbitButton->setIcon(bottom_icons::orbit());
    ui->lookAtButton->setIcon(bottom_icons::lookAt());
    ui->panButton->setIcon(bottom_icons::pan());
    ui->zoomButton->setIcon(bottom_icons::zoom());
    ui->fitButton->setIcon(bottom_icons::zoomWindow());
    ui->displayButton->setIcon(bottom_icons::displaySettings());
    ui->gridButton->setIcon(bottom_icons::gridSnaps());
    ui->viewportsButton->setIcon(bottom_icons::viewports());

    m_toolButtons = {
        {QStringLiteral("orbit"), ui->orbitButton},
        {QStringLiteral("pan"), ui->panButton},
        {QStringLiteral("zoom"), ui->zoomButton}
    };

    for (auto it = m_toolButtons.cbegin(); it != m_toolButtons.cend(); ++it) {
        const QString toolId = it.key();
        connect(it.value(), &QToolButton::clicked, this, [this, toolId]() {
            emit toolSelected(toolId);
        });
    }

    connect(ui->lookAtButton, &QToolButton::clicked, this, &ViewportNavBar::lookAtRequested);
    connect(ui->fitButton, &QToolButton::clicked, this, &ViewportNavBar::fitRequested);

    attachMenu(ui->orbitButton, ui->orbitMenu);
    attachMenu(ui->zoomButton, ui->zoomMenu);
    attachMenu(ui->fitButton, ui->fitMenu);
    attachMenu(ui->displayButton, ui->displayMenu);
    attachMenu(ui->gridButton, ui->gridMenu);
    attachMenu(ui->viewportsButton, ui->viewportsMenu);

    adjustSize();
}

ViewportNavBar::~ViewportNavBar() = default;

void ViewportNavBar::setActiveToolId(const QString &toolId)
{
    for (auto it = m_toolButtons.cbegin(); it != m_toolButtons.cend(); ++it) {
        const QSignalBlocker blocker(it.value());
        it.value()->setChecked(it.key() == toolId);
    }
}

void ViewportNavBar::attachMenu(QToolButton *button, QMenu *menu)
{
    for (QAction *action : menu->actions()) {
        if (action->isSeparator()) continue;
        const QString item = action->text();
        connect(action, &QAction::triggered, this, [this, item]() {
            if (item == QStringLiteral("Fit")) {
                emit fitRequested();
            } else {
                emit commandTriggered(item);
            }
        });
    }
    button->setMenu(menu);
}

} // namespace ncad
