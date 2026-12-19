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

    const QSize iconSz(15, 15);
    ui->orbitButton->setIcon(bottom_icons::orbit());
    ui->orbitButton->setIconSize(iconSz);
    ui->lookAtButton->setIcon(bottom_icons::lookAt());
    ui->lookAtButton->setIconSize(iconSz);
    ui->panButton->setIcon(bottom_icons::pan());
    ui->panButton->setIconSize(iconSz);
    ui->zoomButton->setIcon(bottom_icons::zoom());
    ui->zoomButton->setIconSize(iconSz);
    ui->fitButton->setIcon(bottom_icons::zoomWindow());
    ui->fitButton->setIconSize(iconSz);
    ui->displayButton->setIcon(bottom_icons::displaySettings());
    ui->displayButton->setIconSize(iconSz);
    ui->gridButton->setIcon(bottom_icons::gridSnaps());
    ui->gridButton->setIconSize(iconSz);
    ui->viewportsButton->setIcon(bottom_icons::viewports());
    ui->viewportsButton->setIconSize(iconSz);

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

    attachMenu(ui->orbitButton, {
        QStringLiteral("Orbit"),
        QStringLiteral("Free Orbit"),
        QStringLiteral("Constrained Orbit"),
        QStringLiteral("Home View"),
        QStringLiteral("Front"),
        QStringLiteral("Rear"),
        QStringLiteral("Left"),
        QStringLiteral("Right"),
        QStringLiteral("Top"),
        QStringLiteral("Bottom"),
        QStringLiteral("Isometric")
    });
    attachMenu(ui->zoomButton, {
        QStringLiteral("Zoom"),
        QStringLiteral("Zoom Window"),
        QStringLiteral("Fit Selected"),
        QStringLiteral("Fit"),
        QStringLiteral("Orthographic"),
        QStringLiteral("Perspective")
    });
    attachMenu(ui->fitButton, {
        QStringLiteral("Fit"),
        QStringLiteral("Fit Selected"),
        QStringLiteral("Zoom Window")
    });
    attachMenu(ui->displayButton, {
        QStringLiteral("Shaded with Visible Edges"),
        QStringLiteral("Shaded"),
        QStringLiteral("Wireframe"),
        QStringLiteral("Hidden Line"),
        QStringLiteral("Transparent"),
        QStringLiteral("Section Clipping"),
        QStringLiteral("Screenshot")
    });
    attachMenu(ui->gridButton, {
        QStringLiteral("Layout Grid"),
        QStringLiteral("Grid Spacing"),
        QStringLiteral("Snap to Grid"),
        QStringLiteral("Snap Settings"),
        QStringLiteral("Incremental Move"),
        QStringLiteral("Show All"),
        QStringLiteral("Hide Selected"),
        QStringLiteral("Isolate / Unisolate"),
        QStringLiteral("Ghost Other Components")
    });
    attachMenu(ui->viewportsButton, {
        QStringLiteral("Single View"),
        QStringLiteral("Multiple Views"),
        QStringLiteral("Synchronize Viewports"),
        QStringLiteral("Named Views")
    });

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

void ViewportNavBar::attachMenu(QToolButton *button, const QStringList &items)
{
    auto *menu = new QMenu(button);
    for (const QString &item : items) {
        QAction *action = menu->addAction(item);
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
