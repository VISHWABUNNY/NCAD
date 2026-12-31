#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <OpenGl_Context.hxx>
#include "ui/ViewportCanvasWidget.h"
#include "ui/ViewportGlState.h"
#include "ui/ThemePalette.h"
#include "backend/occt/OcctBackend.h"
#include "backend/occt/CadExchange.h"

#include <AIS_InteractiveContext.hxx>
#include <AIS_Shape.hxx>
#include <AIS_ViewController.hxx>
#include <AIS_ViewCube.hxx>
#include <Aspect_DisplayConnection.hxx>
#include <Aspect_NeutralWindow.hxx>
#include <Aspect_ScrollDelta.hxx>
#include <BRep_Builder.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakePolygon.hxx>
#include <Graphic3d_Camera.hxx>
#include <Graphic3d_TransformPers.hxx>
#include <OpenGl_GraphicDriver.hxx>
#include <OpenGl_FrameBuffer.hxx>
#include <OpenGl_View.hxx>
#include <OpenGl_Window.hxx>
#include <OpenGl_Caps.hxx>
#include <V3d_Viewer.hxx>
#include <V3d_View.hxx>
#include <Quantity_Color.hxx>
#include <Standard_Failure.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS_Compound.hxx>
#include <TopoDS_Face.hxx>
#include <Prs3d_Drawer.hxx>
#include <Prs3d_DatumAspect.hxx>
#include <Prs3d_ShadingAspect.hxx>
#include <Prs3d_TextAspect.hxx>
#include <Prs3d_TypeOfHighlight.hxx>
#include <Aspect_Grid.hxx>
#include <Graphic3d_AspectMarker3d.hxx>
#include <AIS_DisplayMode.hxx>
#include <gp_Pln.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>
#include <QGuiApplication>
#include <QMouseEvent>
#include <QOpenGLContext>
#include <QPair>
#include <QSurfaceFormat>
#include <optional>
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
Quantity_Color viewportTone(double amount)
{
    const QColor color = theme::tone(amount);
    return Quantity_Color(color.redF(), color.greenF(), color.blueF(), Quantity_TOC_sRGB);
}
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

// Qt owns the framebuffer and presents the final image. OCCT must not
// swap a native window buffer or delete the Qt-owned framebuffer attachments.
class QtViewportTarget final : public OpenGl_FrameBuffer
{
public:
    void BindBuffer(const Handle(OpenGl_Context)& gl) override
    {
        OpenGl_FrameBuffer::BindBuffer(gl);
        gl->SetFrameBufferSRGB(true, false);
    }

    void BindDrawBuffer(const Handle(OpenGl_Context)& gl) override
    {
        OpenGl_FrameBuffer::BindDrawBuffer(gl);
        gl->SetFrameBufferSRGB(true, false);
    }
};

class ViewportInput final : public AIS_ViewController
{
public:
    bool needsAnimationFrame() const { return toAskNextFrame(); }
};

class ViewportWindow final : public Aspect_NeutralWindow
{
public:
    double DevicePixelRatio() const override { return pixelRatio; }
    double pixelRatio = 1.0;
};

} // namespace

struct ViewportCanvasWidget::Viewer {
    Handle(Aspect_DisplayConnection) display;
    Handle(OpenGl_GraphicDriver) driver;
    Handle(V3d_Viewer) viewer;
    Handle(V3d_View) view;
    Handle(ViewportWindow) window;
    Handle(OpenGl_Context) gl;
    Handle(OpenGl_FrameBuffer) target;
    Handle(AIS_InteractiveContext) context;
    Handle(AIS_ViewCube) cube;
    ViewportInput controller;
    QVector<CadBody> bodies;
    QVector<QPair<QString, Handle(AIS_Shape)>> objects;
    QVector<Handle(AIS_Shape)> planes;
    Handle(AIS_Shape) drawingSheet;
    PlaneVisibility planeState;
    QString selected;
    QString tool = QStringLiteral("select");
    ViewPreset preset = ViewPreset::Iso;
    DisplayStyle style = DisplayStyle::ShadedWithEdges;
    ProjectionMode projection = ProjectionMode::Orthographic;
    QPointF rightPress;
    QPoint last;
    int cubeRightOffset = 112;
    int cubeBottomOffset = 148;
    bool rightDown=false;
    bool rightMoved=false;
    bool manualDrag=false;
    bool drawingMode=false;
    bool failed=false;
    bool fitPending=true;
    bool bodiesDirty=true;
    bool planesDirty=true;
    bool selectionDirty=true;
    bool pendingSelection=false;
    std::optional<QPair<QPoint, QPoint>> pendingContext;
};

ViewportCanvasWidget::ViewportCanvasWidget(QWidget *parent)
    : QOpenGLWidget(parent), m_viewer(std::make_unique<Viewer>())
{
    // This is a composited widget, not a native child window. Qt can paint
    // regular QWidget overlays above it without leaving stale pixels behind.
    QSurfaceFormat fmt = QSurfaceFormat::defaultFormat();
    fmt.setRenderableType(QSurfaceFormat::OpenGL);
    fmt.setDepthBufferSize(24);
    fmt.setStencilBufferSize(8);
    fmt.setAlphaBufferSize(8);
    fmt.setSamples(0);
    setFormat(fmt);
    setUpdateBehavior(QOpenGLWidget::NoPartialUpdate);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
}
ViewportCanvasWidget::~ViewportCanvasWidget()
{
    if (context())
        disconnect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &ViewportCanvasWidget::releaseGl);
    releaseGl();
}

void ViewportCanvasWidget::releaseGl()
{
    auto &v = *m_viewer;
    const bool hasContext = context() && context()->isValid();
    if (hasContext) makeCurrent();
    v.controller.AbortViewAnimation();
    if (!v.gl.IsNull()) {
        v.gl->SetDefaultFrameBuffer(Handle(OpenGl_FrameBuffer)());
        if (!v.target.IsNull() && hasContext)
            v.target->Release(v.gl.get());
    }
    if (!v.context.IsNull()) v.context->RemoveAll(false);
    if (!v.view.IsNull()) v.view->Remove();
    v.objects.clear();
    v.planes.clear();
    v.drawingSheet.Nullify();
    v.cube.Nullify();
    v.target.Nullify();
    v.context.Nullify();
    v.view.Nullify();
    v.viewer.Nullify();
    v.window.Nullify();
    v.gl.Nullify();
    v.driver.Nullify();
    v.display.Nullify();
    v.pendingSelection = false;
    v.pendingContext.reset();
    v.rightDown = false;
    v.manualDrag = false;
    v.fitPending = true;
    v.bodiesDirty = v.planesDirty = v.selectionDirty = true;
    if (hasContext) doneCurrent();
}

void ViewportCanvasWidget::initializeGL()
{
    auto &v = *m_viewer;
    if (!v.view.IsNull()) return;
    v.failed = false;
    connect(context(), &QOpenGLContext::aboutToBeDestroyed,
            this, &ViewportCanvasWidget::releaseGl, Qt::DirectConnection);
    try {
#if defined(Q_OS_LINUX)
        if (QGuiApplication::platformName() != QStringLiteral("xcb"))
            throw Standard_Failure("OCCT viewer currently requires the Qt xcb platform on Linux.");
        v.display = new Aspect_DisplayConnection();
#endif
        v.driver = new OpenGl_GraphicDriver(v.display, false);
        auto &options = v.driver->ChangeOptions();
        options.buffersNoSwap = true;
        options.buffersOpaqueAlpha = true;
        options.useSystemBuffer = false;
        options.contextCompatible = format().profile() != QSurfaceFormat::CoreProfile;

        Handle(OpenGl_Context) wrappingContext = new OpenGl_Context();
        if (!wrappingContext->Init(!options.contextCompatible))
            throw Standard_Failure("Could not attach OCCT to the Qt OpenGL context.");

        // The drawable belongs to Qt. On Windows OCCT must receive the HWND
        // associated with the current WGL device context, not a new child HWND.
#ifdef _WIN32
        const Aspect_Drawable drawable = (Aspect_Drawable)WindowFromDC(wglGetCurrentDC());
#else
        const Aspect_Drawable drawable = wrappingContext->Window();
#endif
        if (!drawable) throw Standard_Failure("Qt OpenGL drawable is unavailable.");

        v.viewer = new V3d_Viewer(v.driver);
        v.viewer->SetDefaultViewSize(250.0);
        v.viewer->SetDefaultLights();
        v.viewer->SetLightOn();
        v.context=new AIS_InteractiveContext(v.viewer);
        v.context->HighlightStyle(Prs3d_TypeOfHighlight_Dynamic)->SetColor(viewportTone(0.76));
        v.context->HighlightStyle(Prs3d_TypeOfHighlight_LocalDynamic)->SetColor(viewportTone(0.76));
        v.context->HighlightStyle(Prs3d_TypeOfHighlight_Selected)->SetColor(viewportTone(1.0));
        v.context->HighlightStyle(Prs3d_TypeOfHighlight_LocalSelected)->SetColor(viewportTone(1.0));
        v.context->HighlightStyle(Prs3d_TypeOfHighlight_SubIntensity)->SetColor(viewportTone(0.35));
        v.view = v.viewer->CreateView();
        v.view->SetImmediateUpdate(false);
        v.window = new ViewportWindow();
        v.window->SetVirtual(true);
        v.window->SetNativeHandle(drawable);
        v.window->pixelRatio = devicePixelRatioF();
        v.window->SetSize(qMax(1, qRound(width() * devicePixelRatioF())),
                          qMax(1, qRound(height() * devicePixelRatioF())));
        v.view->SetWindow(v.window, wrappingContext->RenderingContext());
        const auto glView = Handle(OpenGl_View)::DownCast(v.view->View());
        if (glView.IsNull() || glView->GlWindow().IsNull())
            throw Standard_Failure("OCCT could not initialize its framebuffer view.");
        v.gl = glView->GlWindow()->GetGlContext();
        if (v.gl.IsNull())
            throw Standard_Failure("OCCT could not access the shared OpenGL context.");
        v.target = new QtViewportTarget();
        makeCurrent(); // QOpenGLWidget owns the current context and framebuffer.
        v.view->SetBackgroundColor(viewportTone(0.0));
        v.view->SetProj(orientation(v.preset));
        v.view->Camera()->SetProjectionType(v.projection==ProjectionMode::Perspective
                                           ? Graphic3d_Camera::Projection_Perspective : Graphic3d_Camera::Projection_Orthographic);
        v.viewer->SetRectangularGridValues(0,0,10,10,0);
        v.viewer->SetRectangularGridGraphicValues(1000,1000,0);
        v.viewer->ActivateGrid(Aspect_GT_Rectangular,Aspect_GDM_Lines);
        v.viewer->Grid()->SetColors(viewportTone(0.24), viewportTone(0.42));
        v.viewer->SetGridEcho(new Graphic3d_AspectMarker3d(Aspect_TOM_STAR, viewportTone(1.0), 3.0));
        // The cube is part of the real OCCT scene, not a QPainter approximation.
        v.cube=new AIS_ViewCube();
        const double dpi=devicePixelRatioF();
        v.cube->SetSize(46*dpi);
        v.cube->SetDrawAxes(true);
        v.cube->SetBoxColor(viewportTone(1.0));
        v.cube->SetTextColor(viewportTone(0.0));
        v.cube->SetInnerColor(viewportTone(0.35));
        v.cube->BoxEdgeStyle()->SetColor(viewportTone(0.38));
        v.cube->BoxCornerStyle()->SetColor(viewportTone(0.38));
        const auto& cubeHover = v.cube->DynamicHilightAttributes();
        if (!cubeHover.IsNull()) {
            cubeHover->SetColor(viewportTone(0.66));
            cubeHover->ShadingAspect()->SetColor(viewportTone(0.66));
        }
        // Keep X/Y/Z labels, but use the same palette as the rest of NCAD.
        const auto& datum = v.cube->Attributes()->DatumAspect();
        if (!datum.IsNull()) {
            for (const auto axis : {Prs3d_DatumParts_XAxis, Prs3d_DatumParts_YAxis, Prs3d_DatumParts_ZAxis}) {
                datum->ShadingAspect(axis)->SetColor(viewportTone(1.0));
                datum->TextAspect(axis)->SetColor(viewportTone(1.0));
            }
        }
        v.cube->SetFontHeight(9.0*dpi);
        v.cube->SetYup(false);
        v.cube->SetBoxSideLabel(V3d_Zpos,"TOP");
        v.cube->SetBoxSideLabel(V3d_Zneg,"BOTTOM");
        v.cube->SetBoxSideLabel(V3d_Yneg,"FRONT");
        v.cube->SetBoxSideLabel(V3d_Ypos,"REAR");
        v.cube->SetBoxSideLabel(V3d_Xpos,"RIGHT");
        v.cube->SetBoxSideLabel(V3d_Xneg,"LEFT");
        v.cube->SetTransformPersistence(new Graphic3d_TransformPers(
            Graphic3d_TMF_TriedronPers,Aspect_TOTP_RIGHT_LOWER,
            Graphic3d_Vec2i(qRound(v.cubeRightOffset*dpi),qRound(v.cubeBottomOffset*dpi))));
        v.cube->SetViewAnimation(v.controller.ViewAnimation());
        v.cube->SetFixedAnimationLoop(false);
        v.context->Display(v.cube, false);
        if (v.drawingMode) {
            v.view->SetProj(V3d_Zpos);
            v.view->Camera()->SetProjectionType(Graphic3d_Camera::Projection_Orthographic);
            v.fitPending = true;
        }
        v.bodiesDirty = v.planesDirty = v.selectionDirty = true;
        v.view->MustBeResized();
    } catch(const Standard_Failure &e) {
        v.failed=true;
        // GL resources are released when Qt tears down this context.
        emit viewportError(QStringLiteral("OpenCascade viewer initialization failed: %1").arg(QString::fromUtf8(e.GetMessageString())));
    } catch(const std::exception &e) {
        v.failed=true;
        // GL resources are released when Qt tears down this context.
        emit viewportError(QStringLiteral("OpenCascade viewer initialization failed: %1").arg(QString::fromUtf8(e.what())));
    }
}
void ViewportCanvasWidget::resizeGL(int, int)
{
    // Qt may allocate a new FBO after every resize. Its real size is read
    // from the bound FBO in paintGL(), never guessed from Windows geometry.
    update();
}

void ViewportCanvasWidget::synchronizeWindowSize()
{
    if (isVisible()) update();
}

void ViewportCanvasWidget::paintGL()
{
    auto &v = *m_viewer;
    viewport_gl::bindTarget(*this);
    if (v.failed || v.view.IsNull() || v.gl.IsNull()) {
        viewport_gl::clearTarget(*this, theme::background());
        return;
    }

    try {
        // Wrap the current Qt FBO each time. It can change on a DPI/size change.
        v.gl->SetDefaultFrameBuffer(Handle(OpenGl_FrameBuffer)());
        if (!v.target->InitWrapper(v.gl))
            throw Standard_Failure("Could not wrap the Qt viewport framebuffer.");

        const auto size = v.target->GetVPSize();
        int oldWidth = 0, oldHeight = 0;
        v.window->Size(oldWidth, oldHeight);
        const double dpi = devicePixelRatioF();
        if (size.x() != oldWidth || size.y() != oldHeight ||
            dpi != v.window->pixelRatio) {
            v.window->pixelRatio = dpi;
            v.window->SetSize(size.x(), size.y());
            v.view->MustBeResized();
            v.cube->SetSize(64 * dpi);
            v.cube->SetFontHeight(10 * dpi);
            v.cube->SetTransformPersistence(new Graphic3d_TransformPers(
                Graphic3d_TMF_TriedronPers, Aspect_TOTP_RIGHT_UPPER,
                Graphic3d_Vec2i(qRound(78 * dpi), qRound(78 * dpi))));
        }
        v.gl->SetDefaultFrameBuffer(v.target);
        // Qt and OCCT share GL state; clear Qt's leftover draw settings.
        viewport_gl::prepareState(*this);

        // Geometry and selection changes may allocate presentation resources.
        // Apply them only now, with the correct Qt-owned target bound.
        if (v.bodiesDirty) {
            v.bodiesDirty = false;
            rebuildBodies();
            v.selectionDirty = true;
        }
        if (v.planesDirty) {
            v.planesDirty = false;
            rebuildPlanes();
        }
        if (v.selectionDirty) {
            v.selectionDirty = false;
            v.context->ClearSelected(false);
            for (const auto &entry : v.objects) {
                if (entry.first == v.selected) {
                    v.context->SetSelected(entry.second, false);
                    break;
                }
            }
        }
        if (v.fitPending) {
            v.fitPending = false;
            if (!v.objects.isEmpty() || (v.drawingMode && !v.drawingSheet.IsNull())) {
                v.view->FitAll(0.08, false);
                v.view->ZFitAll();
            }
        }

        // NoPartialUpdate requires a complete frame, even after a pure
        // overlay repaint. AIS processes the queued input and draws the view.
        v.view->Invalidate();
        v.controller.FlushViewEvents(v.context, v.view, true);
        finishPendingInput();

        // Restore Qt's expected framebuffer and texture upload alignment
        // before control returns to QWidget compositing.
        viewport_gl::restoreState(*this);
        if (v.controller.needsAnimationFrame()) update();
    } catch (const Standard_Failure &e) {
        v.failed = true;
        viewport_gl::restoreState(*this);
        emit viewportError(QStringLiteral("OpenCascade rendering failed: %1")
                           .arg(QString::fromUtf8(e.GetMessageString())));
        update();
    }
}

void ViewportCanvasWidget::flush()
{
    // The event handlers only schedule a frame; all OCCT redraws are
    // performed while Qt's context and FBO are current in paintGL().
    update();
}

void ViewportCanvasWidget::finishPendingInput()
{
    auto &v = *m_viewer;
    if (v.pendingSelection) {
        v.pendingSelection = false;
        syncSelection();
    }

    if (!v.pendingContext) return;
    const auto request = *v.pendingContext;
    v.pendingContext.reset();
    const QPoint pos = request.first;
    v.context->MoveTo(pos.x(), pos.y(), v.view, false);
    ContextTarget target = ContextTarget::EmptyViewport;
    QString name;
    if (v.context->HasDetected()) {
        const auto object = v.context->DetectedInteractive();
        for (const auto &entry : v.objects) {
            if (object != entry.second) continue;
            target = ContextTarget::Body;
            name = entry.first;
            if (v.context->HasDetectedShape() &&
                v.context->DetectedShape().ShapeType() == TopAbs_FACE)
                target = ContextTarget::Face;
            break;
        }
    }
    // QMenu may enter a nested event loop. Never open it during paintGL().
    QTimer::singleShot(0, this, [this, globalPos = request.second, target, name]() {
        if (!name.isEmpty()) emit bodyPicked(name);
        emit contextMenuRequested(globalPos, target, name);
    });
}

void ViewportCanvasWidget::setViewPreset(ViewPreset preset)
{
    m_viewer->preset=preset;
    if(!m_viewer->view.IsNull() && !m_viewer->failed) { m_viewer->view->SetProj(orientation(preset)); update(); }
}
void ViewportCanvasWidget::setActiveToolLabel(const QString &label) { m_viewer->tool=label.toLower(); }
void ViewportCanvasWidget::fitAll()
{
    m_viewer->fitPending = true;
    update();
}
void ViewportCanvasWidget::setBodies(const QVector<CadBody> &bodies, bool fit)
{
    auto &v = *m_viewer;
    v.bodies = bodies;
    v.bodiesDirty = true;
    v.fitPending = v.fitPending || fit;
    update();
}
void ViewportCanvasWidget::rebuildBodies()
{
    auto &v = *m_viewer;
    for(const auto &entry:v.objects) v.context->Remove(entry.second,false);
    v.objects.clear();
    for(const auto &body:v.bodies) {
        if(body.shape.IsNull()||!body.state.visible) continue;
        try {
            Handle(AIS_Shape) object=new AIS_Shape(body.shape);
            object->SetColor(viewportTone(0.75));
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

}
void ViewportCanvasWidget::setSelectedBody(const QString &name)
{
    m_viewer->selected = name;
    m_viewer->selectionDirty = true;
    update();
}
void ViewportCanvasWidget::syncSelection()
{
    auto &v=*m_viewer;
    for(v.context->InitSelected();v.context->MoreSelected();v.context->NextSelected()) {
        const auto selected=v.context->SelectedInteractive();
        for(const auto &entry:v.objects) if(selected==entry.second) {
            if(v.selected!=entry.first) { v.selected=entry.first; const QString name=entry.first; QTimer::singleShot(0, this, [this, name]() { if (m_viewer->selected == name) emit bodyPicked(name); }); } return;
        }
    }
    if(!v.selected.isEmpty()) { v.selected.clear(); QTimer::singleShot(0, this, [this]() { if (m_viewer->selected.isEmpty()) emit bodyPicked(QString()); }); }
}
void ViewportCanvasWidget::setPlaneVisibility(const PlaneVisibility &planes)
{
    m_viewer->planeState = planes;
    m_viewer->planesDirty = true;
    update();
}
void ViewportCanvasWidget::rebuildPlanes()
{
    auto &v=*m_viewer; if(v.view.IsNull() || v.failed) return;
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
    add(v.planeState.xy,gp_Dir(0,0,1),viewportTone(0.58));
    add(v.planeState.yz,gp_Dir(1,0,0),viewportTone(0.80));
    add(v.planeState.xz,gp_Dir(0,1,0),viewportTone(1.0));

    if (!v.drawingSheet.IsNull()) {
        v.context->Remove(v.drawingSheet, false);
        v.drawingSheet.Nullify();
    }
    if (v.drawingMode) {
        // Render an A3 (420 x 297 mm) sheet border, inner margin, and ISO title block.
        BRep_Builder builder;
        TopoDS_Compound sheetCompound;
        builder.MakeCompound(sheetCompound);
        auto addRect = [&](double x0, double y0, double x1, double y1) {
            BRepBuilderAPI_MakePolygon poly(
                gp_Pnt(x0, y0, 0.0), gp_Pnt(x1, y0, 0.0),
                gp_Pnt(x1, y1, 0.0), gp_Pnt(x0, y1, 0.0), true);
            if (poly.IsDone()) builder.Add(sheetCompound, poly.Wire());
        };
        addRect(-210.0, -148.5, 210.0, 148.5);
        addRect(-200.0, -138.5, 200.0, 138.5);
        addRect(60.0, -138.5, 200.0, -102.5);
        addRect(60.0, -120.5, 200.0, -102.5);
        v.drawingSheet = new AIS_Shape(sheetCompound);
        v.drawingSheet->SetColor(viewportTone(0.75));
        v.drawingSheet->SetDisplayMode(AIS_WireFrame);
        v.context->Display(v.drawingSheet, false);
        v.context->Deactivate(v.drawingSheet);
    } else {
        // Show a subtle 3D origin triad at (0,0,0) so 3D space is always anchored.
        BRep_Builder builder;
        TopoDS_Compound originTriad;
        builder.MakeCompound(originTriad);
        const gp_Pnt o(0.0, 0.0, 0.0);
        builder.Add(originTriad, BRepBuilderAPI_MakeEdge(o, gp_Pnt(30.0, 0.0, 0.0)).Edge());
        builder.Add(originTriad, BRepBuilderAPI_MakeEdge(o, gp_Pnt(0.0, 30.0, 0.0)).Edge());
        builder.Add(originTriad, BRepBuilderAPI_MakeEdge(o, gp_Pnt(0.0, 0.0, 30.0)).Edge());
        v.drawingSheet = new AIS_Shape(originTriad);
        v.drawingSheet->SetColor(viewportTone(0.85));
        v.drawingSheet->SetDisplayMode(AIS_WireFrame);
        v.context->Display(v.drawingSheet, false);
        v.context->Deactivate(v.drawingSheet);
    }
}
void ViewportCanvasWidget::setDisplayStyle(DisplayStyle style)
{
    m_viewer->style = style;
    m_viewer->bodiesDirty = true;
    update();
}
void ViewportCanvasWidget::setProjection(ProjectionMode mode)
{
    m_viewer->projection=mode; if(m_viewer->view.IsNull() || m_viewer->failed) return;
    m_viewer->view->Camera()->SetProjectionType(mode==ProjectionMode::Perspective
        ? Graphic3d_Camera::Projection_Perspective : Graphic3d_Camera::Projection_Orthographic);
    update();
}
void ViewportCanvasWidget::setDrawingMode(bool drawingMode)
{
    auto &v = *m_viewer;
    if (v.drawingMode == drawingMode) return;
    v.drawingMode = drawingMode;
    v.planesDirty = true;
    v.fitPending = true;
    if (!v.view.IsNull() && !v.failed) {
        if (drawingMode) {
            v.view->SetProj(V3d_Zpos);
            v.view->Camera()->SetProjectionType(Graphic3d_Camera::Projection_Orthographic);
        } else {
            v.view->Reset(false);
            v.view->SetProj(orientation(v.preset));
            v.view->Camera()->SetProjectionType(v.projection == ProjectionMode::Perspective
                ? Graphic3d_Camera::Projection_Perspective : Graphic3d_Camera::Projection_Orthographic);
        }
        if (!v.cube.IsNull() && !v.context.IsNull()) {
            v.context->Display(v.cube, false);
        }
    }
    update();
}
void ViewportCanvasWidget::setViewCubeOffset(int rightLogicalPx, int bottomLogicalPx)
{
    auto &v = *m_viewer;
    if (v.cubeRightOffset == rightLogicalPx && v.cubeBottomOffset == bottomLogicalPx) {
        return;
    }
    v.cubeRightOffset = rightLogicalPx;
    v.cubeBottomOffset = bottomLogicalPx;
    if (!v.cube.IsNull() && !v.view.IsNull() && !v.failed) {
        const double dpi = devicePixelRatioF();
        v.cube->SetTransformPersistence(new Graphic3d_TransformPers(
            Graphic3d_TMF_TriedronPers, Aspect_TOTP_RIGHT_LOWER,
            Graphic3d_Vec2i(qRound(v.cubeRightOffset * dpi), qRound(v.cubeBottomOffset * dpi))));
        update();
    }
}
void ViewportCanvasWidget::mousePressEvent(QMouseEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull() || v.failed) return;
    setFocus(); const QPoint p=(event->position()*devicePixelRatioF()).toPoint(); v.last=p;
    if(event->button()==Qt::RightButton) { v.rightDown=true;v.rightMoved=false;v.rightPress=event->position(); }
    if (v.drawingMode && event->button() == Qt::MiddleButton) {
        v.manualDrag = true;
        event->accept();
        return;
    }
    if(event->button()==Qt::LeftButton&&(v.tool=="pan"||v.tool=="orbit"||v.tool=="zoom")) {
        v.manualDrag=true;
        if(v.tool=="orbit" && !v.drawingMode) v.view->StartRotation(p.x(),p.y());
        event->accept(); return;
    }
    v.controller.UpdateMouseButtons(Graphic3d_Vec2i(p.x(),p.y()),buttons(event->buttons()),modifiers(event->modifiers()),false);
    flush(); event->accept();
}
void ViewportCanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull() || v.failed) return;
    const QPoint p=(event->position()*devicePixelRatioF()).toPoint();
    if(v.rightDown&&(event->position()-v.rightPress).manhattanLength()>4) v.rightMoved=true;
    if(v.manualDrag) {
        const QPoint d=p-v.last;
        if(v.tool=="pan" || (v.drawingMode && (v.tool=="orbit" || event->buttons().testFlag(Qt::MiddleButton)))) v.view->Pan(d.x(),-d.y());
        else if(v.tool=="orbit") v.view->Rotation(p.x(),p.y());
        else if(v.tool=="zoom") v.view->SetZoom(std::exp(-d.y()/160.0),true);
        update();
    } else if (!(v.drawingMode && event->buttons().testFlag(Qt::RightButton))) {
        v.controller.UpdateMousePosition(Graphic3d_Vec2i(p.x(),p.y()),buttons(event->buttons()),modifiers(event->modifiers()),false);
        flush();
    }
    v.last=p; double x,y,z; v.view->Convert(p.x(),p.y(),x,y,z); emit cursorPositionChanged({x,y,z});
    event->accept();
}
void ViewportCanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull() || v.failed) return;
    if(v.manualDrag&&(event->button()==Qt::LeftButton || (v.drawingMode && event->button()==Qt::MiddleButton))) { v.manualDrag=false; event->accept(); return; }
    const QPoint p=(event->position()*devicePixelRatioF()).toPoint();
    v.controller.UpdateMouseButtons(Graphic3d_Vec2i(p.x(),p.y()),buttons(event->buttons()),modifiers(event->modifiers()),false);
    if (event->button() == Qt::RightButton) {
        const bool click = v.rightDown && !v.rightMoved;
        v.rightDown = false;
        if (click) v.pendingContext = qMakePair(p, event->globalPosition().toPoint());
    } else if (event->button() == Qt::LeftButton) {
        v.pendingSelection = true;
    }
    flush();
    event->accept();
}
void ViewportCanvasWidget::wheelEvent(QWheelEvent *event)
{
    auto &v=*m_viewer; if(v.view.IsNull() || v.failed) return;
    const QPoint p=(event->position()*devicePixelRatioF()).toPoint();
    v.controller.UpdateZoom(Aspect_ScrollDelta(Graphic3d_Vec2i(p.x(),p.y()),event->angleDelta().y()/8.0));
    flush(); event->accept();
}
void ViewportCanvasWidget::leaveEvent(QEvent *event) { emit cursorPositionChanged({}); QOpenGLWidget::leaveEvent(event); }

} // namespace ncad
