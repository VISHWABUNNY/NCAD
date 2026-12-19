#include "ui/icons/RibbonIcons.h"

#include <QHash>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPolygonF>
#include <QtMath>
#include <functional>

namespace ncad::ribbon_icons {

namespace {

const QColor kBlue(0x63, 0xb3, 0xed);
const QColor kBlueBright(0x8a, 0xcc, 0xf8);
const QColor kBlueDeep(0x3a, 0x86, 0xc8);
const QColor kSilver(0xdc, 0xdf, 0xe6);
const QColor kSilverDim(0x8f, 0x95, 0xa2);
const QColor kDark(0x23, 0x26, 0x2e);
const QColor kGreen(0x52, 0xc7, 0x7a);
const QColor kAmber(0xe8, 0xb6, 0x54);
const QColor kOrange(0xd9, 0x8a, 0x62);
const QColor kPurple(0x7c, 0x63, 0xa8);
const QColor kBadgeBlue(0x2d, 0x9c, 0xeb);

using DrawFn = std::function<void(QPainter &, qreal)>;

QIcon makeRibbonIcon(const DrawFn &drawFn)
{
    constexpr int kSize = 26;
    constexpr qreal kDpr = 2.0;

    QPixmap pm(qRound(kSize * kDpr), qRound(kSize * kDpr));
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(kDpr);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    drawFn(p, static_cast<qreal>(kSize));

    QIcon icon;
    icon.addPixmap(pm);
    return icon;
}

void drawPlusBadge(QPainter &p, qreal cx, qreal cy, qreal r)
{
    p.setPen(QPen(kGreen, 2.2, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(cx - r, cy), QPointF(cx + r, cy));
    p.drawLine(QPointF(cx, cy - r), QPointF(cx, cy + r));
}

void drawUpBadge(QPainter &p, qreal cx, qreal cy, qreal r)
{
    p.setPen(Qt::NoPen);
    p.setBrush(kBadgeBlue);
    p.drawEllipse(QPointF(cx, cy), r, r);

    p.setPen(QPen(Qt::white, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawLine(QPointF(cx, cy + r * 0.48), QPointF(cx, cy - r * 0.46));
    p.drawLine(QPointF(cx - r * 0.36, cy - r * 0.1), QPointF(cx, cy - r * 0.46));
    p.drawLine(QPointF(cx + r * 0.36, cy - r * 0.1), QPointF(cx, cy - r * 0.46));
}

const QHash<QString, DrawFn> &registry()
{
    static const QHash<QString, DrawFn> map = {
        {QStringLiteral("sketch"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kSilverDim, 1.2));
            p.setBrush(Qt::NoBrush);
            p.drawRect(QRectF(s * 0.14, s * 0.16, s * 0.62, s * 0.62));
            p.setPen(QPen(kSilver, 1.3));
            p.drawLine(QPointF(s * 0.14, s * 0.38), QPointF(s * 0.56, s * 0.38));
            p.drawLine(QPointF(s * 0.38, s * 0.16), QPointF(s * 0.38, s * 0.58));
            p.drawArc(QRectF(s * 0.30, s * 0.34, s * 0.42, s * 0.42), 90 * 16, 90 * 16);
            drawPlusBadge(p, s * 0.74, s * 0.74, s * 0.14);
        }},
        {QStringLiteral("extrude"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(kBlueDeep);
            p.drawRoundedRect(QRectF(s * 0.14, s * 0.62, s * 0.54, s * 0.22), 1.5, 1.5);
            p.setBrush(kBlueBright);
            p.drawRoundedRect(QRectF(s * 0.14, s * 0.20, s * 0.54, s * 0.44), 1.5, 1.5);
            p.setPen(QPen(kSilver, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawLine(QPointF(s * 0.80, s * 0.68), QPointF(s * 0.80, s * 0.18));
            p.drawLine(QPointF(s * 0.71, s * 0.28), QPointF(s * 0.80, s * 0.18));
            p.drawLine(QPointF(s * 0.89, s * 0.28), QPointF(s * 0.80, s * 0.18));
        }},
        {QStringLiteral("revolve"), [](QPainter &p, qreal s) {
            QPainterPath sweep;
            sweep.moveTo(s * 0.16, s * 0.48);
            sweep.quadTo(s * 0.50, s * 0.32, s * 0.84, s * 0.48);
            sweep.lineTo(s * 0.84, s * 0.78);
            sweep.quadTo(s * 0.50, s * 0.64, s * 0.16, s * 0.78);
            sweep.closeSubpath();
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kBlue);
            p.drawPath(sweep);
            p.setPen(QPen(kSilver, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.setBrush(Qt::NoBrush);
            p.drawArc(QRectF(s * 0.18, s * 0.16, s * 0.64, s * 0.34), 15 * 16, 150 * 16);
            p.drawLine(QPointF(s * 0.14, s * 0.28), QPointF(s * 0.20, s * 0.36));
            p.drawLine(QPointF(s * 0.28, s * 0.30), QPointF(s * 0.20, s * 0.36));
        }},
        {QStringLiteral("hole"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kSilver);
            p.drawRoundedRect(QRectF(s * 0.14, s * 0.20, s * 0.72, s * 0.64), 2.0, 2.0);
            p.setBrush(kDark);
            p.drawEllipse(QPointF(s * 0.50, s * 0.52), s * 0.22, s * 0.22);
            p.setBrush(kBlue);
            p.drawEllipse(QPointF(s * 0.48, s * 0.55), s * 0.16, s * 0.16);
        }},
        {QStringLiteral("pattern"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kSilverDim, 1.2));
            p.setBrush(Qt::NoBrush);
            p.drawRect(QRectF(s * 0.22, s * 0.22, s * 0.56, s * 0.56));
            p.setPen(Qt::NoPen);
            p.setBrush(kBlueBright);
            for (qreal x : {0.14, 0.68}) {
                for (qreal y : {0.14, 0.68}) {
                    p.drawRoundedRect(QRectF(s * x, s * y, s * 0.18, s * 0.18), 1.0, 1.0);
                }
            }
        }},
        {QStringLiteral("press_pull"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(kBlue);
            p.drawRect(QRectF(s * 0.16, s * 0.18, s * 0.26, s * 0.66));
            p.setBrush(kSilver);
            p.drawRect(QRectF(s * 0.42, s * 0.18, s * 0.16, s * 0.66));
            p.setPen(QPen(kSilver, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawLine(QPointF(s * 0.62, s * 0.50), QPointF(s * 0.88, s * 0.50));
            p.drawLine(QPointF(s * 0.77, s * 0.40), QPointF(s * 0.88, s * 0.50));
            p.drawLine(QPointF(s * 0.77, s * 0.60), QPointF(s * 0.88, s * 0.50));
        }},
        {QStringLiteral("fillet"), [](QPainter &p, qreal s) {
            QPainterPath block;
            block.moveTo(s * 0.16, s * 0.18);
            block.lineTo(s * 0.48, s * 0.18);
            block.quadTo(s * 0.84, s * 0.18, s * 0.84, s * 0.56);
            block.lineTo(s * 0.84, s * 0.84);
            block.lineTo(s * 0.16, s * 0.84);
            block.closeSubpath();
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kSilver);
            p.drawPath(block);

            QPainterPath edge;
            edge.moveTo(s * 0.44, s * 0.18);
            edge.quadTo(s * 0.84, s * 0.18, s * 0.84, s * 0.58);
            edge.lineTo(s * 0.68, s * 0.58);
            edge.quadTo(s * 0.68, s * 0.34, s * 0.44, s * 0.34);
            edge.closeSubpath();
            p.setBrush(kBlueBright);
            p.drawPath(edge);
        }},
        {QStringLiteral("shell"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kSilver);
            p.drawRoundedRect(QRectF(s * 0.16, s * 0.18, s * 0.68, s * 0.66), 1.6, 1.6);
            p.setBrush(kBlueDeep);
            p.drawRect(QRectF(s * 0.28, s * 0.30, s * 0.44, s * 0.42));
            p.setBrush(kBlueBright);
            p.drawPolygon(QPolygonF({QPointF(s * 0.28, s * 0.30), QPointF(s * 0.72, s * 0.30),
                                     QPointF(s * 0.60, s * 0.44), QPointF(s * 0.28, s * 0.44)}));
        }},
        {QStringLiteral("combine"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kBlueDeep);
            p.drawRoundedRect(QRectF(s * 0.16, s * 0.16, s * 0.44, s * 0.44), 1.5, 1.5);
            p.setBrush(kBlueBright);
            p.drawRoundedRect(QRectF(s * 0.40, s * 0.40, s * 0.44, s * 0.44), 1.5, 1.5);
        }},
        {QStringLiteral("split"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kSilver);
            p.drawRect(QRectF(s * 0.14, s * 0.50, s * 0.72, s * 0.30));
            p.setBrush(kBlueBright);
            p.drawRect(QRectF(s * 0.14, s * 0.20, s * 0.72, s * 0.24));
        }},
        {QStringLiteral("move"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kSilver, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawLine(QPointF(s * 0.5, s * 0.14), QPointF(s * 0.5, s * 0.86));
            p.drawLine(QPointF(s * 0.14, s * 0.5), QPointF(s * 0.86, s * 0.5));
            p.setPen(Qt::NoPen);
            p.setBrush(kSilver);
            p.drawPolygon(QPolygonF({QPointF(s * 0.5, s * 0.10), QPointF(s * 0.38, s * 0.25), QPointF(s * 0.62, s * 0.25)}));
            p.drawPolygon(QPolygonF({QPointF(s * 0.5, s * 0.90), QPointF(s * 0.38, s * 0.75), QPointF(s * 0.62, s * 0.75)}));
            p.drawPolygon(QPolygonF({QPointF(s * 0.10, s * 0.5), QPointF(s * 0.25, s * 0.38), QPointF(s * 0.25, s * 0.62)}));
            p.drawPolygon(QPolygonF({QPointF(s * 0.90, s * 0.5), QPointF(s * 0.75, s * 0.38), QPointF(s * 0.75, s * 0.62)}));
        }},
        {QStringLiteral("parameters"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kSilverDim, 1.0));
            p.setBrush(kSilver);
            p.drawRect(QRectF(s * 0.16, s * 0.18, s * 0.22, s * 0.32));
            p.setBrush(QColor(0x46, 0x4b, 0x57));
            p.drawRect(QRectF(s * 0.44, s * 0.30, s * 0.40, s * 0.52));
            p.setPen(QPen(kSilver, 1.0));
            for (qreal y : {0.42, 0.54, 0.66}) {
                p.drawLine(QPointF(s * 0.46, s * y), QPointF(s * 0.82, s * y));
            }
            p.drawLine(QPointF(s * 0.27, s * 0.50), QPointF(s * 0.27, s * 0.76));
            p.drawLine(QPointF(s * 0.27, s * 0.76), QPointF(s * 0.44, s * 0.76));
        }},
        {QStringLiteral("joint"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kSilver);
            p.drawRoundedRect(QRectF(s * 0.18, s * 0.28, s * 0.52, s * 0.52), 2.0, 2.0);
            p.setPen(QPen(kBlueBright, 2.0, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(QPointF(s * 0.14, s * 0.24), QPointF(s * 0.46, s * 0.24));
            p.drawPolygon(QPolygonF({QPointF(s * 0.52, s * 0.24), QPointF(s * 0.38, s * 0.15), QPointF(s * 0.38, s * 0.33)}));
            p.setPen(QPen(kDark, 1.6));
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(QRectF(s * 0.50, s * 0.52, s * 0.32, s * 0.22), 5.0, 5.0);
        }},
        {QStringLiteral("component"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(kSilver);
            p.drawRect(QRectF(s * 0.16, s * 0.50, s * 0.30, s * 0.30));
            p.drawRect(QRectF(s * 0.48, s * 0.50, s * 0.30, s * 0.30));
            p.setBrush(kBlueBright);
            p.drawRect(QRectF(s * 0.24, s * 0.22, s * 0.30, s * 0.30));
            drawPlusBadge(p, s * 0.72, s * 0.28, s * 0.14);
        }},
        {QStringLiteral("mirror"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(kSilver);
            p.drawRect(QRectF(s * 0.16, s * 0.46, s * 0.30, s * 0.34));
            p.setBrush(kBlueBright);
            p.drawRect(QRectF(s * 0.56, s * 0.20, s * 0.30, s * 0.34));
            p.setPen(QPen(QColor(0xd9, 0x5c, 0x5c), 1.6));
            p.drawLine(QPointF(s * 0.50, s * 0.14), QPointF(s * 0.50, s * 0.86));
        }},
        {QStringLiteral("configure"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(QColor(0x63, 0x67, 0x70));
            p.drawRoundedRect(QRectF(s * 0.16, s * 0.28, s * 0.56, s * 0.54), 2.0, 2.0);
            drawUpBadge(p, s * 0.72, s * 0.28, s * 0.19);
        }},
        {QStringLiteral("config_table"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(QColor(0x63, 0x67, 0x70));
            p.drawRoundedRect(QRectF(s * 0.16, s * 0.26, s * 0.58, s * 0.56), 1.5, 1.5);
            p.setPen(QPen(kDark, 1.0));
            p.drawLine(QPointF(s * 0.18, s * 0.46), QPointF(s * 0.72, s * 0.46));
            p.drawLine(QPointF(s * 0.18, s * 0.64), QPointF(s * 0.72, s * 0.64));
            p.drawLine(QPointF(s * 0.38, s * 0.28), QPointF(s * 0.38, s * 0.80));
            drawUpBadge(p, s * 0.72, s * 0.28, s * 0.19);
        }},
        {QStringLiteral("rules"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(QColor(0x62, 0x68, 0x72));
            p.drawRoundedRect(QRectF(s * 0.16, s * 0.28, s * 0.60, s * 0.54), 3.0, 3.0);
            p.setBrush(kPurple);
            p.drawRoundedRect(QRectF(s * 0.44, s * 0.56, s * 0.28, s * 0.18), 2.0, 2.0);
            drawUpBadge(p, s * 0.72, s * 0.28, s * 0.19);
        }},
        {QStringLiteral("offset_plane"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.8));
            p.setBrush(kGreen);
            p.drawPolygon(QPolygonF({QPointF(s * 0.22, s * 0.22), QPointF(s * 0.48, s * 0.14),
                                     QPointF(s * 0.48, s * 0.80), QPointF(s * 0.22, s * 0.88)}));
            p.setBrush(kOrange);
            p.drawPolygon(QPolygonF({QPointF(s * 0.54, s * 0.24), QPointF(s * 0.78, s * 0.16),
                                     QPointF(s * 0.78, s * 0.76), QPointF(s * 0.54, s * 0.84)}));
        }},
        {QStringLiteral("measure"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kSilverDim, 1.3, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(QPointF(s * 0.16, s * 0.28), QPointF(s * 0.84, s * 0.28));
            p.drawLine(QPointF(s * 0.16, s * 0.18), QPointF(s * 0.16, s * 0.38));
            p.drawLine(QPointF(s * 0.84, s * 0.18), QPointF(s * 0.84, s * 0.38));
            p.setPen(QPen(kDark, 0.7));
            p.setBrush(kAmber);
            p.drawRoundedRect(QRectF(s * 0.14, s * 0.54, s * 0.72, s * 0.22), 1.0, 1.0);
            p.setPen(QPen(kDark, 1.0));
            for (int i = 1; i <= 5; ++i) {
                const qreal x = s * (0.14 + i * 0.12);
                p.drawLine(QPointF(x, s * 0.54), QPointF(x, s * (i % 2 == 0 ? 0.68 : 0.63)));
            }
        }},
        {QStringLiteral("section"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kSilverDim, 1.0));
            p.setBrush(QColor(0x56, 0x5c, 0x66));
            p.drawRect(QRectF(s * 0.48, s * 0.20, s * 0.34, s * 0.60));
            p.setPen(QPen(kBlueBright, 1.3));
            p.setBrush(Qt::NoBrush);
            p.drawRect(QRectF(s * 0.18, s * 0.20, s * 0.28, s * 0.60));
            p.setPen(QPen(kSilver, 1.4));
            p.drawLine(QPointF(s * 0.46, s * 0.14), QPointF(s * 0.46, s * 0.86));
        }},
        {QStringLiteral("canvas"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kBlueDeep, 1.0));
            p.setBrush(kBlueDeep);
            p.drawRoundedRect(QRectF(s * 0.14, s * 0.20, s * 0.72, s * 0.62), 2.0, 2.0);
            p.setPen(Qt::NoPen);
            p.setBrush(kBlueBright);
            p.drawPolygon(QPolygonF({QPointF(s * 0.18, s * 0.76), QPointF(s * 0.38, s * 0.48),
                                     QPointF(s * 0.56, s * 0.68), QPointF(s * 0.70, s * 0.56),
                                     QPointF(s * 0.82, s * 0.76)}));
            p.setBrush(kAmber);
            p.drawEllipse(QPointF(s * 0.66, s * 0.36), s * 0.08, s * 0.08);
        }},
        {QStringLiteral("insert_mesh"), [](QPainter &p, qreal s) {
            p.setPen(QPen(QColor(0x9b, 0x80, 0x45), 0.9));
            p.setBrush(QColor(0xdc, 0xc3, 0x7e));
            p.drawEllipse(QPointF(s * 0.54, s * 0.54), s * 0.32, s * 0.32);
            p.drawLine(QPointF(s * 0.26, s * 0.44), QPointF(s * 0.82, s * 0.44));
            p.drawLine(QPointF(s * 0.26, s * 0.64), QPointF(s * 0.82, s * 0.64));
            p.drawLine(QPointF(s * 0.54, s * 0.22), QPointF(s * 0.54, s * 0.86));
            p.setPen(QPen(kBlueBright, 2.0, Qt::SolidLine, Qt::RoundCap));
            p.drawLine(QPointF(s * 0.14, s * 0.26), QPointF(s * 0.44, s * 0.26));
            p.drawPolygon(QPolygonF({QPointF(s * 0.50, s * 0.26), QPointF(s * 0.36, s * 0.16), QPointF(s * 0.36, s * 0.36)}));
        }},
        {QStringLiteral("select"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kGreen, 1.3, Qt::DashLine));
            p.setBrush(Qt::NoBrush);
            p.drawRect(QRectF(s * 0.18, s * 0.18, s * 0.52, s * 0.48));
            QPainterPath cursor;
            cursor.moveTo(s * 0.54, s * 0.44);
            cursor.lineTo(s * 0.54, s * 0.86);
            cursor.lineTo(s * 0.65, s * 0.74);
            cursor.lineTo(s * 0.74, s * 0.90);
            cursor.lineTo(s * 0.81, s * 0.86);
            cursor.lineTo(s * 0.72, s * 0.71);
            cursor.lineTo(s * 0.86, s * 0.70);
            cursor.closeSubpath();
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(Qt::white);
            p.drawPath(cursor);
        }},
        {QStringLiteral("generic_tool"), [](QPainter &p, qreal s) {
            p.setPen(QPen(kDark, 0.9));
            p.setBrush(kBlue);
            p.drawRoundedRect(QRectF(s * 0.22, s * 0.22, s * 0.56, s * 0.56), 3.0, 3.0);
        }}
    };
    return map;
}

} // namespace

QIcon iconFor(const QString &key)
{
    static QHash<QString, QIcon> cache;
    if (cache.contains(key)) {
        return cache.value(key);
    }
    const auto &map = registry();
    const DrawFn fn = map.contains(key) ? map.value(key) : map.value(QStringLiteral("generic_tool"));
    const QIcon icon = makeRibbonIcon(fn);
    cache.insert(key, icon);
    return icon;
}

} // namespace ncad::ribbon_icons
