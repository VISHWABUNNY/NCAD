#pragma once

#include "core/Types.h"
#include <QWidget>
#include <memory>

namespace ncad {
struct CadBody;
class ViewportCanvasWidget final : public QWidget {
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
    QPaintEngine *paintEngine() const override { return nullptr; }
signals:
    void cursorPositionChanged(const ncad::Vec3 &coords);
    void contextMenuRequested(const QPoint &globalPos, ncad::ContextTarget target, const QString &name);
    void bodyPicked(const QString &name);
    void viewportError(const QString &message);
protected:
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void leaveEvent(QEvent *event) override;
private:
    struct Viewer;
    std::unique_ptr<Viewer> m_viewer;
    void initialize();
    void rebuildBodies(bool fit);
    void rebuildPlanes();
    void flush();
    void syncSelection();
};

} // namespace ncad
