#include "ui/icons/BrowserIcons.h"

#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPolygonF>
#include <QtMath>
#include <functional>

namespace ncad::browser_icons {

namespace {

QIcon makeIcon(int size, const QColor &normalColor, const std::function<void(QPainter &, const QColor &, qreal)> &drawFn)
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

QIcon doubleChevronLeft(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.35, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        for (qreal ox : {0.22, 0.50}) {
            QPainterPath path;
            path.moveTo(s * (ox + 0.24), s * 0.26);
            path.lineTo(s * ox, s * 0.50);
            path.lineTo(s * (ox + 0.24), s * 0.74);
            p.drawPath(path);
        }
    });
}

QIcon doubleChevronRight(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.35, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        for (qreal ox : {0.26, 0.54}) {
            QPainterPath path;
            path.moveTo(s * ox, s * 0.26);
            path.lineTo(s * (ox + 0.24), s * 0.50);
            path.lineTo(s * ox, s * 0.74);
            p.drawPath(path);
        }
    });
}

QIcon minus(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.5, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.22, s * 0.50), QPointF(s * 0.78, s * 0.50));
    });
}

QIcon plus(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.5, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.22, s * 0.50), QPointF(s * 0.78, s * 0.50));
        p.drawLine(QPointF(s * 0.50, s * 0.22), QPointF(s * 0.50, s * 0.78));
    });
}

QIcon chevronRight(const QColor &color)
{
    return makeIcon(12, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPainterPath path;
        path.moveTo(s * 0.36, s * 0.22);
        path.lineTo(s * 0.66, s * 0.50);
        path.lineTo(s * 0.36, s * 0.78);
        p.drawPath(path);
    });
}

QIcon chevronDown(const QColor &color)
{
    return makeIcon(12, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPainterPath path;
        path.moveTo(s * 0.22, s * 0.36);
        path.lineTo(s * 0.50, s * 0.66);
        path.lineTo(s * 0.78, s * 0.36);
        p.drawPath(path);
    });
}

QIcon eyeOpen(const QColor &color)
{
    return makeIcon(16, color, [](QPainter &p, const QColor &c, qreal s) {
        QPainterPath eye;
        eye.moveTo(s * 0.12, s * 0.50);
        eye.quadTo(s * 0.50, s * 0.16, s * 0.88, s * 0.50);
        eye.quadTo(s * 0.50, s * 0.84, s * 0.12, s * 0.50);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawPath(eye);

        p.setBrush(QColor(0x28, 0x2d, 0x36));
        p.drawEllipse(QPointF(s * 0.50, s * 0.50), s * 0.16, s * 0.16);
        p.setBrush(c);
        p.drawEllipse(QPointF(s * 0.50, s * 0.50), s * 0.08, s * 0.08);
    });
}

QIcon eyeClosed(const QColor &color)
{
    return makeIcon(16, color, [](QPainter &p, const QColor &c, qreal s) {
        QPainterPath eye;
        eye.moveTo(s * 0.14, s * 0.50);
        eye.quadTo(s * 0.50, s * 0.20, s * 0.86, s * 0.50);
        eye.quadTo(s * 0.50, s * 0.80, s * 0.14, s * 0.50);
        p.setPen(QPen(c, 1.25));
        p.setBrush(Qt::NoBrush);
        p.drawPath(eye);

        p.setPen(QPen(c, 1.5, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.20, s * 0.80), QPointF(s * 0.80, s * 0.20));
    });
}

QIcon component(const QColor &color)
{
    return makeIcon(16, color, [](QPainter &p, const QColor &c, qreal s) {
        // Isometric 3-cube assembly mark matching Fusion's component icon
        p.setPen(QPen(QColor(0x23, 0x27, 0x30), 0.7));
        p.setBrush(c);
        p.drawRoundedRect(QRectF(s * 0.18, s * 0.50, s * 0.30, s * 0.30), 1.0, 1.0);
        p.drawRoundedRect(QRectF(s * 0.50, s * 0.50, s * 0.30, s * 0.30), 1.0, 1.0);
        p.setBrush(c.lighter(108));
        p.drawRoundedRect(QRectF(s * 0.32, s * 0.20, s * 0.32, s * 0.32), 1.0, 1.0);
    });
}

QIcon gear(const QColor &color)
{
    return makeIcon(16, color, [](QPainter &p, const QColor &c, qreal s) {
        const QPointF center(s * 0.50, s * 0.50);
        p.setPen(QPen(c, 2.0, Qt::SolidLine, Qt::RoundCap));
        for (int i = 0; i < 8; ++i) {
            const qreal a = qDegreesToRadians(i * 45.0);
            p.drawLine(center + QPointF(qCos(a) * s * 0.24, qSin(a) * s * 0.24),
                       center + QPointF(qCos(a) * s * 0.38, qSin(a) * s * 0.38));
        }
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(center, s * 0.26, s * 0.26);
        p.setBrush(QColor(0x2e, 0x34, 0x40));
        p.drawEllipse(center, s * 0.12, s * 0.12);
    });
}

QIcon folder(const QColor &color)
{
    return makeIcon(16, color, [](QPainter &p, const QColor &c, qreal s) {
        QPainterPath path;
        path.moveTo(s * 0.14, s * 0.28);
        path.lineTo(s * 0.42, s * 0.28);
        path.lineTo(s * 0.50, s * 0.38);
        path.lineTo(s * 0.86, s * 0.38);
        path.lineTo(s * 0.86, s * 0.78);
        path.lineTo(s * 0.14, s * 0.78);
        path.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawPath(path);
    });
}

QIcon activeRadio(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 2.0));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QPointF(s * 0.50, s * 0.50), s * 0.28, s * 0.28);
    });
}

QIcon bodyCube(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(QColor(0x1f, 0x24, 0x2c), 0.7));
        p.setBrush(c);
        p.drawPolygon(QPolygonF({QPointF(s * 0.50, s * 0.14), QPointF(s * 0.84, s * 0.32),
                                 QPointF(s * 0.50, s * 0.50), QPointF(s * 0.16, s * 0.32)}));
        p.setBrush(c.darker(118));
        p.drawPolygon(QPolygonF({QPointF(s * 0.16, s * 0.32), QPointF(s * 0.50, s * 0.50),
                                 QPointF(s * 0.50, s * 0.86), QPointF(s * 0.16, s * 0.68)}));
        p.setBrush(c.darker(138));
        p.drawPolygon(QPolygonF({QPointF(s * 0.84, s * 0.32), QPointF(s * 0.50, s * 0.50),
                                 QPointF(s * 0.50, s * 0.86), QPointF(s * 0.84, s * 0.68)}));
    });
}

QIcon plane(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.2));
        p.setBrush(QColor(c.red(), c.green(), c.blue(), 65));
        p.drawPolygon(QPolygonF({QPointF(s * 0.22, s * 0.34), QPointF(s * 0.76, s * 0.20),
                                 QPointF(s * 0.78, s * 0.68), QPointF(s * 0.24, s * 0.82)}));
    });
}

QIcon view(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.2));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(QRectF(s * 0.16, s * 0.22, s * 0.68, s * 0.56), 1.5, 1.5);
        p.drawLine(QPointF(s * 0.16, s * 0.42), QPointF(s * 0.84, s * 0.42));
    });
}

} // namespace ncad::browser_icons
