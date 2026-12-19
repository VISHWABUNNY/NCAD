#pragma once

#include "core/Types.h"

#include <QPixmap>
#include <QWidget>

namespace ncad {

// Lightweight frontend-only canvas placed behind viewport overlay controls.
// Renders a subtle CAD grid, construction plane hints, and corner axis triad
// so the UI feels alive before a real 3D renderer (OpenGL/Vulkan/OCCT) is
// attached inside viewportHost.
class ViewportCanvasWidget final : public QWidget {
    Q_OBJECT
public:
    explicit ViewportCanvasWidget(QWidget *parent = nullptr);

    void setViewPreset(ViewPreset preset);
    void setPlaneVisibility(const PlaneVisibility &planes);
    void setActiveToolLabel(const QString &label);

signals:
    void cursorPositionChanged(const ncad::Vec3 &coords);
    void contextMenuRequested(const QPoint &globalPos);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    void drawBackground(QPainter &painter) const;
    void drawGrid(QPainter &painter) const;
    void drawConstructionPlanes(QPainter &painter) const;
    void drawPlaceholderBadge(QPainter &painter) const;

    ViewPreset m_preset = ViewPreset::Iso;
    PlaneVisibility m_planes;
    QString m_activeToolLabel = QStringLiteral("Select");
    QPixmap m_logoWatermark;
};

} // namespace ncad
