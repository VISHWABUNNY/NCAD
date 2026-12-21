#include "ui/ViewportCanvasWidget.h"
#include "backend/occt/OcctBackend.h"
#include "backend/occt/CadExchange.h"

#include <AIS_InteractiveContext.hxx>
#include <AIS_Shape.hxx>
#include <AIS_ViewController.hxx>
#include <AIS_ViewCube.hxx>
#include <Aspect_DisplayConnection.hxx>
#include <Aspect_NeutralWindow.hxx>
#include <Aspect_ScrollDelta.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <Graphic3d_Camera.hxx>
#include <Graphic3d_TransformPers.hxx>
#include <OpenGl_GraphicDriver.hxx>
#include <V3d_Viewer.hxx>
#include <V3d_View.hxx>
#include <Quantity_Color.hxx>
#include <Standard_Failure.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS_Face.hxx>
#include <Prs3d_Drawer.hxx>
#include <AIS_DisplayMode.hxx>
#include <gp_Pln.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <QGuiApplication>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QShowEvent>
#include <QTimer>
#include <QWheelEvent>
#include <cmath>
#include <exception>

namespace ncad {
namespace {

Aspect_VKeyMouse buttons(Qt::MouseButtons b)
{
    Aspect_VKeyMouse result = Aspect_VKeyMouse_NONE;
    if(b.testFlag(Qt::LeftButton)) result |= Aspect_VKeyMouse_LeftButton;
    if(b.testFlag(Qt::MiddleButton)) result |= Aspect_VKeyMouse_MiddleButton;
    if(b.testFlag(Qt::RightButton)) result |= Aspect_VKeyMouse_RightButton;
    return result;
}
Aspect_VKeyFlags modifiers(Qt::KeyboardModifiers m)
{
    Aspect_VKeyFlags result = Aspect_VKeyFlags_NONE;
    if(m.testFlag(Qt::ShiftModifier)) result |= Aspect_VKeyFlags_SHIFT;
    if(m.testFlag(Qt::ControlModifier)) result |= Aspect_VKeyFlags_CTRL;
    if(m.testFlag(Qt::AltModifier)) result |= Aspect_VKeyFlags_ALT;
    return result;
}
Quantity_Color rgb(double r,double g,double b) { return Quantity_Color(r,g,b,Quantity_TOC_sRGB); }
V3d_TypeOfOrientation orientation(ViewPreset preset)
{
    switch(preset) {
    case ViewPreset::Front:return V3d_Yneg;
    case ViewPreset::Rear:return V3d_Ypos;
    case ViewPreset::Left:return V3d_Xneg;
    case ViewPreset::Right:return V3d_Xpos;
    case ViewPreset::Top:return V3d_Zpos;
    case ViewPreset::Bottom:return V3d_Zneg;
    case ViewPreset::Iso:return V3d_XposYnegZpos;
    }
    return V3d_XposYnegZpos;
}

} // namespace

struct ViewportCanvasWidget::Viewer {
    Handle(Aspect_DisplayConnection) display;
    Handle(OpenGl_GraphicDriver) driver;
    Handle(V3d_Viewer) viewer;
    Handle(V3d_View) view;
    Handle(Aspect_NeutralWindow) window;
    Handle(AIS_InteractiveContext) context;
    Handle(AIS_ViewCube) cube;
    AIS_ViewController controller;
    QVector<CadBody> bodies;
    QVector<QPair<QString, Handle(AIS_Shape)>> objects;
    QVector<Handle(AIS_Shape)> planes;
    PlaneVisibility planeState;
    QString selected;
    QString tool = QStringLiteral("select");
    ViewPreset preset = ViewPreset::Iso;
    DisplayStyle style = DisplayStyle::ShadedWithEdges;
    ProjectionMode projection = ProjectionMode::Orthographic;
    QPointF rightPress;
    QPoint last;
    bool rightDown=false;
    bool rightMoved=false;
    bool manualDrag=false;
    bool failed=false;
    bool fitPending=true;
};

ViewportCanvasWidget::ViewportCanvasWidget(QWidget *parent):QWidget(parent),m_viewer(std::make_unique<Viewer>())
{
    setAttribute(Qt::WA_NativeWindow);
    setAttribute(Qt::WA_PaintOnScreen);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
}
ViewportCanvasWidget::~ViewportCanvasWidget()
{
    if(!m_viewer->context.IsNull()) m_viewer->context->RemoveAll(false);
    if(!m_viewer->view.IsNull()) m_viewer->view->Remove();
}
void ViewportCanvasWidget::initialize()
{
    auto &v=*m_viewer;
    if(!v.view.IsNull() || v.failed) return;
    try {
#if defined(Q_OS_LINUX)
        if(QGuiApplication::platformName()!=QStringLiteral("xcb"))
            throw Standard_Failure("OCCT native viewer requires the Qt xcb platform on Linux.");
#endif
        v.display=new Aspect_DisplayConnection();
        v.driver=new OpenGl_GraphicDriver(v.display);
        v.viewer=new V3d_Viewer(v.driver);
        v.viewer->SetDefaultLights(); v.viewer->SetLightOn();
        v.context=new AIS_InteractiveContext(v.viewer);
        v.view=v.viewer->CreateView();
        v.window=new Aspect_NeutralWindow();
        v.window->SetNativeHandle((Aspect_Drawable)winId());
        v.window->SetSize(qMax(1,qRound(width()*devicePixelRatioF())),qMax(1,qRound(height()*devicePixelRatioF())));
        v.view->SetWindow(v.window);
        if(!v.window->IsMapped()) v.window->Map();
        v.view->SetBackgroundColor(rgb(0.075,0.078,0.086));
        v.view->SetProj(orientation(v.preset));
        v.view->Camera()->SetProjectionType(v.projection==ProjectionMode::Perspective
                                           ? Graphic3d_Camera::Projection_Perspective : Graphic3d_Camera::Projection_Orthographic);
        v.viewer->SetRectangularGridValues(0,0,10,10,0);
        v.viewer->SetRectangularGridGraphicValues(1000,1000,0);
        v.viewer->ActivateGrid(Aspect_GT_Rectangular,Aspect_GDM_Lines);
        // The cube is part of the real OCCT scene, not a QPainter approximation.
        v.cube=new AIS_ViewCube();
        const double dpi=devicePixelRatioF();
        v.cube->SetSize(64*dpi);
        v.cube->SetDrawAxes(true);
        v.cube->SetBoxColor(rgb(0.57,0.60,0.64));
        v.cube->SetTextColor(rgb(0.17,0.20,0.25));
        v.cube->SetFontHeight(10*dpi);
        v.cube->SetYup(false);
        v.cube->SetBoxSideLabel(V3d_Zpos,"TOP");
        v.cube->SetBoxSideLabel(V3d_Zneg,"BOTTOM");
        v.cube->SetBoxSideLabel(V3d_Yneg,"FRONT");
        v.cube->SetBoxSideLabel(V3d_Ypos,"REAR");
        v.cube->SetBoxSideLabel(V3d_Xpos,"RIGHT");
        v.cube->SetBoxSideLabel(V3d_Xneg,"LEFT");
        v.cube->SetTransformPersistence(new Graphic3d_TransformPers(
            Graphic3d_TMF_TriedronPers,Aspect_TOTP_RIGHT_UPPER,Graphic3d_Vec2i(qRound(78*dpi),qRound(78*dpi))));
        v.cube->SetViewAnimation(v.controller.ViewAnimation());
        v.cube->SetFixedAnimationLoop(true);
        v.context->Display(v.cube,false);
        rebuildBodies(v.fitPending); rebuildPlanes();
        v.fitPending=false; v.view->MustBeResized(); v.view->Redraw();
    } catch(const Standard_Failure &e) {
        v.failed=true;
        if(!v.view.IsNull()) { v.view->Remove(); v.view.Nullify(); }
        emit viewportError(QStringLiteral("OpenCascade viewer initialization failed: %1").arg(QString::fromUtf8(e.GetMessageString())));
    } catch(const std::exception &e) {
        v.failed=true;
        if(!v.view.IsNull()) { v.view->Remove(); v.view.Nullify(); }
        emit viewportError(QStringLiteral("OpenCascade viewer initialization failed: %1").arg(QString::fromUtf8(e.what())));
    }
}
void ViewportCanvasWidget::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    initialize();
    QTimer::singleShot(0, this, &ViewportCanvasWidget::synchronizeWindowSize);
}
void ViewportCanvasWidget::paintEvent(QPaintEvent *) { initialize(); if(!m_viewer->view.IsNull()) flush(); }
void ViewportCanvasWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event); auto &v=*m_viewer;
    if(v.view.IsNull()) return;
    v.window->SetSize(qMax(1,qRound(width()*devicePixelRatioF())),qMax(1,qRound(height()*devicePixelRatioF())));
    v.view->MustBeResized(); v.view->Redraw();
}
void ViewportCanvasWidget::synchronizeWindowSize()
{
    if (!isVisible()) {
        return;
    }

    initialize();
    auto &v = *m_viewer;
    if (v.view.IsNull()) {
        return;
    }

    v.window->SetSize(qMax(1, qRound(width() * devicePixelRatioF())),
                      qMax(1, qRound(height() * devicePixelRatioF())));
    v.view->MustBeResized();
    v.view->Redraw();
}
void ViewportCanvasWidget::flush()
{
    auto &v=*m_viewer; if(v.view.IsNull()) return;
    v.controller.FlushViewEvents(v.context,v.view,true);
    v.view->Redraw();
}
void ViewportCanvasWidget::setViewPreset(ViewPreset preset)
{
    m_viewer->preset=preset;
    if(!m_viewer->view.IsNull()) { m_viewer->view->SetProj(orientation(preset)); m_viewer->view->Redraw(); }
}
void ViewportCanvasWidget::setActiveToolLabel(const QString &label) { m_viewer->tool=label.toLower(); }
void ViewportCanvasWidget::fitAll()
{
    auto &v=*m_viewer; if(v.view.IsNull()) { v.fitPending=true; return; }
    if(!v.objects.isEmpty()) { v.view->FitAll(0.08,false); v.view->ZFitAll(); }
    v.view->Redraw();
}
void ViewportCanvasWidget::setBodies(const QVector<CadBody> &bodies,bool fit)
{
    auto &v=*m_viewer; v.bodies=bodies;
    if(v.view.IsNull()) { v.fitPending=v.fitPending||fit; return; }
    rebuildBodies(fit);
}
void ViewportCanvasWidget::rebuildBodies(bool fit)
{
    auto &v=*m_viewer; if(v.context.IsNull()||v.view.IsNull()) return;
    for(const auto &entry:v.objects) v.context->Remove(entry.second,false);
    v.objects.clear();
    for(const auto &body:v.bodies) {
        if(body.shape.IsNull()||!body.state.visible) continue;
        try {
            Handle(AIS_Shape) object=new AIS_Shape(body.shape);
            object->SetColor(rgb(0.73,0.77,0.82));
            // Pure curves/points have no shaded surface. Use wireframe on them.
            const bool hasFaces=TopExp_Explorer(body.shape,TopAbs_FACE).More();
            object->SetDisplayMode(hasFaces && v.style!=DisplayStyle::Wireframe ? AIS_Shaded : AIS_WireFrame);
            object->Attributes()->SetFaceBoundaryDraw(v.style==DisplayStyle::ShadedWithEdges);
            if(v.style==DisplayStyle::Transparent) object->SetTransparency(0.65);
            v.context->Display(object,false);
            v.objects.append({body.state.name,object});
            if(hasFaces&&!cad::hasMeshOnlyFaces(body.shape)) v.context->Activate(object,AIS_Shape::SelectionMode(TopAbs_FACE),false);
        } catch(const Standard_Failure &e) {
            emit viewportError(QStringLiteral("Cannot display %1: %2").arg(body.state.name,QString::fromUtf8(e.GetMessageString())));
        }
    }
    setSelectedBody(v.selected);
    if(fit) fitAll(); else v.view->Redraw();
}
void ViewportCanvasWidget::setSelectedBody(const QString &name)
{
    auto &v=*m_viewer; v.selected=name;
    if(v.context.IsNull()||v.view.IsNull()) return;
    v.context->ClearSelected(false);
    for(const auto &entry:v.objects) if(entry.first==name) { v.context->SetSelected(entry.second,false); break; }
    v.view->Redraw();
}
void ViewportCanvasWidget::syncSelection()
{
    auto &v=*m_viewer;
    for(v.context->InitSelected();v.context->MoreSelected();v.context->NextSelected()) {
        const auto selected=v.context->SelectedInteractive();
        for(const auto &entry:v.objects) if(selected==entry.second) {
            if(v.selected!=entry.first) { v.selected=entry.first; emit bodyPicked(entry.first); } return;
        }
    }
    if(!v.selected.isEmpty()) { v.selected.clear(); emit bodyPicked(QString()); }
}
void ViewportCanvasWidget::setPlaneVisibility(const PlaneVisibility &planes)
{
    m_viewer->planeState=planes;
    if(!m_viewer->view.IsNull()) rebuildPlanes();
}
void ViewportCanvasWidget::rebuildPlanes()
{
    auto &v=*m_viewer; if(v.view.IsNull()) return;
    for(const auto &plane:v.planes) v.context->Remove(plane,false);
    v.planes.clear();
    auto add=[&](bool visible,const gp_Dir &normal,const Quantity_Color &color) {
        if(!visible)return;
        BRepBuilderAPI_MakeFace face(gp_Pln(gp_Pnt(),normal),-100,100,-100,100);
        if(!face.IsDone()) return;
        Handle(AIS_Shape) plane=new AIS_Shape(face.Face());
        plane->SetColor(color); plane->SetTransparency(0.86); plane->SetDisplayMode(AIS_Shaded);
        v.context->Display(plane,false); v.context->Deactivate(plane); v.planes.append(plane);
    };
    add(v.planeState.xy,gp_Dir(0,0,1),rgb(0.28,0.54,0.83));
    add(v.planeState.yz,gp_Dir(1,0,0),rgb(0.79,0.35,0.32));
    add(v.planeState.xz,gp_Dir(0,1,0),rgb(0.35,0.70,0.42));
    v.view->Redraw();
}
void ViewportCanvasWidget::setDisplayStyle(DisplayStyle style) { m_viewer->style=style; rebuildBodies(false); }
void ViewportCanvasWidget::setProjection(ProjectionMode mode)
{
    m_viewer->projection=mode; if(m_viewer->view.IsNull()) return;
    m_viewer->view->Camera()->SetProjectionType(mode==ProjectionMode::Perspective
        ? Graphic3d_Camera::Projection_Perspective : Graphic3d_Camera::Projection_Orthographic);
    m_viewer->view->Redraw();
}
void ViewportCanvasWidget::mousePressEvent(QMouseEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull()) return;
    setFocus(); const QPoint p=(event->position()*devicePixelRatioF()).toPoint(); v.last=p;
    if(event->button()==Qt::RightButton) { v.rightDown=true;v.rightMoved=false;v.rightPress=event->position(); }
    if(event->button()==Qt::LeftButton&&(v.tool=="pan"||v.tool=="orbit"||v.tool=="zoom")) {
        v.manualDrag=true; if(v.tool=="orbit") v.view->StartRotation(p.x(),p.y());
        event->accept(); return;
    }
    v.controller.UpdateMouseButtons(Graphic3d_Vec2i(p.x(),p.y()),buttons(event->buttons()),modifiers(event->modifiers()),false);
    flush(); event->accept();
}
void ViewportCanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull()) return;
    const QPoint p=(event->position()*devicePixelRatioF()).toPoint();
    if(v.rightDown&&(event->position()-v.rightPress).manhattanLength()>4) v.rightMoved=true;
    if(v.manualDrag) {
        const QPoint d=p-v.last;
        if(v.tool=="pan") v.view->Pan(d.x(),-d.y());
        else if(v.tool=="orbit") v.view->Rotation(p.x(),p.y());
        else if(v.tool=="zoom") v.view->SetZoom(std::exp(-d.y()/160.0),true);
        v.view->Redraw();
    } else {
        v.controller.UpdateMousePosition(Graphic3d_Vec2i(p.x(),p.y()),buttons(event->buttons()),modifiers(event->modifiers()),false);
        flush();
    }
    v.last=p; double x,y,z; v.view->Convert(p.x(),p.y(),x,y,z); emit cursorPositionChanged({x,y,z});
    event->accept();
}
void ViewportCanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull()) return;
    if(v.manualDrag&&event->button()==Qt::LeftButton) { v.manualDrag=false; event->accept(); return; }
    const QPoint p=(event->position()*devicePixelRatioF()).toPoint();
    v.controller.UpdateMouseButtons(Graphic3d_Vec2i(p.x(),p.y()),buttons(event->buttons()),modifiers(event->modifiers()),false);
    flush();
    if(event->button()==Qt::RightButton) {
        const bool click=v.rightDown&&!v.rightMoved;
        v.rightDown=false;
        if(click) {
            v.context->MoveTo(p.x(),p.y(),v.view,false);
            ContextTarget target=ContextTarget::EmptyViewport; QString name;
            if(v.context->HasDetected()) {
                const auto object=v.context->DetectedInteractive();
                for(const auto &entry:v.objects) if(object==entry.second) {
                    target=ContextTarget::Body; name=entry.first;
                    if(v.context->HasDetectedShape() && v.context->DetectedShape().ShapeType()==TopAbs_FACE)
                        target=ContextTarget::Face;
                    emit bodyPicked(name); break;
                }
            }
            emit contextMenuRequested(event->globalPosition().toPoint(),target,name);
        }
    } else if(event->button()==Qt::LeftButton) syncSelection();
    event->accept();
}
void ViewportCanvasWidget::wheelEvent(QWheelEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull()) return;
    const QPoint p=(event->position()*devicePixelRatioF()).toPoint();
    v.controller.UpdateZoom(Aspect_ScrollDelta(Graphic3d_Vec2i(p.x(),p.y()),event->angleDelta().y()/8.0));
    flush(); event->accept();
}
void ViewportCanvasWidget::leaveEvent(QEvent *event) { emit cursorPositionChanged({}); QWidget::leaveEvent(event); }

} // namespace ncad
