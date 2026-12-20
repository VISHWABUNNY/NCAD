#include "services/StubBackendServices.h"

#include <QtGlobal>

namespace ncad {

// --- StubDocumentService ---

StubDocumentService::StubDocumentService(QObject *parent)
    : IDocumentService(parent)
{
    m_documents = {
        {QStringLiteral("doc-drive-v3"), QStringLiteral("Drive Assembly v3"), QStringLiteral("mm"), false,
         QStringLiteral("Assembly Design")}
    };
}

DocumentInfo StubDocumentService::activeDocument() const
{
    return m_documents.value(m_activeIndex);
}

QVector<DocumentInfo> StubDocumentService::openDocuments() const
{
    return m_documents;
}

bool StubDocumentService::canUndo() const
{
    return m_canUndo;
}

bool StubDocumentService::canRedo() const
{
    return m_canRedo;
}

void StubDocumentService::switchDocument(const QString &documentIdOrName)
{
    for (int i = 0; i < m_documents.size(); ++i) {
        if (m_documents[i].id == documentIdOrName || m_documents[i].name == documentIdOrName) {
            if (m_activeIndex != i) {
                m_activeIndex = i;
                emit activeDocumentChanged(m_documents[i]);
                emit statusMessage(QStringLiteral("Switched to %1 (backend stub)").arg(m_documents[i].name));
            }
            return;
        }
    }
}

void StubDocumentService::createDocument(const DocumentCreationOptions &options)
{
    const QString id = QStringLiteral("doc-untitled-%1").arg(m_untitledCounter);
    const QString name = QStringLiteral("Untitled %1").arg(m_untitledCounter);
    ++m_untitledCounter;

    m_documents.append({id, name, options.units, false, options.designType});
    m_activeIndex = m_documents.size() - 1;
    emit documentsChanged(m_documents);
    emit activeDocumentChanged(m_documents[m_activeIndex]);
    emit statusMessage(QStringLiteral("Opened %1 (%2, %3) (frontend preview)")
                           .arg(name, options.designType, options.units));
}

void StubDocumentService::closeDocument(const QString &documentId)
{
    int idx = -1;
    for (int i = 0; i < m_documents.size(); ++i) {
        if (m_documents[i].id == documentId) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        return;
    }

    const QString closedName = m_documents[idx].name;
    m_documents.removeAt(idx);

    if (m_documents.isEmpty()) {
        const QString id = QStringLiteral("doc-untitled-%1").arg(m_untitledCounter);
        const QString name = QStringLiteral("Untitled %1").arg(m_untitledCounter);
        ++m_untitledCounter;
        m_documents.append({id, name, QStringLiteral("mm"), false, QStringLiteral("Part Design")});
        m_activeIndex = 0;
    } else if (m_activeIndex >= m_documents.size()) {
        m_activeIndex = m_documents.size() - 1;
    } else if (idx < m_activeIndex) {
        --m_activeIndex;
    }

    emit documentsChanged(m_documents);
    emit activeDocumentChanged(m_documents[m_activeIndex]);
    emit statusMessage(QStringLiteral("Closed %1").arg(closedName));
}

void StubDocumentService::saveDocument()
{
    m_documents[m_activeIndex].dirty = false;
    emit activeDocumentChanged(m_documents[m_activeIndex]);
    emit statusMessage(QStringLiteral("Save requested for %1 (backend not connected)").arg(m_documents[m_activeIndex].name));
}

void StubDocumentService::undo()
{
    emit statusMessage(QStringLiteral("Undo requested (backend not connected)"));
}

void StubDocumentService::redo()
{
    emit statusMessage(QStringLiteral("Redo requested (backend not connected)"));
}

// --- StubSceneService ---

StubSceneService::StubSceneService(QObject *parent)
    : ISceneService(parent)
{
    m_bodyOrder = {QStringLiteral("Flange"), QStringLiteral("Housing"), QStringLiteral("Shaft")};
    m_materials = {QStringLiteral("Aluminum"), QStringLiteral("Steel"), QStringLiteral("Titanium")};

    m_bodies.insert(QStringLiteral("Flange"), {QStringLiteral("body-flange"), QStringLiteral("Flange"), QStringLiteral("Aluminum"), {{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {1.0, 1.0, 1.0}}, true});
    m_bodies.insert(QStringLiteral("Housing"), {QStringLiteral("body-housing"), QStringLiteral("Housing"), QStringLiteral("Steel"), {{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {1.0, 1.0, 1.0}}, true});
    m_bodies.insert(QStringLiteral("Shaft"), {QStringLiteral("body-shaft"), QStringLiteral("Shaft"), QStringLiteral("Titanium"), {{0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}, {1.0, 1.0, 1.0}}, true});
    m_selectedBody = QStringLiteral("Flange");
}

QStringList StubSceneService::bodyNames() const
{
    return m_bodyOrder;
}

QString StubSceneService::selectedBodyName() const
{
    return m_selectedBody;
}

BodyState StubSceneService::bodyState(const QString &name) const
{
    return m_bodies.value(name);
}

QStringList StubSceneService::availableMaterials() const
{
    return m_materials;
}

PlaneVisibility StubSceneService::planeVisibility() const
{
    return m_planes;
}

void StubSceneService::selectBody(const QString &name)
{
    if (!m_bodies.contains(name) || m_selectedBody == name) {
        return;
    }
    m_selectedBody = name;
    emit selectedBodyChanged(m_selectedBody);
    emit bodyStateChanged(m_bodies.value(m_selectedBody));
    emit statusMessage(QStringLiteral("Selected %1").arg(m_selectedBody));
}

void StubSceneService::setBodyMaterial(const QString &name, const QString &material)
{
    if (!m_bodies.contains(name) || m_bodies[name].material == material) {
        return;
    }
    m_bodies[name].material = material;
    emit bodyStateChanged(m_bodies[name]);
    emit statusMessage(QStringLiteral("%1 material → %2 (preview only)").arg(name, material));
}

void StubSceneService::setBodyTransform(const QString &name, const Transform &transform)
{
    if (!m_bodies.contains(name) || m_bodies[name].transform == transform) {
        return;
    }
    m_bodies[name].transform = transform;
    emit bodyStateChanged(m_bodies[name]);
}

void StubSceneService::setPlaneVisibility(const PlaneVisibility &visibility)
{
    if (m_planes == visibility) {
        return;
    }
    m_planes = visibility;
    emit planeVisibilityChanged(m_planes);
}

void StubSceneService::requestPlaneFromFace()
{
    emit statusMessage(QStringLiteral("Plane from face queued (backend not connected)"));
}

// --- StubCommandService ---

StubCommandService::StubCommandService(QObject *parent)
    : ICommandService(parent)
{
    m_commands = {
        {QStringLiteral("sketch"), QStringLiteral("Sketch"), QStringLiteral("Create"), QStringLiteral("S")},
        {QStringLiteral("extrude"), QStringLiteral("Extrude"), QStringLiteral("Solid"), QStringLiteral("E")},
        {QStringLiteral("revolve"), QStringLiteral("Revolve"), QStringLiteral("Solid"), QStringLiteral("R")},
        {QStringLiteral("sweep"), QStringLiteral("Sweep"), QStringLiteral("Solid"), QString()},
        {QStringLiteral("loft"), QStringLiteral("Loft"), QStringLiteral("Solid"), QString()},
        {QStringLiteral("fillet"), QStringLiteral("Fillet"), QStringLiteral("Modify"), QStringLiteral("F")},
        {QStringLiteral("chamfer"), QStringLiteral("Chamfer"), QStringLiteral("Modify"), QString()},
        {QStringLiteral("bridge"), QStringLiteral("Bridge"), QStringLiteral("Surface"), QString()},
        {QStringLiteral("split"), QStringLiteral("Split"), QStringLiteral("Modify"), QString()},
        {QStringLiteral("boolean"), QStringLiteral("Boolean"), QStringLiteral("Modify"), QString()},
        {QStringLiteral("spline"), QStringLiteral("Spline"), QStringLiteral("Sketch"), QString()},
        {QStringLiteral("line"), QStringLiteral("Line"), QStringLiteral("Sketch"), QStringLiteral("L")},
        {QStringLiteral("circle"), QStringLiteral("Circle"), QStringLiteral("Sketch"), QStringLiteral("C")},
        {QStringLiteral("polygon"), QStringLiteral("Polygon"), QStringLiteral("Sketch"), QString()},
        {QStringLiteral("rectangle"), QStringLiteral("Rectangle"), QStringLiteral("Sketch"), QString()},
        {QStringLiteral("trim"), QStringLiteral("Trim"), QStringLiteral("Sketch"), QStringLiteral("T")},
        {QStringLiteral("orbit"), QStringLiteral("Orbit"), QStringLiteral("View"), QString()},
        {QStringLiteral("pan"), QStringLiteral("Pan"), QStringLiteral("View"), QString()},
        {QStringLiteral("zoom"), QStringLiteral("Zoom"), QStringLiteral("View"), QString()},
        {QStringLiteral("measure"), QStringLiteral("Measure"), QStringLiteral("Inspect"), QStringLiteral("I")}
    };
}

QVector<CommandDescriptor> StubCommandService::availableCommands() const
{
    return m_commands;
}

QString StubCommandService::activeToolId() const
{
    return m_activeTool;
}

void StubCommandService::executeCommand(const QString &commandIdOrLabel)
{
    const QString trimmed = commandIdOrLabel.trimmed();
    if (trimmed.isEmpty()) {
        return;
    }
    emit commandExecuted(trimmed.toLower(), QStringLiteral("Executed %1 (backend not connected)").arg(trimmed));
    emit statusMessage(QStringLiteral("%1 (backend not connected)").arg(trimmed));
}

void StubCommandService::setActiveTool(const QString &toolId)
{
    if (m_activeTool == toolId) {
        return;
    }
    m_activeTool = toolId;
    emit activeToolChanged(m_activeTool);
    emit statusMessage(QStringLiteral("Tool: %1").arg(m_activeTool));
}

void StubCommandService::setWorkspaceContext(WorkspaceMode /*mode*/, RibbonTab /*tab*/)
{
    emit statusMessage(QStringLiteral("Workspace context updated"));
}

// --- StubViewportService ---

StubViewportService::StubViewportService(QObject *parent)
    : IViewportService(parent)
{
}

ViewPreset StubViewportService::viewPreset() const
{
    return m_preset;
}

void StubViewportService::setViewPreset(ViewPreset preset)
{
    if (m_preset == preset) {
        return;
    }
    m_preset = preset;
    emit viewPresetChanged(m_preset);
}

void StubViewportService::fitToView()
{
    emit statusMessage(QStringLiteral("Fit view (frontend preview)"));
}

// --- StubTimelineService ---

StubTimelineService::StubTimelineService(QObject *parent)
    : ITimelineService(parent)
{
}

int StubTimelineService::currentStep() const
{
    return m_currentStep;
}

int StubTimelineService::stepCount() const
{
    return m_stepCount;
}

void StubTimelineService::setCurrentStep(int step)
{
    const int clamped = qBound(0, step, m_stepCount);
    if (m_currentStep == clamped) {
        return;
    }
    m_currentStep = clamped;
    emit currentStepChanged(m_currentStep, m_stepCount);
}

void StubTimelineService::stepFirst()
{
    setCurrentStep(0);
}

void StubTimelineService::stepPrevious()
{
    setCurrentStep(m_currentStep - 1);
}

void StubTimelineService::stepNext()
{
    setCurrentStep(m_currentStep + 1);
}

void StubTimelineService::stepLast()
{
    setCurrentStep(m_stepCount);
}

// --- StubBackendHost ---

StubBackendHost::StubBackendHost(QObject *parent)
    : QObject(parent)
    , m_document(this)
    , m_scene(this)
    , m_commands(this)
    , m_viewport(this)
    , m_timeline(this)
{
}

BackendServices StubBackendHost::services() const
{
    return {
        const_cast<StubDocumentService *>(&m_document),
        const_cast<StubSceneService *>(&m_scene),
        const_cast<StubCommandService *>(&m_commands),
        const_cast<StubViewportService *>(&m_viewport),
        const_cast<StubTimelineService *>(&m_timeline)
    };
}

} // namespace ncad
