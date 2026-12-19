#include "ui/viewport/ViewCubeWidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QTimer>
#include <QtMath>
#include <algorithm>
#include <array>

namespace ncad {

namespace {

struct Vec3D {
    double x;
    double y;
    double z;
};

struct FaceDef {
    int id;
    const char *label;
    ViewPreset preset;
    std::array<Vec3D, 4> corners;
    Vec3D normal;
};

constexpr std::array<FaceDef, 6> kFaces = {{
    {0, "FRONT",  ViewPreset::Front,  {{{-1, -1, -1}, { 1, -1, -1}, { 1, -1,  1}, {-1, -1,  1}}}, { 0, -1,  0}},
    {1, "BACK",   ViewPreset::Rear,   {{{ 1,  1, -1}, {-1,  1, -1}, {-1,  1,  1}, { 1,  1,  1}}}, { 0,  1,  0}},
    {2, "RIGHT",  ViewPreset::Right,  {{{ 1, -1, -1}, { 1,  1, -1}, { 1,  1,  1}, { 1, -1,  1}}}, { 1,  0,  0}},
    {3, "LEFT",   ViewPreset::Left,   {{{-1,  1, -1}, {-1, -1, -1}, {-1, -1,  1}, {-1,  1,  1}}}, {-1,  0,  0}},
    {4, "TOP",    ViewPreset::Top,    {{{-1, -1,  1}, { 1, -1,  1}, { 1,  1,  1}, {-1,  1,  1}}}, { 0,  0,  1}},
    {5, "BOTTOM", ViewPreset::Bottom, {{{-1,  1, -1}, { 1,  1, -1}, { 1, -1, -1}, {-1, -1, -1}}}, { 0,  0, -1}},
}};

double normalizeAngle(double deg)
{
    while (deg > 180.0) deg -= 360.0;
    while (deg < -180.0) deg += 360.0;
    return deg;
}

} // namespace

ViewCubeWidget::ViewCubeWidget(QWidget *parent)
    : QWidget(parent)
    , m_animTimer(new QTimer(this))
{
    setFixedSize(128, 124);
    setMouseTracking(true);
    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setAttribute(Qt::WA_NoSystemBackground, true);
    setToolTip(QStringLiteral("Click a face or drag to orbit · House for Iso"));

    m_animTimer->setInterval(16);
    connect(m_animTimer, &QTimer::timeout, this, &ViewCubeWidget::tickAnimation);
}

void ViewCubeWidget::setViewPreset(ViewPreset preset, bool animate)
{
    targetAnglesFor(preset, m_targetYawDeg, m_targetPitchDeg);
    if (!animate) {
        m_yawDeg = m_targetYawDeg;
        m_pitchDeg = m_targetPitchDeg;
        m_animTimer->stop();
        update();
        return;
    }
    if (!m_animTimer->isActive()) {
        m_animTimer->start();
    }
}

void ViewCubeWidget::targetAnglesFor(ViewPreset preset, double &yawDeg, double &pitchDeg) const
{
    switch (preset) {
    case ViewPreset::Front:
        yawDeg = 0.0;
        pitchDeg = 0.0;
        break;
    case ViewPreset::Rear:
        yawDeg = 180.0;
        pitchDeg = 0.0;
        break;
    case ViewPreset::Top:
        yawDeg = 0.0;
        pitchDeg = 90.0;
        break;
    case ViewPreset::Bottom:
        yawDeg = 0.0;
        pitchDeg = -90.0;
        break;
    case ViewPreset::Right:
        yawDeg = -90.0;
        pitchDeg = 0.0;
        break;
    case ViewPreset::Left:
        yawDeg = 90.0;
        pitchDeg = 0.0;
        break;
    case ViewPreset::Iso:
        yawDeg = -40.0;
        pitchDeg = 28.0;
        break;
    }
}

QPointF ViewCubeWidget::projectPoint(double x, double y, double z,
                                     const QPointF &center, double scale,
                                     double &outDepth) const
{
    // Z-up CAD frame: Front faces -Y, Right faces +X, Top faces +Z.
    const double yaw = qDegreesToRadians(m_yawDeg);
    const double pitch = qDegreesToRadians(m_pitchDeg);

    // Rotate around Z (yaw)
    const double x1 = x * qCos(yaw) - y * qSin(yaw);
    const double y1 = x * qSin(yaw) + y * qCos(yaw);
    const double z1 = z;

    // Positive pitch looks DOWN from above +Z onto the XY plane (so Iso shows TOP, FRONT, RIGHT).
    const double sy = y1 * qCos(pitch) - z1 * qSin(pitch);
    const double sz = y1 * qSin(pitch) + z1 * qCos(pitch);

    outDepth = -sy; // larger = closer to camera
    return QPointF(center.x() + x1 * scale, center.y() - sz * scale);
}

QVector<ViewCubeWidget::ProjectedFace> ViewCubeWidget::buildProjectedFaces(const QPointF &center, double scale) const
{
    QVector<ProjectedFace> result;
    result.reserve(6);

    for (const auto &def : kFaces) {
        const double yaw = qDegreesToRadians(m_yawDeg);
        const double pitch = qDegreesToRadians(m_pitchDeg);

        const double ny1 = def.normal.x * qSin(yaw) + def.normal.y * qCos(yaw);
        const double nz1 = def.normal.z;
        const double nsy = ny1 * qCos(pitch) - nz1 * qSin(pitch);
        const double facing = -nsy;

        if (facing <= 0.04) {
            continue;
        }

        ProjectedFace pf;
        pf.id = def.id;
        pf.label = QString::fromLatin1(def.label);
        pf.preset = def.preset;
        pf.normalZ = facing;

        double depthSum = 0.0;
        QPointF cSum(0.0, 0.0);
        for (const auto &v : def.corners) {
            double d = 0.0;
            const QPointF pt = projectPoint(v.x, v.y, v.z, center, scale, d);
            pf.poly << pt;
            depthSum += d;
            cSum += pt;
        }
        pf.depth = depthSum * 0.25;
        pf.center = cSum * 0.25;

        // Inner recessed square bezel like Fusion's ViewCube
        for (const QPointF &pt : pf.poly) {
            pf.innerPoly << (pf.center + (pt - pf.center) * 0.68);
        }
        result.append(pf);
    }

    std::sort(result.begin(), result.end(), [](const ProjectedFace &a, const ProjectedFace &b) {
        return a.depth < b.depth;
    });
    return result;
}

void ViewCubeWidget::paintEvent(QPaintEvent * /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QPointF cubeCenter(width() * 0.60, height() * 0.44);
    const double cubeRadius = 23.0;

    // Draw clean X/Y/Z axis triad anchored cleanly OUTSIDE the cube bottom-left corner
    drawAxisTriad(p, cubeCenter, cubeRadius);

    // Draw painter-sorted visible cube faces
    const QVector<ProjectedFace> faces = buildProjectedFaces(cubeCenter, cubeRadius);
    for (const auto &face : faces) {
        const bool hovered = (face.id == m_hoveredFaceId);

        // Subtle Fusion-style metallic slate shading based on camera facing
        const int baseLum = qBound(106, qRound(110 + face.normalZ * 42), 160);
        QColor fill = hovered
            ? QColor(0x6e, 0x99, 0xc2, 238)
            : QColor(baseLum, baseLum + 5, baseLum + 12, 238);
        QColor innerFill = hovered
            ? QColor(0x7d, 0xaa, 0xd4, 230)
            : QColor(baseLum - 10, baseLum - 6, baseLum + 1, 225);

        p.setPen(QPen(hovered ? QColor(0xb8, 0xd8, 0xf6) : QColor(0x4b, 0x52, 0x60), 1.15, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(fill);
        p.drawPolygon(face.poly);

        p.setPen(Qt::NoPen);
        p.setBrush(innerFill);
        p.drawPolygon(face.innerPoly);

        // Draw crisp centered face label when sufficiently facing the viewer
        if (face.normalZ > 0.24) {
            p.setPen(hovered ? QColor(0xff, 0xff, 0xff) : QColor(0x3a, 0x40, 0x4b));
            QFont f(QStringLiteral("Segoe UI"), face.normalZ > 0.72 ? 8 : 7, QFont::DemiBold);
            p.setFont(f);
            p.drawText(QRectF(face.center.x() - 24, face.center.y() - 9, 48, 18),
                       Qt::AlignCenter, face.label);
        }
    }

    drawHomeButton(p);
}

void ViewCubeWidget::drawAxisTriad(QPainter &painter, const QPointF &cubeCenter, double cubeRadius) const
{
    // Anchor at the lower-left outer corner of the cube so axis lines & letters
    // ALWAYS extend outward clearly without ever overlapping behind a face.
    const QPointF origin(cubeCenter.x() - cubeRadius - 23.0, cubeCenter.y() + cubeRadius + 16.0);
    const double axisLen = 21.0;

    auto drawAxis = [&](double vx, double vy, double vz, const QColor &color, const QString &label) {
        double d = 0.0;
        const QPointF tip = projectPoint(vx, vy, vz, QPointF(0.0, 0.0), axisLen, d);
        if (QLineF(QPointF(0.0, 0.0), tip).length() < 3.0) {
            return;
        }
        const QPointF end = origin + tip;
        painter.setPen(QPen(color, 1.75, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(origin, end);

        const QPointF dir = tip / QLineF(QPointF(0.0, 0.0), tip).length();
        const QPointF textCenter = end + dir * 9.0;
        painter.setFont(QFont(QStringLiteral("Segoe UI"), 8, QFont::Bold));
        painter.setPen(color.lighter(118));
        painter.drawText(QRectF(textCenter.x() - 7, textCenter.y() - 7, 14, 14),
                         Qt::AlignCenter, label);
    };

    drawAxis(1, 0, 0, QColor(0xd9, 0x4c, 0x4c), QStringLiteral("X"));
    drawAxis(0, 1, 0, QColor(0x52, 0xc2, 0x67), QStringLiteral("Y"));
    drawAxis(0, 0, 1, QColor(0x4b, 0x89, 0xeb), QStringLiteral("Z"));

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0xdf, 0xe3, 0xeb));
    painter.drawEllipse(origin, 2.0, 2.0);
}

void ViewCubeWidget::drawHomeButton(QPainter &painter) const
{
    const QRectF r = homeButtonRect();
    if (m_homeHovered) {
        painter.setPen(QPen(QColor(0x6b, 0x74, 0x86), 1.0));
        painter.setBrush(QColor(0x3a, 0x41, 0x4e, 220));
        painter.drawRoundedRect(r, 3.0, 3.0);
    }

    const QColor iconColor = m_homeHovered ? QColor(0xff, 0xff, 0xff) : QColor(0xb4, 0xba, 0xc6);
    QPainterPath roof;
    const qreal cx = r.center().x();
    const qreal cy = r.center().y();
    roof.moveTo(cx, cy - 5.5);
    roof.lineTo(cx + 6.0, cy - 0.5);
    roof.lineTo(cx + 4.3, cy - 0.5);
    roof.lineTo(cx + 4.3, cy + 5.0);
    roof.lineTo(cx + 1.4, cy + 5.0);
    roof.lineTo(cx + 1.4, cy + 1.6);
    roof.lineTo(cx - 1.4, cy + 1.6);
    roof.lineTo(cx - 1.4, cy + 5.0);
    roof.lineTo(cx - 4.3, cy + 5.0);
    roof.lineTo(cx - 4.3, cy - 0.5);
    roof.lineTo(cx - 6.0, cy - 0.5);
    roof.closeSubpath();

    painter.setPen(Qt::NoPen);
    painter.setBrush(iconColor);
    painter.drawPath(roof);
}

QRectF ViewCubeWidget::homeButtonRect() const
{
    return QRectF(14.0, 10.0, 20.0, 20.0);
}

void ViewCubeWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        const QPoint delta = event->pos() - m_lastMousePos;
        if (delta.manhattanLength() > 2) {
            m_dragMoved = true;
        }
        m_lastMousePos = event->pos();
        m_animTimer->stop();
        m_yawDeg = normalizeAngle(m_yawDeg + delta.x() * 0.9);
        m_pitchDeg = qBound(-89.0, m_pitchDeg + delta.y() * 0.9, 89.0);
        update();
        return;
    }

    const bool homeHit = homeButtonRect().contains(event->position());
    int faceHit = -1;
    if (!homeHit) {
        const QPointF cubeCenter(width() * 0.60, height() * 0.44);
        const auto faces = buildProjectedFaces(cubeCenter, 23.0);
        for (int i = faces.size() - 1; i >= 0; --i) {
            if (faces[i].poly.containsPoint(event->position(), Qt::OddEvenFill)) {
                faceHit = faces[i].id;
                break;
            }
        }
    }

    if (homeHit != m_homeHovered || faceHit != m_hoveredFaceId) {
        m_homeHovered = homeHit;
        m_hoveredFaceId = faceHit;
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void ViewCubeWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragMoved = false;
        m_lastMousePos = event->pos();
    }
    QWidget::mousePressEvent(event);
}

void ViewCubeWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_dragging) {
        m_dragging = false;
        if (!m_dragMoved) {
            if (homeButtonRect().contains(event->position())) {
                setViewPreset(ViewPreset::Iso, true);
                emit viewPresetSelected(ViewPreset::Iso);
            } else {
                const QPointF cubeCenter(width() * 0.60, height() * 0.44);
                const auto faces = buildProjectedFaces(cubeCenter, 23.0);
                for (int i = faces.size() - 1; i >= 0; --i) {
                    if (faces[i].poly.containsPoint(event->position(), Qt::OddEvenFill)) {
                        setViewPreset(faces[i].preset, true);
                        emit viewPresetSelected(faces[i].preset);
                        break;
                    }
                }
            }
        }
    }
    QWidget::mouseReleaseEvent(event);
}

void ViewCubeWidget::leaveEvent(QEvent *event)
{
    m_hoveredFaceId = -1;
    m_homeHovered = false;
    update();
    QWidget::leaveEvent(event);
}

void ViewCubeWidget::tickAnimation()
{
    const double dy = normalizeAngle(m_targetYawDeg - m_yawDeg);
    const double dp = m_targetPitchDeg - m_pitchDeg;

    if (qAbs(dy) < 0.35 && qAbs(dp) < 0.35) {
        m_yawDeg = m_targetYawDeg;
        m_pitchDeg = m_targetPitchDeg;
        m_animTimer->stop();
    } else {
        m_yawDeg = normalizeAngle(m_yawDeg + dy * 0.24);
        m_pitchDeg += dp * 0.24;
    }
    update();
}

} // namespace ncad
