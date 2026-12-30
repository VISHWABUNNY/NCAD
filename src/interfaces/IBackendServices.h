#pragma once

#include "core/Types.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>

namespace ncad {

class IDocumentService : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    ~IDocumentService() override = default;

    [[nodiscard]] virtual DocumentInfo activeDocument() const = 0;
    [[nodiscard]] virtual QVector<DocumentInfo> openDocuments() const = 0;
    [[nodiscard]] virtual bool canUndo() const = 0;
    [[nodiscard]] virtual bool canRedo() const = 0;

    virtual void switchDocument(const QString &documentIdOrName) = 0;
    virtual void createDocument(const DocumentCreationOptions &options) = 0;
    virtual void closeDocument(const QString &documentId) = 0;
    virtual void saveDocument() = 0;
    virtual FileResult openFile(const QString &) { return {false, QStringLiteral("File service unavailable.")}; }
    virtual FileResult importFile(const QString &) { return {false, QStringLiteral("File service unavailable.")}; }
    virtual FileResult saveAs(const QString &) { return {false, QStringLiteral("File service unavailable.")}; }
    virtual FileResult exportFile(const QString &) { return {false, QStringLiteral("File service unavailable.")}; }
    // Lists are newest-first. Each entry represents one reversible document transaction.
    virtual QStringList undoHistory() const { return {}; }
    virtual QStringList redoHistory() const { return {}; }
    virtual FileResult backupDocument(const QString &, const QString &) {
        return {false, QStringLiteral("Document backup is unavailable.")};
    }
    virtual FileResult recompute() {
        return {false, QStringLiteral("Document recompute is unavailable.")};
    }
    virtual FileResult convertDesignType(const QString &) {
        return {false, QStringLiteral("Design type conversion is unavailable.")};
    }
    virtual FileResult createLinkedDrawing() {
        return {false, QStringLiteral("Linked drawing creation is unavailable.")};
    }
    virtual void undo() = 0;
    virtual void redo() = 0;

signals:
    void documentsChanged(const QVector<ncad::DocumentInfo> &docs);
    void activeDocumentChanged(const ncad::DocumentInfo &doc);
    void undoRedoStateChanged(bool canUndo, bool canRedo);
    void statusMessage(const QString &message);
};

class ISceneService : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    ~ISceneService() override = default;

    [[nodiscard]] virtual QStringList bodyNames() const = 0;
    [[nodiscard]] virtual QString selectedBodyName() const = 0;
    [[nodiscard]] virtual BodyState bodyState(const QString &name) const = 0;
    [[nodiscard]] virtual QStringList availableMaterials() const = 0;
    [[nodiscard]] virtual PlaneVisibility planeVisibility() const = 0;
    [[nodiscard]] virtual QVector<ComponentOccurrence> components() const { return {}; }
    [[nodiscard]] virtual QString activeComponentId() const { return {}; }
    [[nodiscard]] virtual QVector<JointInfo> joints() const { return {}; }
    [[nodiscard]] virtual QVector<SketchInfo> sketches() const { return {}; }
    [[nodiscard]] virtual QVector<DrawingSheetInfo> drawingSheets() const { return {}; }
    [[nodiscard]] virtual QString activeDrawingSheetId() const { return {}; }
    [[nodiscard]] virtual QStringList contactSets() const { return {}; }
    [[nodiscard]] virtual QStringList motionStudies() const { return {}; }
    [[nodiscard]] virtual QStringList constructionItems() const { return {}; }
    [[nodiscard]] virtual QStringList analyses() const { return {}; }

    virtual void selectBody(const QString &name) = 0;
    virtual void setActiveComponent(const QString &) {}
    virtual void setComponentVisibility(const QString &, bool) {}
    virtual void addComponent(const QString &) {}
    virtual void addDrawingSheet(const QString &) {}
    virtual void setActiveDrawingSheet(const QString &) {}
    virtual void setBodyVisibility(const QString &, bool) {}
    virtual void setAllBodiesVisible(bool) {}
    virtual void isolateBody(const QString &) {}
    virtual void removeBody(const QString &) {}
    virtual void setBodyMaterial(const QString &name, const QString &material) = 0;
    virtual void setBodyTransform(const QString &name, const Transform &transform) = 0;
    virtual void setPlaneVisibility(const PlaneVisibility &visibility) = 0;
    virtual void requestPlaneFromFace() = 0;

signals:
    void sceneChanged();
    void selectedBodyChanged(const QString &name);
    void bodyStateChanged(const ncad::BodyState &state);
    void planeVisibilityChanged(const ncad::PlaneVisibility &visibility);
    void statusMessage(const QString &message);
};

class ICommandService : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    ~ICommandService() override = default;

    [[nodiscard]] virtual QVector<CommandDescriptor> availableCommands() const = 0;
    [[nodiscard]] virtual QString activeToolId() const = 0;

    virtual void executeCommand(const QString &commandIdOrLabel) = 0;
    virtual void setActiveTool(const QString &toolId) = 0;
    virtual void setWorkspaceContext(WorkspaceMode mode, RibbonTab tab) = 0;

signals:
    void activeToolChanged(const QString &toolId);
    void commandExecuted(const QString &commandId, const QString &summary);
    void statusMessage(const QString &message);
};

class IViewportService : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    ~IViewportService() override = default;

    [[nodiscard]] virtual ViewPreset viewPreset() const = 0;

    virtual void setViewPreset(ViewPreset preset) = 0;
    virtual void fitToView() = 0;

signals:
    void fitRequested();
    void viewPresetChanged(ncad::ViewPreset preset);
    void cursorCoordsChanged(const ncad::Vec3 &coords);
    void statusMessage(const QString &message);
};

class ITimelineService : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    ~ITimelineService() override = default;

    [[nodiscard]] virtual int currentStep() const = 0;
    [[nodiscard]] virtual int stepCount() const = 0;

    virtual void setCurrentStep(int step) = 0;
    virtual void stepFirst() = 0;
    virtual void stepPrevious() = 0;
    virtual void stepNext() = 0;
    virtual void stepLast() = 0;

signals:
    void currentStepChanged(int step, int stepCount);
    void statusMessage(const QString &message);
};

struct BackendServices {
    IDocumentService *document = nullptr;
    ISceneService *scene = nullptr;
    ICommandService *commands = nullptr;
    IViewportService *viewport = nullptr;
    ITimelineService *timeline = nullptr;
};

} // namespace ncad
