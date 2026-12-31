#pragma once

#include "core/Types.h"
#include <QOpenGLWidget>
#include <memory>

namespace ncad {
struct CadBody;
class ViewportCanvasWidget final : public QOpenGLWidget {
    Q_OBJECT
public:
    explicit ViewportCanvasWidget(QWidget *parent = nullptr);
    ~ViewportCanvasWidget() override;
    void setViewPreset(ViewPreset preset);
    void setPlaneVisibility(const PlaneVisibility &planes);
    void setActiveToolLabel(const QString &label);
    void setBodies(const QVector<CadBody> &bodies, bool fit = false);
    void setSelectedBody(const QString &name);
    void synchronizeWindowSize();
    void fitAll();
    void setDisplayStyle(DisplayStyle style);
    void setProjection(ProjectionMode mode);
    void setDrawingMode(bool drawingMode);
    void setViewCubeOffset(int rightLogicalPx, int bottomLogicalPx);
signals:
    void cursorPositionChanged(const ncad::Vec3 &coords);
    void contextMenuRequested(const QPoint &globalPos, ncad::ContextTarget target, const QString &name);
    void bodyPicked(const QString &name);
    void viewportError(const QString &message);
protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int width, int height) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void leaveEvent(QEvent *event) override;
private:
    struct Viewer;
    std::unique_ptr<Viewer> m_viewer;
    void releaseGl();
    void finishPendingInput();
    void rebuildBodies();
    void rebuildPlanes();
    void flush();
    void syncSelection();
};

} // namespace ncad
