#include "ui/icons/TopBarIcons.h"

#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPolygonF>
#include <QtMath>
#include <functional>

namespace ncad::icons {

namespace {

QIcon makeIcon(int size, const QColor &normalColor, const std::function<void(QPainter &, const QColor &, qreal)> &drawFn)
{
    auto render = [&](const QColor &color) {
        const qreal dpr = 2.0;
        QPixmap pm(qRound(size * dpr), qRound(size * dpr));
        pm.fill(Qt::transparent);
        pm.setDevicePixelRatio(dpr);

        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing, true);
        drawFn(p, color, static_cast<qreal>(size));
        return pm;
    };

    QIcon icon;
    icon.addPixmap(render(normalColor), QIcon::Normal, QIcon::Off);
    icon.addPixmap(render(QColor(0xff, 0xff, 0xff)), QIcon::Active, QIcon::Off);
    icon.addPixmap(render(QColor(0xff, 0xff, 0xff)), QIcon::Normal, QIcon::On);
    icon.addPixmap(render(QColor(0x55, 0x55, 0x5c)), QIcon::Disabled, QIcon::Off);
    return icon;
}

} // namespace

QIcon home(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        QPainterPath roof;
        roof.moveTo(s * 0.5, s * 0.16);
        roof.lineTo(s * 0.86, s * 0.48);
        roof.lineTo(s * 0.76, s * 0.48);
        roof.lineTo(s * 0.76, s * 0.82);
        roof.lineTo(s * 0.58, s * 0.82);
        roof.lineTo(s * 0.58, s * 0.60);
        roof.lineTo(s * 0.42, s * 0.60);
        roof.lineTo(s * 0.42, s * 0.82);
        roof.lineTo(s * 0.24, s * 0.82);
        roof.lineTo(s * 0.24, s * 0.48);
        roof.lineTo(s * 0.14, s * 0.48);
        roof.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawPath(roof);
    });
}

QIcon dataPanel(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        const qreal cell = s * 0.17;
        const qreal gap = s * 0.085;
        const qreal total = cell * 3 + gap * 2;
        const qreal ox = (s - total) * 0.5;
        const qreal oy = (s - total) * 0.5;
        for (int r = 0; r < 3; ++r) {
            for (int col = 0; col < 3; ++col) {
                p.drawRoundedRect(QRectF(ox + col * (cell + gap), oy + r * (cell + gap), cell, cell), 0.7, 0.7);
            }
        }
    });
}

QIcon fileMenu(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        QPainterPath page;
        page.moveTo(s * 0.24, s * 0.14);
        page.lineTo(s * 0.60, s * 0.14);
        page.lineTo(s * 0.78, s * 0.34);
        page.lineTo(s * 0.78, s * 0.84);
        page.lineTo(s * 0.24, s * 0.84);
        page.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawPath(page);

        p.setBrush(QColor(0x18, 0x18, 0x1b, 150));
        QPainterPath fold;
        fold.moveTo(s * 0.60, s * 0.14);
        fold.lineTo(s * 0.60, s * 0.34);
        fold.lineTo(s * 0.78, s * 0.34);
        fold.closeSubpath();
        p.drawPath(fold);
    });
}

QIcon save(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        QPainterPath body;
        body.moveTo(s * 0.18, s * 0.16);
        body.lineTo(s * 0.68, s * 0.16);
        body.lineTo(s * 0.82, s * 0.30);
        body.lineTo(s * 0.82, s * 0.82);
        body.lineTo(s * 0.18, s * 0.82);
        body.closeSubpath();
        p.setPen(QPen(c, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPath(body);

        // Top shutter
        p.drawRect(QRectF(s * 0.30, s * 0.16, s * 0.30, s * 0.20));
        // Bottom label area
        p.setBrush(c);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(QRectF(s * 0.30, s * 0.54, s * 0.40, s * 0.28), 1.0, 1.0);
    });
}

QIcon undo(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        QPainterPath path;
        path.moveTo(s * 0.22, s * 0.46);
        path.cubicTo(s * 0.42, s * 0.24, s * 0.78, s * 0.30, s * 0.78, s * 0.66);
        p.drawPath(path);

        QPainterPath head;
        head.moveTo(s * 0.20, s * 0.28);
        head.lineTo(s * 0.20, s * 0.49);
        head.lineTo(s * 0.41, s * 0.49);
        p.drawPath(head);
    });
}

QIcon redo(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        QPainterPath path;
        path.moveTo(s * 0.78, s * 0.46);
        path.cubicTo(s * 0.58, s * 0.24, s * 0.22, s * 0.30, s * 0.22, s * 0.66);
        p.drawPath(path);

        QPainterPath head;
        head.moveTo(s * 0.80, s * 0.28);
        head.lineTo(s * 0.80, s * 0.49);
        head.lineTo(s * 0.59, s * 0.49);
        p.drawPath(head);
    });
}

QIcon plus(const QColor &color)
{
    return makeIcon(16, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.5, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.5, s * 0.22), QPointF(s * 0.5, s * 0.78));
        p.drawLine(QPointF(s * 0.22, s * 0.5), QPointF(s * 0.78, s * 0.5));
    });
}

QIcon close(const QColor &color)
{
    return makeIcon(12, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.35, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(s * 0.24, s * 0.24), QPointF(s * 0.76, s * 0.76));
        p.drawLine(QPointF(s * 0.76, s * 0.24), QPointF(s * 0.24, s * 0.76));
    });
}

QIcon lock(const QColor &color)
{
    return makeIcon(14, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.25, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawArc(QRectF(s * 0.30, s * 0.16, s * 0.40, s * 0.44), 0, 180 * 16);
        p.drawRoundedRect(QRectF(s * 0.22, s * 0.46, s * 0.56, s * 0.40), 1.4, 1.4);
    });
}

QIcon chevronDown(const QColor &color)
{
    return makeIcon(10, color, [](QPainter &p, const QColor &c, qreal s) {
        QPolygonF tri;
        tri << QPointF(s * 0.18, s * 0.34) << QPointF(s * 0.82, s * 0.34) << QPointF(s * 0.5, s * 0.72);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawPolygon(tri);
    });
}

QIcon syncStatus()
{
    return makeIcon(18, QColor(0x3a, 0xa0, 0xf2), [](QPainter &p, const QColor & /*c*/, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0x2d, 0x9c, 0xeb));
        p.drawEllipse(QRectF(s * 0.12, s * 0.12, s * 0.76, s * 0.76));

        p.setPen(QPen(Qt::white, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawLine(QPointF(s * 0.5, s * 0.69), QPointF(s * 0.5, s * 0.31));
        p.drawLine(QPointF(s * 0.34, s * 0.47), QPointF(s * 0.5, s * 0.31));
        p.drawLine(QPointF(s * 0.66, s * 0.47), QPointF(s * 0.5, s * 0.31));
    });
}

QIcon extensions(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.8, Qt::SolidLine, Qt::RoundCap));
        const QPointF center(s * 0.5, s * 0.5);
        for (int i = 0; i < 8; ++i) {
            const qreal angle = qDegreesToRadians(i * 45.0);
            const qreal r0 = (i % 2 == 0) ? s * 0.18 : s * 0.24;
            const qreal r1 = s * 0.38;
            p.drawLine(center + QPointF(qCos(angle) * r0, qSin(angle) * r0),
                       center + QPointF(qCos(angle) * r1, qSin(angle) * r1));
        }
    });
}

QIcon plugins(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.35, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QRectF(s * 0.14, s * 0.14, s * 0.72, s * 0.72));
        p.drawLine(QPointF(s * 0.36, s * 0.46), QPointF(s * 0.52, s * 0.62));
        p.drawLine(QPointF(s * 0.46, s * 0.36), QPointF(s * 0.56, s * 0.26));
        p.drawLine(QPointF(s * 0.62, s * 0.52), QPointF(s * 0.72, s * 0.42));
        p.drawLine(QPointF(s * 0.44, s * 0.54), QPointF(s * 0.30, s * 0.68));
    });
}

QIcon jobClock(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(QPen(c, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QRectF(s * 0.14, s * 0.14, s * 0.72, s * 0.72));
        p.drawLine(QPointF(s * 0.5, s * 0.5), QPointF(s * 0.5, s * 0.29));
        p.drawLine(QPointF(s * 0.5, s * 0.5), QPointF(s * 0.66, s * 0.58));
    });
}

QIcon bell(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        QPainterPath path;
        path.moveTo(s * 0.5, s * 0.16);
        path.cubicTo(s * 0.30, s * 0.16, s * 0.24, s * 0.34, s * 0.24, s * 0.54);
        path.lineTo(s * 0.16, s * 0.70);
        path.lineTo(s * 0.84, s * 0.70);
        path.lineTo(s * 0.76, s * 0.54);
        path.cubicTo(s * 0.76, s * 0.34, s * 0.70, s * 0.16, s * 0.5, s * 0.16);
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawPath(path);
        p.drawEllipse(QRectF(s * 0.42, s * 0.74, s * 0.16, s * 0.12));
    });
}

QIcon helpCircle(const QColor &color)
{
    return makeIcon(18, color, [](QPainter &p, const QColor &c, qreal s) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawEllipse(QRectF(s * 0.12, s * 0.12, s * 0.76, s * 0.76));

        p.setPen(QColor(0x16, 0x16, 0x19));
        QFont f(QStringLiteral("Segoe UI"), 10, QFont::Bold);
        p.setFont(f);
        p.drawText(QRectF(0, 0, s, s), Qt::AlignCenter, QStringLiteral("?"));
    });
}

} // namespace ncad::icons
