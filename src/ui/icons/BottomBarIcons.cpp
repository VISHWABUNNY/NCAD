#include "ui/icons/BottomBarIcons.h"

#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPolygonF>
#include <QtMath>
#include <functional>

namespace ncad::bottom_icons {

namespace {

QIcon makeIcon(int size, const std::function<void(QPainter &, qreal)> &drawFn)
{
    constexpr qreal dpr = 2.0;
    QPixmap pm(qRound(size * dpr), qRound(size * dpr));
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(dpr);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    drawFn(p, static_cast<qreal>(size));

    QIcon icon;
    icon.addPixmap(pm);
    return icon;
}

QIcon makeMono(int size, const QColor &normalColor, const std::function<void(QPainter &, const QColor &, qreal)> &drawFn)
{
    auto render = [&](const QColor &c) {
        constexpr qreal dpr = 2.0;
        QPixmap pm(qRound(size * dpr), qRound(size * dpr));
        pm.fill(Qt::transparent);
        pm.setDevicePixelRatio(dpr);

        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing, true);
        drawFn(p, c, static_cast<qreal>(size));
        return pm;
    };

    QIcon icon;
    icon.addPixmap(render(normalColor), QIcon::Normal, QIcon::Off);
    icon.addPixmap(render(QColor(0xff, 0xff, 0xff)), QIcon::Active, QIcon::Off);
    return icon;
}

} // namespace

// --- Transport icons ---

QIcon stepFirst(const QColor &color)
{
    return makeMono(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawRect(QRectF(s * 0.16, s * 0.22, s * 0.13, s * 0.56));
        p.drawPolygon(QPolygonF({QPointF(s * 0.78, s * 0.22), QPointF(s * 0.34, s * 0.50), QPointF(s * 0.78, s * 0.78)}));
    });
}

QIcon stepPrev(const QColor &color)
{
    return makeMono(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawRect(QRectF(s * 0.52, s * 0.24, s * 0.12, s * 0.52));
        p.drawPolygon(QPolygonF({QPointF(s * 0.54, s * 0.24), QPointF(s * 0.20, s * 0.50), QPointF(s * 0.54, s * 0.76)}));
    });
}

QIcon play(const QColor &color)
{
    return makeMono(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawPolygon(QPolygonF({QPointF(s * 0.26, s * 0.18), QPointF(s * 0.80, s * 0.50), QPointF(s * 0.26, s * 0.82)}));
    });
}

QIcon pause(const QColor &color)
{
    return makeMono(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawRoundedRect(QRectF(s * 0.22, s * 0.20, s * 0.20, s * 0.60), 1.0, 1.0);
        p.drawRoundedRect(QRectF(s * 0.58, s * 0.20, s * 0.20, s * 0.60), 1.0, 1.0);
    });
}

QIcon stepNext(const QColor &color)
{
    return makeMono(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawRect(QRectF(s * 0.36, s * 0.24, s * 0.12, s * 0.52));
        p.drawPolygon(QPolygonF({QPointF(s * 0.46, s * 0.24), QPointF(s * 0.80, s * 0.50), QPointF(s * 0.46, s * 0.76)}));
    });
}

QIcon stepLast(const QColor &color)
{
    return makeMono(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawRect(QRectF(s * 0.71, s * 0.22, s * 0.13, s * 0.56));
        p.drawPolygon(QPolygonF({QPointF(s * 0.22, s * 0.22), QPointF(s * 0.66, s * 0.50), QPointF(s * 0.22, s * 0.78)}));
    });
}

QIcon gear(const QColor &color)
{
    return makeMono(16, color, [](QPainter &p, const QColor &c, qreal s) {
        const QPointF center(s * 0.50, s * 0.50);
        p.setPen(QPen(c, 2.0, Qt::SolidLine, Qt::RoundCap));
        for (int i = 0; i < 8; ++i) {
            const qreal a = qDegreesToRadians(i * 45.0);
            p.drawLine(center + QPointF(qCos(a) * s * 0.23, qSin(a) * s * 0.23),
                       center + QPointF(qCos(a) * s * 0.39, qSin(a) * s * 0.39));
        }
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(center, s * 0.26, s * 0.26);
        p.setBrush(QColor(0x2d, 0x32, 0x3c));
        p.drawEllipse(center, s * 0.11, s * 0.11);
    });
}

QIcon plus(const QColor &color)
{
    return makeMono(12, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.4, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.50, s * 0.20), QPointF(s * 0.50, s * 0.80));
        p.drawLine(QPointF(s * 0.20, s * 0.50), QPointF(s * 0.80, s * 0.50));
    });
}

// --- Floating Viewport Nav Bar icons ---

QIcon orbit()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(QPen(QColor(0x5b, 0x9c, 0xd6), 1.3));
        p.drawLine(QPointF(s * 0.50, s * 0.12), QPointF(s * 0.50, s * 0.88));
        p.setPen(QPen(QColor(0xd8, 0xdc, 0xe4), 1.25));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QRectF(s * 0.14, s * 0.34, s * 0.72, s * 0.32));
        p.setPen(QPen(QColor(0x5b, 0x9c, 0xd6), 1.15));
        p.drawArc(QRectF(s * 0.32, s * 0.16, s * 0.36, s * 0.68), 20 * 16, 140 * 16);
    });
}

QIcon lookAt()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(QPen(QColor(0xdf, 0xe3, 0xeb), 1.2));
        p.setBrush(QColor(0xdc, 0xe0, 0xe8));
        p.drawRoundedRect(QRectF(s * 0.16, s * 0.34, s * 0.68, s * 0.46), 1.2, 1.2);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0x6c, 0xb6, 0xf0));
        p.drawRect(QRectF(s * 0.28, s * 0.46, s * 0.44, s * 0.22));
        p.setPen(QPen(QColor(0xc4, 0xca, 0xd6), 1.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawLine(QPointF(s * 0.26, s * 0.32), QPointF(s * 0.50, s * 0.16));
        p.drawLine(QPointF(s * 0.50, s * 0.16), QPointF(s * 0.74, s * 0.32));
    });
}

QIcon pan()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0xe2, 0xe5, 0xec));
        // Palm
        p.drawRoundedRect(QRectF(s * 0.30, s * 0.44, s * 0.42, s * 0.38), 2.5, 2.5);
        // Fingers
        p.drawRoundedRect(QRectF(s * 0.31, s * 0.18, s * 0.10, s * 0.34), 1.6, 1.6);
        p.drawRoundedRect(QRectF(s * 0.44, s * 0.12, s * 0.10, s * 0.40), 1.6, 1.6);
        p.drawRoundedRect(QRectF(s * 0.57, s * 0.16, s * 0.10, s * 0.36), 1.6, 1.6);
        p.drawRoundedRect(QRectF(s * 0.69, s * 0.28, s * 0.09, s * 0.28), 1.6, 1.6);
        // Thumb
        p.save();
        p.translate(s * 0.28, s * 0.58);
        p.rotate(-35);
        p.drawRoundedRect(QRectF(-s * 0.06, -s * 0.16, s * 0.10, s * 0.24), 1.6, 1.6);
        p.restore();
    });
}

QIcon zoom()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(QPen(QColor(0xdc, 0xe0, 0xe8), 1.4));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QRectF(s * 0.16, s * 0.16, s * 0.48, s * 0.48));
        p.setPen(QPen(QColor(0xdc, 0xe0, 0xe8), 1.9, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.58, s * 0.58), QPointF(s * 0.84, s * 0.84));
        p.setPen(QPen(QColor(0x6c, 0xb6, 0xf0), 1.25));
        p.drawLine(QPointF(s * 0.32, s * 0.40), QPointF(s * 0.48, s * 0.40));
        p.drawLine(QPointF(s * 0.40, s * 0.32), QPointF(s * 0.40, s * 0.48));
        p.setPen(QPen(QColor(0xe8, 0xbc, 0x5c), 1.2));
        p.drawLine(QPointF(s * 0.70, s * 0.26), QPointF(s * 0.86, s * 0.26));
        p.drawLine(QPointF(s * 0.78, s * 0.18), QPointF(s * 0.78, s * 0.34));
    });
}

QIcon zoomWindow()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(QPen(QColor(0xd8, 0xdc, 0xe4), 1.2, Qt::DashLine));
        p.setBrush(Qt::NoBrush);
        p.drawRect(QRectF(s * 0.16, s * 0.16, s * 0.68, s * 0.68));
        p.setPen(QPen(QColor(0x9a, 0xa2, 0xb2), 1.15));
        p.drawEllipse(QRectF(s * 0.28, s * 0.28, s * 0.44, s * 0.44));
        p.setPen(QPen(QColor(0xe8, 0xbc, 0x5c), 1.4, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.68, s * 0.68), QPointF(s * 0.84, s * 0.84));
    });
}

QIcon displaySettings()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(QPen(QColor(0xd8, 0xdc, 0xe4), 1.2));
        p.setBrush(QColor(0x3b, 0x42, 0x4f));
        p.drawRoundedRect(QRectF(s * 0.12, s * 0.18, s * 0.76, s * 0.50), 1.4, 1.4);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0xc4, 0xca, 0xd6));
        p.drawRect(QRectF(s * 0.42, s * 0.68, s * 0.16, s * 0.10));
        p.drawRect(QRectF(s * 0.28, s * 0.78, s * 0.44, s * 0.08));
    });
}

QIcon gridSnaps()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(QPen(QColor(0xd8, 0xdc, 0xe4), 1.05));
        for (int i = 0; i <= 3; ++i) {
            const qreal v = s * (0.14 + i * 0.24);
            p.drawLine(QPointF(v, s * 0.14), QPointF(v, s * 0.86));
            p.drawLine(QPointF(s * 0.14, v), QPointF(s * 0.86, v));
        }
    });
}

QIcon viewports()
{
    return makeIcon(16, [](QPainter &p, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0xd8, 0xdc, 0xe4));
        p.drawRoundedRect(QRectF(s * 0.14, s * 0.16, s * 0.32, s * 0.30), 1.0, 1.0);
        p.drawRoundedRect(QRectF(s * 0.54, s * 0.16, s * 0.32, s * 0.30), 1.0, 1.0);
        p.drawRoundedRect(QRectF(s * 0.14, s * 0.54, s * 0.32, s * 0.30), 1.0, 1.0);
        p.drawRoundedRect(QRectF(s * 0.54, s * 0.54, s * 0.32, s * 0.30), 1.0, 1.0);
    });
}

} // namespace ncad::bottom_icons
