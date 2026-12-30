#pragma once
#include "interfaces/IBackendServices.h"
#include <TopoDS_Shape.hxx>
#include <QVector>

namespace ncad {

struct CadBody {
    BodyState state;
    TopoDS_Shape original;
    TopoDS_Shape shape;
};
struct CadState {
    QVector<CadBody> bodies;
    QString selectedBody;
    PlaneVisibility planes;
    QVector<ComponentOccurrence> components;
    QString activeComponentId;
    QVector<JointInfo> joints;
    QVector<SketchInfo> sketches;
    QVector<DrawingSheetInfo> drawingSheets;
    QString activeSheetId;
    QStringList contactSets;
    QStringList motionStudies;
    QStringList constructionItems;
    QStringList analyses;
    qint64 revision = 0;
};
struct CadHistoryEntry {
    CadState state;
    QString label;
    QString designType;
};
struct CadDocument {
    DocumentInfo info;
    CadState scene;
    QVector<CadHistoryEntry> undo;
    QVector<CadHistoryEntry> redo;
    qint64 savedRevision = -1;
    qint64 nextRevision = 1;
};

class OcctDocumentService final : public IDocumentService {
    Q_OBJECT
public:
    using IDocumentService::IDocumentService;
    DocumentInfo activeDocument() const override;
    QVector<DocumentInfo> openDocuments() const override;
    bool canUndo() const override;
    bool canRedo() const override;
    void switchDocument(const QString &id) override;
    void createDocument(const DocumentCreationOptions &options) override;
    void closeDocument(const QString &id) override;
    void saveDocument() override;
    FileResult openFile(const QString &path) override;
    FileResult importFile(const QString &path) override;
    FileResult saveAs(const QString &path) override;
    FileResult exportFile(const QString &path) override;
    QStringList undoHistory() const override;
    QStringList redoHistory() const override;
    FileResult backupDocument(const QString &id, const QString &path) override;
    FileResult recompute() override;
    FileResult convertDesignType(const QString &targetDesignType) override;
    FileResult createLinkedDrawing() override;
    void undo() override;
    void redo() override;
    CadDocument *active();
    const CadDocument *active() const;
    void checkpoint(const QString &label);
    void changed(bool markDirty = true);
    QString addShapeToActive(const QString &baseName, const TopoDS_Shape &shape, const QString &material = {});
signals:
    void sceneUpdated();
private:
    CadDocument fresh(const DocumentCreationOptions &options, const QString &title = {});
    void notify(bool activeChanged);
    QString addShape(CadDocument &doc, const QString &name, const TopoDS_Shape &shape, const QString &material = {});
    QVector<CadDocument> m_documents;
    int m_active = -1;
    int m_untitled = 1;
};

class OcctSceneService final : public ISceneService {
    Q_OBJECT
public:
    explicit OcctSceneService(OcctDocumentService *documents, QObject *parent = nullptr);
    QStringList bodyNames() const override;
    QString selectedBodyName() const override;
    BodyState bodyState(const QString &name) const override;
    QStringList availableMaterials() const override;
    PlaneVisibility planeVisibility() const override;
    QVector<ComponentOccurrence> components() const override;
    QString activeComponentId() const override;
    QVector<JointInfo> joints() const override;
    QVector<SketchInfo> sketches() const override;
    QVector<DrawingSheetInfo> drawingSheets() const override;
    QString activeDrawingSheetId() const override;
    QStringList contactSets() const override;
    QStringList motionStudies() const override;
    QStringList constructionItems() const override;
    QStringList analyses() const override;
    void selectBody(const QString &name) override;
    void setBodyVisibility(const QString &name, bool visible) override;
    void setAllBodiesVisible(bool visible) override;
    void isolateBody(const QString &name) override;
    void removeBody(const QString &name) override;
    void setBodyMaterial(const QString &name, const QString &material) override;
    void setBodyTransform(const QString &name, const Transform &transform) override;
    void setPlaneVisibility(const PlaneVisibility &visibility) override;
    void requestPlaneFromFace() override;
    void setActiveComponent(const QString &componentId) override;
    void setComponentVisibility(const QString &componentId, bool visible) override;
    void addComponent(const QString &name) override;
    void addDrawingSheet(const QString &name) override;
    void setActiveDrawingSheet(const QString &sheetId) override;
    QVector<CadBody> bodies() const;
private:
    CadBody *findBody(const QString &name);
    OcctDocumentService *m_documents;
};

class OcctCommandService final : public ICommandService {
    Q_OBJECT
public:
    OcctCommandService(OcctDocumentService *documents, OcctSceneService *scene, QObject *parent = nullptr);
    QVector<CommandDescriptor> availableCommands() const override;
    QString activeToolId() const override;
    void executeCommand(const QString &commandIdOrLabel) override;
    void setActiveTool(const QString &toolId) override;
    void setWorkspaceContext(WorkspaceMode mode, RibbonTab tab) override;
private:
    OcctDocumentService *m_documents;
    OcctSceneService *m_scene;
    QVector<CommandDescriptor> m_commands;
    QString m_activeTool = QStringLiteral("select");
    WorkspaceMode m_workspace = WorkspaceMode::Design;
    RibbonTab m_tab = RibbonTab::Solid;
};

class OcctViewportService final : public IViewportService {
    Q_OBJECT
public:
    using IViewportService::IViewportService;
    ViewPreset viewPreset() const override { return m_preset; }
    void setViewPreset(ViewPreset preset) override;
    void fitToView() override { emit fitRequested(); }
private:
    ViewPreset m_preset = ViewPreset::Iso;
};

// The timeline displays actual in-session document snapshots, not a fabricated
// parametric feature tree; a feature-history backend will be added later.
class OcctHistoryService final : public ITimelineService {
    Q_OBJECT
public:
    explicit OcctHistoryService(OcctDocumentService *documents, QObject *parent = nullptr);
    int currentStep() const override;
    int stepCount() const override;
    void setCurrentStep(int step) override;
    void stepFirst() override { setCurrentStep(0); }
    void stepPrevious() override { setCurrentStep(currentStep()-1); }
    void stepNext() override { setCurrentStep(currentStep()+1); }
    void stepLast() override { setCurrentStep(stepCount()); }
private:
    OcctDocumentService *m_documents;
};

class OcctBackendHost final : public QObject {
    Q_OBJECT
public:
    explicit OcctBackendHost(QObject *parent = nullptr);
    BackendServices services();
private:
    OcctDocumentService m_documents;
    OcctSceneService m_scene;
    OcctCommandService m_commands;
    OcctViewportService m_viewport;
    OcctHistoryService m_timeline;
};

} // namespace ncad
