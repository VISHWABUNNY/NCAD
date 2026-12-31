#include "ui/bottombar/ViewportNavBar.h"
#include "ui_ViewportNavBar.h"

#include <QAction>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QRegion>
#include <QSignalBlocker>
#include <QtMath>

namespace ncad {

namespace {

constexpr int kDialSize = 200;
constexpr int kOuterRadius = 96;
constexpr int kInnerRadius = 62;
constexpr double kButtonOrbitRadius = 79.0;

QPoint pointOnCircle(const QPoint &center, double radius, double deg)
{
    const double rad = qDegreesToRadians(deg);
    return QPoint(center.x() + qRound(radius * std::cos(rad)),
                  center.y() - qRound(radius * std::sin(rad)));
}

} // namespace

ViewportNavBar::ViewportNavBar(QWidget *parent)
    : QFrame(parent)
    , ui(std::make_unique<Ui::ViewportNavBar>())
{
    ui->setupUi(this);
    setFixedSize(kDialSize, kDialSize);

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

    attachMenu(ui->orbitButton, ui->orbitMenu, true);
    attachMenu(ui->zoomButton, ui->zoomMenu, true);
    attachMenu(ui->fitButton, ui->fitMenu);
    attachMenu(ui->displayButton, ui->displayMenu);
    attachMenu(ui->gridButton, ui->gridMenu);
    attachMenu(ui->viewportsButton, ui->viewportsMenu);

    layoutRadialButtons();
    updateRingMask();
}

ViewportNavBar::~ViewportNavBar() = default;

QPoint ViewportNavBar::ringCenter() const
{
    return QPoint(width() / 2, height() / 2);
}

QPoint ViewportNavBar::homeSlotCenter() const
{
    return pointOnCircle(ringCenter(), kButtonOrbitRadius, m_drawingMode ? 52.0 : 48.0);
}

void ViewportNavBar::setActiveToolId(const QString &toolId)
{
    for (auto it = m_toolButtons.cbegin(); it != m_toolButtons.cend(); ++it) {
        const QSignalBlocker blocker(it.value());
        it.value()->setChecked(it.key() == toolId);
    }
}

void ViewportNavBar::setDrawingMode(bool drawingMode)
{
    m_drawingMode = drawingMode;
    ui->orbitButton->setVisible(!drawingMode);
    ui->lookAtButton->setVisible(!drawingMode);
    ui->viewportsButton->setVisible(!drawingMode);
    layoutRadialButtons();
    update();
}

void ViewportNavBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QPointF c(ringCenter());
    QPainterPath ring;
    ring.addEllipse(c, kOuterRadius - 1.5, kOuterRadius - 1.5);
    ring.addEllipse(c, kInnerRadius + 1.5, kInnerRadius + 1.5);

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(2, 3, 0, 228));
    p.drawPath(ring);
    p.setBrush(QColor(210, 208, 209, 26));
    p.drawPath(ring);

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(210, 208, 209, 85), 1.0));
    p.drawEllipse(c, kOuterRadius - 1.5, kOuterRadius - 1.5);

    p.setPen(QPen(QColor(210, 208, 209, 100), 1.0));
    p.drawEllipse(c, kInnerRadius + 1.5, kInnerRadius + 1.5);
}

void ViewportNavBar::resizeEvent(QResizeEvent *event)
{
    QFrame::resizeEvent(event);
    layoutRadialButtons();
    updateRingMask();
}

void ViewportNavBar::layoutRadialButtons()
{
    const QList<QToolButton *> buttons = m_drawingMode
        ? QList<QToolButton *>{ui->panButton, ui->zoomButton, ui->fitButton, ui->displayButton, ui->gridButton}
        : QList<QToolButton *>{ui->orbitButton, ui->lookAtButton, ui->panButton, ui->zoomButton,
                               ui->fitButton, ui->displayButton, ui->gridButton, ui->viewportsButton};

    const QPoint c = ringCenter();
    const double startDeg = m_drawingMode ? 82.0 : 74.0;
    const double endDeg = m_drawingMode ? 210.0 : 250.0;
    const int steps = qMax(1, buttons.size() - 1);
    const double stepDeg = (endDeg - startDeg) / steps;

    for (int i = 0; i < buttons.size(); ++i) {
        QToolButton *btn = buttons.at(i);
        const QPoint slot = pointOnCircle(c, kButtonOrbitRadius, startDeg + i * stepDeg);
        btn->setFixedSize(24, 24);
        btn->move(slot.x() - btn->width() / 2, slot.y() - btn->height() / 2);
    }
}

void ViewportNavBar::updateRingMask()
{
    const QPoint c = ringCenter();
    const QRegion outer(c.x() - kOuterRadius, c.y() - kOuterRadius, kOuterRadius * 2, kOuterRadius * 2, QRegion::Ellipse);
    const QRegion inner(c.x() - kInnerRadius, c.y() - kInnerRadius, kInnerRadius * 2, kInnerRadius * 2, QRegion::Ellipse);
    setMask(outer.subtracted(inner));
}

void ViewportNavBar::attachMenu(QToolButton *button, QMenu *menu, bool contextMenuOnly)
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
    if (contextMenuOnly) {
        button->setPopupMode(QToolButton::DelayedPopup);
        button->setMenu(menu);
        button->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(button, &QToolButton::customContextMenuRequested, this, [button, menu](const QPoint &pos) {
            menu->popup(button->mapToGlobal(pos));
        });
    } else {
        button->setPopupMode(QToolButton::InstantPopup);
        button->setMenu(menu);
    }
}

} // namespace ncad
