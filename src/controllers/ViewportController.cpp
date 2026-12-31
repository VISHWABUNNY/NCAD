#include "controllers/ViewportController.h"

#include "interfaces/IBackendServices.h"
#include "ui/ViewportCanvasWidget.h"
#include "ui/bottombar/CommentsBarWidget.h"
#include "ui/bottombar/TimelineWidget.h"
#include "ui/bottombar/ViewportNavBar.h"
#include "ui/contextmenu/ContextMenuFactory.h"
#include "ui/palette/CommandPalettePopup.h"
#include "ui/properties/PropertiesWidget.h"
#include "ui/ribbon/Section3Catalog.h"
#include "ui/ribbon/RibbonWidget.h"
#include "backend/occt/OcctBackend.h"
#include "ui_mainwindow.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

namespace ncad {

namespace {

QString toolDisplayName(const QString &toolId)
{
    if (toolId.isEmpty()) {
        return QStringLiteral("Select");
    }
    QString label = toolId;
    label[0] = label[0].toUpper();
    return label;
}

} // namespace

ViewportController::ViewportController(Ui::NCAD *ui,
                                       IViewportService *viewport,
                                       IDocumentService *documents,
                                       ISceneService *scene,
                                       ICommandService *commands,
                                       PropertiesWidget *properties,
                                       QObject *parent)
    : QObject(parent)
    , m_ui(ui)
    , m_viewport(viewport)
    , m_documents(documents)
    , m_scene(scene)
    , m_commands(commands)
    , m_properties(properties)
    , m_statusTimer(new QTimer(this))
{
    m_statusTimer->setSingleShot(true);
    m_statusTimer->setInterval(3200);
    connect(m_statusTimer, &QTimer::timeout, this, [this]() {
        if (m_statusHint) {
            m_statusHint->clear();
        }
    });

    setupCanvasAndStatusRow();
    setupViewCube();
    setupPropertiesOverlay();
    setupBottomOverlays();
    connect(m_scene, &ISceneService::sceneChanged, this, &ViewportController::refreshScene);
    connect(m_scene, &ISceneService::selectedBodyChanged, m_canvas, &ViewportCanvasWidget::setSelectedBody);
    connect(m_canvas, &ViewportCanvasWidget::bodyPicked, m_scene, &ISceneService::selectBody);
    connect(m_viewport, &IViewportService::fitRequested, m_canvas, &ViewportCanvasWidget::fitAll);
    refreshScene();

    connect(m_viewport, &IViewportService::viewPresetChanged, this, &ViewportController::syncViewPreset);

    connect(m_scene, &ISceneService::planeVisibilityChanged, this, [this](const PlaneVisibility &planes) {
        m_canvas->setPlaneVisibility(planes);
    });
    connect(m_commands, &ICommandService::activeToolChanged, this, [this](const QString &toolId) {
        m_canvas->setActiveToolLabel(toolDisplayName(toolId));
        if (m_navBar) {
            m_navBar->setActiveToolId(toolId);
        }
        emit commandCancellationAvailable(canCancelActiveCommand());
    });
    connect(m_commands, &ICommandService::commandExecuted, this, [this](const QString &cmdId, const QString &) {
        const QString display = toolDisplayName(cmdId);
        if (!cmdId.isEmpty() && cmdId != QStringLiteral("repeat last command")) {
            m_lastCommandLabel = display;
        }
        const QString low = cmdId.toLower();
        if (low == QStringLiteral("command search")) {
            showCommandSearchPopup();
            return;
        }
        if (low == QStringLiteral("sketch") || low == QStringLiteral("create sketch") ||
            low == QStringLiteral("edit sketch")) {
            showCommandPopup(QStringLiteral("Sketch"));
            return;
        }
        if (low == QStringLiteral("orbit") || low == QStringLiteral("pan") ||
            low == QStringLiteral("zoom") || low == QStringLiteral("window selection") ||
            low == QStringLiteral("select") || low == QStringLiteral("constrained orbit") ||
            low == QStringLiteral("set orbit center") || low == QStringLiteral("reset orbit center") ||
            low == QStringLiteral("show all") || low == QStringLiteral("unisolate") ||
            low == QStringLiteral("box") || low == QStringLiteral("create box") ||
            low == QStringLiteral("cylinder") || low == QStringLiteral("sphere") ||
            low == QStringLiteral("torus") || low == QStringLiteral("extrude") ||
            low == QStringLiteral("revolve") || low == QStringLiteral("fillet") ||
            low == QStringLiteral("chamfer") || low == QStringLiteral("combine") ||
            low == QStringLiteral("boolean") || low == QStringLiteral("move") ||
            low == QStringLiteral("move / copy") || low == QStringLiteral("new component") ||
            low == QStringLiteral("joint") || low == QStringLiteral("base view") ||
            low == QStringLiteral("projected view") || low == QStringLiteral("section view") ||
            low == QStringLiteral("detail view") || low == QStringLiteral("new sheet") ||
            low == QStringLiteral("measure") || low == QStringLiteral("bounding box") ||
            low == QStringLiteral("properties") || low == QStringLiteral("finish sketch") ||
            low == QStringLiteral("cancel sketch")) {
            return;
        }
        if (m_activePopup && m_activePopup->isSketchPalette() &&
            (low == QStringLiteral("line") || low == QStringLiteral("2-point rectangle") ||
             low == QStringLiteral("center diameter circle") || low == QStringLiteral("3-point arc") ||
             low == QStringLiteral("rectangle") || low == QStringLiteral("circle"))) {
            return; // keep the active sketch palette while choosing a sketch tool
        }
        showCommandPopup(cmdId);
    });

    if (m_documents) {
        connect(m_documents, &IDocumentService::activeDocumentChanged, this, [this](const DocumentInfo &doc) {
            syncDocumentMode(designTypeFromString(doc.designType) == DesignType::Drawing);
        });
        syncDocumentMode(designTypeFromString(m_documents->activeDocument().designType) == DesignType::Drawing);
    }
    connect(m_ui->ribbon, &RibbonWidget::workspaceChanged, this, [this](WorkspaceMode mode) {
        syncDocumentMode(mode == WorkspaceMode::Drawing);
    });

    syncViewPreset(m_viewport->viewPreset());
    m_canvas->setPlaneVisibility(m_scene->planeVisibility());
    m_canvas->setActiveToolLabel(toolDisplayName(m_commands->activeToolId()));
}

void ViewportController::syncDocumentMode(bool isDrawing)
{
    if (m_navBar) {
        m_navBar->setDrawingMode(isDrawing);
    }
    if (m_canvas) {
        m_canvas->setDrawingMode(isDrawing);
    }
    if (m_ui->viewHomeButton) {
        m_ui->viewHomeButton->setVisible(true);
    }
    if (isDrawing && m_commands && m_commands->activeToolId() == QStringLiteral("orbit")) {
        m_commands->setActiveTool(QStringLiteral("pan"));
    }
    layoutBottomOverlays();
    layoutRightOverlays();
}

void ViewportController::showStatusHint(const QString &message)
{
    if (!m_statusHint) {
        return;
    }
    m_statusHint->setText(message);
    m_statusTimer->start();
}

void ViewportController::showCommandPopup(const QString &commandIdOrLabel)
{
    const bool isSketch = commandIdOrLabel.compare(QStringLiteral("Sketch"), Qt::CaseInsensitive) == 0;
    CommandPalettePopup *popup = isSketch
        ? CommandPalettePopup::createSketchPalette(m_ui->viewportHost)
        : CommandPalettePopup::createCommandPopup(commandIdOrLabel, m_ui->viewportHost);
    mountActivePopup(popup);
}

void ViewportController::showPreferencesPopup()
{
    mountActivePopup(CommandPalettePopup::createPreferencesPalette(m_ui->viewportHost));
}

void ViewportController::showCommandSearchPopup()
{
    QStringList names;
    const auto allDescriptors = section3::allCommandDescriptors();
    names.reserve(allDescriptors.size());
    for (const auto &desc : allDescriptors) {
        names.append(desc.label);
    }
    const auto svcDescriptors = m_commands->availableCommands();
    for (const auto &desc : svcDescriptors) {
        names.append(desc.label);
    }
    names.removeDuplicates();
    CommandPalettePopup *popup = CommandPalettePopup::createCommandSearchPalette(names, m_ui->viewportHost);
    connect(popup, &CommandPalettePopup::commandSelected, m_commands, &ICommandService::executeCommand);
    mountActivePopup(popup);
}

bool ViewportController::canCancelActiveCommand() const
{
    const auto tool = m_commands->activeToolId();
    return (m_activePopup && !m_activePopup->isHidden()) ||
           (!tool.isEmpty() && tool != QStringLiteral("select"));
}

void ViewportController::cancelActiveCommand()
{
    const bool sketch = m_activePopup && m_activePopup->isSketchPalette();
    if (m_activePopup && !m_activePopup->isHidden()) m_activePopup->cancelFromContext();
    if (sketch) m_ui->ribbon->setContextualMode(ContextualMode::None);
    m_commands->setActiveTool(QStringLiteral("select"));
    emit commandCancellationAvailable(canCancelActiveCommand());
}

void ViewportController::showContextMenu(const ContextMenuRequest &request)
{
    const bool hasPopup = m_activePopup && !m_activePopup->isHidden();
    ContextMenuState state;
    state.lastCommandLabel = m_lastCommandLabel;
    state.designType = m_documents
        ? designTypeFromString(m_documents->activeDocument().designType)
        : DesignType::Part;
    state.canUndo = m_documents && m_documents->canUndo();
    state.canRedo = m_documents && m_documents->canRedo();
    state.hasFaceSelection = request.target == ContextTarget::Face;
    state.hasSelection = state.hasFaceSelection || !m_scene->selectedBodyName().isEmpty();
    state.canAccept = hasPopup && m_activePopup->canAcceptFromContext();
    const QString activeTool = m_commands->activeToolId();
    state.canCancel = hasPopup || (!activeTool.isEmpty() && activeTool != QStringLiteral("select"));
    state.sketchActive = hasPopup && m_activePopup->isSketchPalette();

    ContextMenuFactory::show(request, state, m_ui->viewportHost,
                             [this](const QString &cmdId, const QString &label, const ContextMenuRequest &req) {
        if (cmdId == QStringLiteral("undo") || cmdId == QStringLiteral("redo")) {
            if (m_documents && cmdId == QStringLiteral("undo") && m_documents->canUndo()) m_documents->undo();
            if (m_documents && cmdId == QStringLiteral("redo") && m_documents->canRedo()) m_documents->redo();
            return;
        }
        if (cmdId == QStringLiteral("cancel_command")) {
            cancelActiveCommand();
            return;
        }
        if (cmdId == QStringLiteral("accept_command") || cmdId == QStringLiteral("finish_sketch")) {
            const bool isSketch = m_activePopup && m_activePopup->isSketchPalette();
            if (m_activePopup && !m_activePopup->isHidden()) {
                m_activePopup->acceptFromContext();
            }
            if (isSketch) m_ui->ribbon->setContextualMode(ContextualMode::None);
            if (isSketch) m_commands->setActiveTool(QStringLiteral("select"));
            return;
        }
        if (cmdId == QStringLiteral("pan") || cmdId == QStringLiteral("zoom")) {
            m_commands->setActiveTool(cmdId);
            return;
        }
        if (cmdId == QStringLiteral("constrained_orbit")) {
            m_commands->setActiveTool(QStringLiteral("orbit"));
            return;
        }
        if (cmdId.startsWith(QStringLiteral("workspace_"))) {
            if (cmdId == QStringLiteral("workspace_design")) m_ui->ribbon->selectWorkspace(WorkspaceMode::Design);
            else if (cmdId == QStringLiteral("workspace_drawing")) m_ui->ribbon->selectWorkspace(WorkspaceMode::Drawing);
            else if (cmdId == QStringLiteral("workspace_render")) m_ui->ribbon->selectWorkspace(WorkspaceMode::Render);
            else if (cmdId == QStringLiteral("workspace_animation")) m_ui->ribbon->selectWorkspace(WorkspaceMode::Animation);
            else if (cmdId == QStringLiteral("workspace_simulation")) m_ui->ribbon->selectWorkspace(WorkspaceMode::Simulation);
            else if (cmdId == QStringLiteral("workspace_manufacture")) m_ui->ribbon->selectWorkspace(WorkspaceMode::Manufacture);
            return;
        }
        if (cmdId == QStringLiteral("activate") && req.target == ContextTarget::Component) {
            for (const auto &c : m_scene->components()) {
                if (c.name == req.entityName) {
                    m_scene->setActiveComponent(c.id);
                    break;
                }
            }
            return;
        }
        if (cmdId == QStringLiteral("create_joint")) {
            m_commands->executeCommand(QStringLiteral("Joint"));
            return;
        }
        if (cmdId == QStringLiteral("create_sketch") && (req.fromViewport || req.target == ContextTarget::EmptyViewport)) {
            m_ui->ribbon->setContextualMode(ContextualMode::SketchEdit);
            m_commands->setActiveTool(QStringLiteral("sketch"));
            m_commands->executeCommand(label);
            return;
        }
        if (cmdId.startsWith(QStringLiteral("sketch_"))) {
            m_commands->setActiveTool(cmdId.mid(7));
            m_commands->executeCommand(label);
            return;
        }
        if (cmdId == QStringLiteral("show_all") || cmdId == QStringLiteral("unisolate")) {
            m_scene->setAllBodiesVisible(true); return;
        }
        if (cmdId == QStringLiteral("isolate")) {
            m_scene->isolateBody(m_scene->selectedBodyName()); return;
        }
        if (cmdId == QStringLiteral("hide_show") && req.target == ContextTarget::Body) {
            const QString name=req.entityName;
            m_scene->setBodyVisibility(name,!m_scene->bodyState(name).visible); return;
        }
        if ((cmdId == QStringLiteral("remove") || cmdId == QStringLiteral("delete")) &&
            (req.target == ContextTarget::EmptyViewport || req.target == ContextTarget::Body || req.target == ContextTarget::Face)) {
            const QString name= req.entityName.isEmpty() ? m_scene->selectedBodyName() : req.entityName;
            if (!name.isEmpty() && m_scene->bodyNames().contains(name) &&
                QMessageBox::question(m_ui->viewportHost,QStringLiteral("Remove body"),
                    QStringLiteral("Remove the entire body %1 from this document?").arg(name),
                    QMessageBox::Yes|QMessageBox::No,QMessageBox::No)==QMessageBox::Yes) m_scene->removeBody(name);
            return;
        }
        if (cmdId == QStringLiteral("repeat_last")) {
            if (!m_lastCommandLabel.isEmpty()) {
                m_commands->executeCommand(m_lastCommandLabel);
            }
            return;
        }
        if (cmdId == QStringLiteral("command_search")) {
            showCommandSearchPopup();
            return;
        }
        if (cmdId == QStringLiteral("fit_all")) {
            m_viewport->fitToView();
            return;
        }
        if (cmdId == QStringLiteral("home_view")) {
            m_viewport->setViewPreset(ViewPreset::Iso);
            m_viewport->fitToView();
            showStatusHint(QStringLiteral("Home View (Iso)"));
            return;
        }
        if (cmdId == QStringLiteral("properties")) {
            if (m_properties) {
                m_properties->setVisible(true);
            }
            if (m_propertiesRestoreBtn) {
                m_propertiesRestoreBtn->setVisible(false);
            }
            layoutRightOverlays();
            return;
        }
        if (cmdId == QStringLiteral("roll_marker_here") && req.timelineStep >= 0) {
            emit rollTimelineRequested(req.timelineStep);
            showStatusHint(QStringLiteral("Rolled history marker to step %1").arg(req.timelineStep));
            return;
        }
        if (cmdId == QStringLiteral("display_settings")) {
            showStatusHint(QStringLiteral("Display Settings (use bottom nav bar)"));
            return;
        }
        m_commands->executeCommand(label);
    });
}

bool ViewportController::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_ui->viewportHost &&
        (event->type() == QEvent::Resize || event->type() == QEvent::Show)) {
        if (m_canvas) {
            m_canvas->setGeometry(m_ui->viewportHost->rect());
            m_canvas->lower();
        }
        layoutRightOverlays();
        layoutBottomOverlays();
        m_viewportLayoutTimer->start(0);
    }
    return QObject::eventFilter(watched, event);
}

void ViewportController::setupCanvasAndStatusRow()
{
    m_canvas = m_ui->canvas;
    m_canvas->setGeometry(m_ui->viewportHost->rect());
    m_canvas->lower();
    m_viewportLayoutTimer = new QTimer(this);
    m_viewportLayoutTimer->setSingleShot(true);
    connect(m_viewportLayoutTimer, &QTimer::timeout, this, [this]() {
        m_canvas->setGeometry(m_ui->viewportHost->rect());
        m_canvas->synchronizeWindowSize();
        layoutRightOverlays();
        layoutBottomOverlays();
    });
    m_ui->viewportHost->installEventFilter(this);

    connect(m_canvas, &ViewportCanvasWidget::contextMenuRequested, this,
            [this](const QPoint &globalPos, ContextTarget target, const QString &name) {
        showContextMenu({target, name, -1, globalPos, true});
    });
    connect(m_canvas, &ViewportCanvasWidget::viewportError, this, [this](const QString &msg) {
        if (m_statusHint) {
            m_statusTimer->stop();
            m_statusHint->setText(msg);
        }
    });
    m_statusHint = m_ui->statusHint;
}

void ViewportController::setupViewCube()
{
    connect(m_ui->viewHomeButton, &QToolButton::clicked, this, [this]() {
        const bool isDrawing = m_documents &&
            designTypeFromString(m_documents->activeDocument().designType) == DesignType::Drawing;
        m_viewport->setViewPreset(isDrawing ? ViewPreset::Top : ViewPreset::Iso);
        m_viewport->fitToView();
    });
}

void ViewportController::setupPropertiesOverlay()
{
    if (!m_properties) {
        return;
    }

    m_propertiesRestoreBtn = m_ui->propertiesRestoreBtn;
    m_propertiesRestoreBtn->setVisible(false);

    connect(m_properties, &FloatingPalette::closeOrDockRequested, this, [this]() {
        m_properties->setVisible(false);
        m_propertiesRestoreBtn->setVisible(true);
        layoutRightOverlays();
    });
    connect(m_propertiesRestoreBtn, &QPushButton::clicked, this, [this]() {
        m_propertiesRestoreBtn->setVisible(false);
        m_properties->setVisible(true);
        layoutRightOverlays();
    });

    layoutRightOverlays();
}

void ViewportController::setupBottomOverlays()
{
    m_commentsBar = m_ui->commentsBar;
    connect(m_commentsBar, &CommentsBarWidget::addCommentRequested, this, [this]() {
        showStatusHint(QStringLiteral("Comments drawer placeholder (backend not connected)"));
    });

    m_navBar = m_ui->navBar;
    m_navBar->setActiveToolId(m_commands->activeToolId());
    connect(m_ui->timeline, &TimelineWidget::collapsedChanged, this, [this](bool) {
        layoutBottomOverlays();
        layoutRightOverlays();
    });
    connect(m_navBar, &ViewportNavBar::toolSelected, m_commands, &ICommandService::setActiveTool);
    connect(m_navBar, &ViewportNavBar::fitRequested, m_viewport, &IViewportService::fitToView);
    connect(m_navBar, &ViewportNavBar::lookAtRequested, this, [this]() {
        showStatusHint(QStringLiteral("Look At selected face is not implemented yet."));
    });
    connect(m_navBar, &ViewportNavBar::commandTriggered, this, [this](const QString &label) {
        const QString key = label.toLower();
        if (key == QStringLiteral("orbit") || key == QStringLiteral("free orbit") || key == QStringLiteral("constrained orbit")) m_commands->setActiveTool(QStringLiteral("orbit"));
        else if (key == QStringLiteral("zoom")) m_commands->setActiveTool(QStringLiteral("zoom"));
        else if (key == QStringLiteral("hidden line")) showStatusHint(QStringLiteral("Hidden-line rendering is not implemented yet."));
        else if (key == QStringLiteral("orthographic")) m_canvas->setProjection(ProjectionMode::Orthographic);
        else if (key == QStringLiteral("perspective")) m_canvas->setProjection(ProjectionMode::Perspective);
        else if (key == QStringLiteral("shaded")) m_canvas->setDisplayStyle(DisplayStyle::Shaded);
        else if (key == QStringLiteral("shaded with visible edges") || key == QStringLiteral("shaded with edges"))
            m_canvas->setDisplayStyle(DisplayStyle::ShadedWithEdges);
        else if (key == QStringLiteral("wireframe")) m_canvas->setDisplayStyle(DisplayStyle::Wireframe);
        else if (key == QStringLiteral("transparent")) m_canvas->setDisplayStyle(DisplayStyle::Transparent);
        else m_commands->executeCommand(label);
    });

    layoutBottomOverlays();
}

void ViewportController::layoutBottomOverlays()
{
    const int w = m_ui->viewportHost->width();
    const int h = m_ui->viewportHost->height();
    const int timelineHeight = m_ui->timeline->height();
    const int timelineInset = 8;

    m_ui->viewportOverlayLayout->setContentsMargins(8, 8, 10, timelineHeight + timelineInset + 8);
    m_ui->timeline->setGeometry(timelineInset,
                                qMax(0, h - timelineHeight - timelineInset),
                                qMax(0, w - timelineInset * 2), timelineHeight);
    m_ui->timeline->raise();

    if (m_commentsBar) {
        m_commentsBar->move(8, qMax(8, h - timelineHeight - timelineInset - m_commentsBar->height() - 8));
        m_commentsBar->raise();
    }
    if (m_navBar) {
        const int nx = qMax(8, w - m_navBar->width() - 10);
        const int ny = qMax(8, h - timelineHeight - timelineInset - m_navBar->height() - 6);
        m_navBar->move(nx, ny);
        m_navBar->raise();

        if (m_ui->viewHomeButton) {
            const QPoint homeCenter = m_navBar->pos() + m_navBar->homeSlotCenter();
            m_ui->viewHomeButton->move(homeCenter.x() - m_ui->viewHomeButton->width() / 2,
                                       homeCenter.y() - m_ui->viewHomeButton->height() / 2);
            m_ui->viewHomeButton->raise();
        }
        if (m_canvas) {
            const QPoint cubeCenter = m_navBar->pos() + m_navBar->ringCenter();
            m_canvas->setViewCubeOffset(w - cubeCenter.x(), h - cubeCenter.y());
        }
    }
}

void ViewportController::layoutRightOverlays()
{
    const int w = m_ui->viewportHost->width();
    const int h = m_ui->viewportHost->height();
    const int timelineArea = m_ui->timeline->height() + 14;
    const int leftBottomLimit = qMax(32, h - timelineArea - m_ui->commentsBar->height() - 18);
    const int rightBottomLimit = m_navBar ? qMax(32, m_navBar->y() - 10) : leftBottomLimit;

    const int propsTopY = 10;
    const int availableHeight = qMax(24, rightBottomLimit - propsTopY);
    m_ui->browser->setAvailableHeight(qMax(24, leftBottomLimit - 10));

    if (m_navBar && m_ui->viewHomeButton) {
        const QPoint homeCenter = m_navBar->pos() + m_navBar->homeSlotCenter();
        m_ui->viewHomeButton->move(homeCenter.x() - m_ui->viewHomeButton->width() / 2,
                                   homeCenter.y() - m_ui->viewHomeButton->height() / 2);
        m_ui->viewHomeButton->raise();
    }

    const bool propsShown = m_properties && !m_properties->isHidden();
    if (propsShown) {
        m_properties->setAvailableHeight(availableHeight);
        m_properties->move(qMax(10, w - m_properties->width() - 10), propsTopY);
        m_properties->raise();
    }
    if (m_propertiesRestoreBtn && !m_propertiesRestoreBtn->isHidden()) {
        m_propertiesRestoreBtn->adjustSize();
        m_propertiesRestoreBtn->move(qMax(10, w - m_propertiesRestoreBtn->width() - 10), propsTopY);
        m_propertiesRestoreBtn->raise();
    }
    if (m_activePopup && !m_activePopup->isHidden()) {
        m_activePopup->setAvailableHeight(availableHeight);
        const int offsetX = propsShown ? (m_properties->width() + 20) : 10;
        m_activePopup->move(qMax(10, w - m_activePopup->width() - offsetX), propsTopY);
        m_activePopup->raise();
    }
}

void ViewportController::mountActivePopup(CommandPalettePopup *popup)
{
    if (m_activePopup) {
        m_activePopup->close();
        m_activePopup->deleteLater();
        m_activePopup = nullptr;
    }

    m_activePopup = popup;
    popup->setAttribute(Qt::WA_DeleteOnClose, true);
    connect(popup, &QObject::destroyed, this, [this, popup]() {
        if (m_activePopup == popup) {
            m_activePopup = nullptr;
            emit commandCancellationAvailable(canCancelActiveCommand());
        }
    });
    connect(popup, &CommandPalettePopup::actionAccepted, this, [this, popup](const QString &summary) {
        if (popup->isSketchPalette()) {
            m_ui->ribbon->setContextualMode(ContextualMode::None);
            m_commands->setActiveTool(QStringLiteral("select"));
        }
        showStatusHint(summary);
    });
    connect(popup, &CommandPalettePopup::actionCancelled, this, [this, popup]() {
        if (popup->isSketchPalette()) {
            m_ui->ribbon->setContextualMode(ContextualMode::None);
            m_commands->setActiveTool(QStringLiteral("select"));
        }
    });

    popup->show();
    layoutRightOverlays();
    emit commandCancellationAvailable(canCancelActiveCommand());
}

void ViewportController::syncViewPreset(ViewPreset preset)
{
    if (m_canvas) {
        m_canvas->setViewPreset(preset);
    }
}

void ViewportController::refreshScene()
{
    if (!m_canvas) return;
    auto *scene = qobject_cast<OcctSceneService *>(m_scene);
    if (!scene) return;
    const auto bodies = scene->bodies();
    const QString id = m_documents ? m_documents->activeDocument().id : QString();
    const bool fit = id != m_sceneDocumentId || bodies.size() > m_sceneBodyCount;
    m_sceneDocumentId = id;
    m_sceneBodyCount = bodies.size();
    m_canvas->setBodies(bodies, fit);
    m_canvas->setSelectedBody(scene->selectedBodyName());
}

} // namespace ncad
