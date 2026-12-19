#pragma once

#include "core/Types.h"

#include <QPointF>
#include <QPolygonF>
#include <QVector>
#include <QWidget>

class QTimer;

namespace ncad {

// Interactive 3D-projected Fusion-style ViewCube for the top-right corner of
// viewportHost. Supports smooth animated preset transitions (Front, Top, Right,
// Iso), hover face highlighting, click-to-align, drag-to-orbit preview, a Home
// reset button, and a cleanly positioned X/Y/Z triad that never collides with
// the cube faces.
class ViewCubeWidget final : public QWidget {
    Q_OBJECT
public:
    explicit ViewCubeWidget(QWidget *parent = nullptr);

    void setViewPreset(ViewPreset preset, bool animate = true);

signals:
    void viewPresetSelected(ncad::ViewPreset preset);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    struct ProjectedFace {
        int id = 0;
        QString label;
        ViewPreset preset = ViewPreset::Iso;
        QPolygonF poly;
        QPolygonF innerPoly;
        qreal depth = 0.0;
        qreal normalZ = 0.0;
        QPointF center;
    };

    void targetAnglesFor(ViewPreset preset, double &yawDeg, double &pitchDeg) const;
    QPointF projectPoint(double x, double y, double z, const QPointF &center, double scale, double &outDepth) const;
    QVector<ProjectedFace> buildProjectedFaces(const QPointF &center, double scale) const;
    void drawAxisTriad(QPainter &painter, const QPointF &cubeCenter, double cubeRadius) const;
    void drawHomeButton(QPainter &painter) const;
    QRectF homeButtonRect() const;
    void tickAnimation();

    double m_yawDeg = -40.0;
    double m_pitchDeg = 28.0;
    double m_targetYawDeg = -40.0;
    double m_targetPitchDeg = 28.0;

    int m_hoveredFaceId = -1;
    bool m_homeHovered = false;
    bool m_dragging = false;
    bool m_dragMoved = false;
    QPoint m_lastMousePos;
    QTimer *m_animTimer = nullptr;
};

} // namespace ncad
