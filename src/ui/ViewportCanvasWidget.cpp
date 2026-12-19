#include "ui/ViewportCanvasWidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPolygonF>
#include <QRadialGradient>
#include <QtMath>

namespace ncad {

namespace {

QString presetDisplayName(ViewPreset preset)
{
    switch (preset) {
    case ViewPreset::Front:
        return QStringLiteral("Front");
    case ViewPreset::Rear:
        return QStringLiteral("Rear");
    case ViewPreset::Left:
        return QStringLiteral("Left");
    case ViewPreset::Top:
        return QStringLiteral("Top");
    case ViewPreset::Bottom:
        return QStringLiteral("Bottom");
    case ViewPreset::Right:
        return QStringLiteral("Right");
    case ViewPreset::Iso:
        return QStringLiteral("Iso");
    }
    return QStringLiteral("Iso");
}

} // namespace

ViewportCanvasWidget::ViewportCanvasWidget(QWidget *parent)
    : QWidget(parent)
    , m_logoWatermark(QStringLiteral(":/brand/ncad_logo.png"))
{
    setMouseTracking(true);
    setAttribute(Qt::WA_StyledBackground, false);
}

void ViewportCanvasWidget::setViewPreset(ViewPreset preset)
{
    if (m_preset == preset) {
        return;
    }
    m_preset = preset;
    update();
}

void ViewportCanvasWidget::setPlaneVisibility(const PlaneVisibility &planes)
{
    if (m_planes == planes) {
        return;
    }
    m_planes = planes;
    update();
}

void ViewportCanvasWidget::setActiveToolLabel(const QString &label)
{
    if (m_activeToolLabel == label) {
        return;
    }
    m_activeToolLabel = label;
    update();
}

void ViewportCanvasWidget::paintEvent(QPaintEvent * /*event*/)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    drawBackground(painter);
    drawGrid(painter);
    drawConstructionPlanes(painter);
    drawPlaceholderBadge(painter);
}

void ViewportCanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    const QPointF center = rect().center();
    const double scale = 0.25; // mm per pixel (placeholder frontend readout)
    const double dx = (event->position().x() - center.x()) * scale;
    const double dy = (center.y() - event->position().y()) * scale;

    Vec3 coords;
    switch (m_preset) {
    case ViewPreset::Front:
    case ViewPreset::Rear:
        coords = {dx, 0.0, dy};
        break;
    case ViewPreset::Top:
    case ViewPreset::Bottom:
        coords = {dx, dy, 0.0};
        break;
    case ViewPreset::Right:
    case ViewPreset::Left:
        coords = {0.0, dx, dy};
        break;
    case ViewPreset::Iso:
        coords = {dx, dy * 0.866, 0.0};
        break;
    }

    emit cursorPositionChanged(coords);
    QWidget::mouseMoveEvent(event);
}

void ViewportCanvasWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::RightButton) {
        emit contextMenuRequested(event->globalPosition().toPoint());
        return;
    }
    QWidget::mousePressEvent(event);
}

void ViewportCanvasWidget::leaveEvent(QEvent *event)
{
    emit cursorPositionChanged({});
    QWidget::leaveEvent(event);
}

void ViewportCanvasWidget::drawBackground(QPainter &painter) const
{
    const QPointF center(width() * 0.5, height() * 0.55);
    const qreal radius = qMax(width(), height()) * 0.58;
    QRadialGradient grad(center, radius, center);
    grad.setColorAt(0.0, QColor(0x1b, 0x1b, 0x1e));
    grad.setColorAt(1.0, QColor(0x0d, 0x0d, 0x0e));
    painter.fillRect(rect(), grad);
}

void ViewportCanvasWidget::drawGrid(QPainter &painter) const
{
    const QPointF c = rect().center();
    const int lines = 8;
    const double step = 36.0;

    if (m_preset == ViewPreset::Iso) {
        const QPointF ux(qCos(qDegreesToRadians(30.0)) * step,
                          qSin(qDegreesToRadians(30.0)) * step);
        const QPointF uy(-qCos(qDegreesToRadians(30.0)) * step,
                          qSin(qDegreesToRadians(30.0)) * step);

        for (int i = -lines; i <= lines; ++i) {
            const bool major = (i == 0);
            painter.setPen(QPen(major ? QColor(255, 255, 255, 42) : QColor(255, 255, 255, 16), major ? 1.2 : 1.0));
            painter.drawLine(c + ux * i - uy * lines, c + ux * i + uy * lines);
            painter.drawLine(c + uy * i - ux * lines, c + uy * i + ux * lines);
        }
        return;
    }

    for (int i = -lines; i <= lines; ++i) {
        const bool major = (i == 0);
        painter.setPen(QPen(major ? QColor(255, 255, 255, 42) : QColor(255, 255, 255, 16), major ? 1.2 : 1.0));
        painter.drawLine(QPointF(c.x() + i * step, c.y() - lines * step),
                         QPointF(c.x() + i * step, c.y() + lines * step));
        painter.drawLine(QPointF(c.x() - lines * step, c.y() + i * step),
                         QPointF(c.x() + lines * step, c.y() + i * step));
    }
}

void ViewportCanvasWidget::drawConstructionPlanes(QPainter &painter) const
{
    const QPointF c = rect().center();
    const double s = 88.0;

    auto drawQuad = [&](const QPolygonF &poly, const QColor &stroke, const QColor &fill, const QString &label) {
        painter.setPen(QPen(stroke, 1.2, Qt::DashLine));
        painter.setBrush(fill);
        painter.drawPolygon(poly);
        painter.setPen(stroke.lighter(120));
        painter.drawText(poly.at(1) + QPointF(6, 4), label);
    };

    if (m_planes.xy) {
        QPolygonF poly;
        if (m_preset == ViewPreset::Iso) {
            const QPointF ux(qCos(qDegreesToRadians(30.0)) * s, qSin(qDegreesToRadians(30.0)) * s);
            const QPointF uy(-qCos(qDegreesToRadians(30.0)) * s, qSin(qDegreesToRadians(30.0)) * s);
            poly << (c - ux - uy) << (c + ux - uy) << (c + ux + uy) << (c - ux + uy);
        } else {
            poly << (c + QPointF(-s, -s)) << (c + QPointF(s, -s)) << (c + QPointF(s, s)) << (c + QPointF(-s, s));
        }
        drawQuad(poly, QColor(0xff, 0xb2, 0x4d, 170), QColor(0xff, 0xb2, 0x4d, 22), QStringLiteral("XY"));
    }

    if (m_planes.xz) {
        QPolygonF poly;
        if (m_preset == ViewPreset::Iso) {
            const QPointF ux(qCos(qDegreesToRadians(30.0)) * s, qSin(qDegreesToRadians(30.0)) * s);
            const QPointF uz(0.0, -s);
            poly << (c - ux) << (c + ux) << (c + ux + uz) << (c - ux + uz);
        } else {
            poly << (c + QPointF(-s, -s * 0.6)) << (c + QPointF(s, -s * 0.6)) << (c + QPointF(s, s * 0.6)) << (c + QPointF(-s, s * 0.6));
        }
        drawQuad(poly, QColor(0x7d, 0xc4, 0xff, 170), QColor(0x7d, 0xc4, 0xff, 20), QStringLiteral("XZ"));
    }

    if (m_planes.yz) {
        QPolygonF poly;
        if (m_preset == ViewPreset::Iso) {
            const QPointF uy(-qCos(qDegreesToRadians(30.0)) * s, qSin(qDegreesToRadians(30.0)) * s);
            const QPointF uz(0.0, -s);
            poly << (c - uy) << (c + uy) << (c + uy + uz) << (c - uy + uz);
        } else {
            poly << (c + QPointF(-s * 0.6, -s)) << (c + QPointF(s * 0.6, -s)) << (c + QPointF(s * 0.6, s)) << (c + QPointF(-s * 0.6, s));
        }
        drawQuad(poly, QColor(0x89, 0xd8, 0x95, 170), QColor(0x89, 0xd8, 0x95, 20), QStringLiteral("YZ"));
    }
}

void ViewportCanvasWidget::drawPlaceholderBadge(QPainter &painter) const
{
    painter.setFont(QFont(QStringLiteral("Segoe UI"), 9));
    painter.setPen(QColor(255, 255, 255, 58));
    const QString text = QStringLiteral("%1  ·  %2")
                             .arg(presetDisplayName(m_preset).toUpper(), m_activeToolLabel.toUpper());
    painter.drawText(QRect(0, 10, width(), 22), Qt::AlignHCenter | Qt::AlignVCenter, text);

    if (!m_logoWatermark.isNull()) {
        const int targetW = qMin(260, qMax(140, width() / 3));
        const QPixmap wm = m_logoWatermark.scaledToWidth(targetW, Qt::SmoothTransformation);
        painter.save();
        painter.setOpacity(0.11);
        painter.drawPixmap((width() - wm.width()) / 2, (height() - wm.height()) / 2 - 10, wm);
        painter.restore();
    }

    painter.setFont(QFont(QStringLiteral("Segoe UI"), 8));
    painter.setPen(QColor(255, 255, 255, 42));
    painter.drawText(rect().adjusted(0, 74, 0, 0), Qt::AlignCenter,
                     QStringLiteral("Frontend Preview — Ready for CAD Backend Viewport"));
}

} // namespace ncad
