#pragma once

#include "interfaces/IBackendServices.h"

#include <QHash>

namespace ncad {

// Temporary in-memory stubs so the frontend is interactive before the real
// CAD backend is connected. Replace these instances in main.cpp when integrating
// the backend—no UI widget or controller changes are required.

class StubDocumentService final : public IDocumentService {
    Q_OBJECT
public:
    explicit StubDocumentService(QObject *parent = nullptr);

    [[nodiscard]] DocumentInfo activeDocument() const override;
    [[nodiscard]] QVector<DocumentInfo> openDocuments() const override;
    [[nodiscard]] bool canUndo() const override;
    [[nodiscard]] bool canRedo() const override;

    void switchDocument(const QString &documentIdOrName) override;
    void createDocument(const DocumentCreationOptions &options) override;
    void closeDocument(const QString &documentId) override;
    void saveDocument() override;
    void undo() override;
    void redo() override;

private:
    QVector<DocumentInfo> m_documents;
    int m_activeIndex = 0;
    int m_untitledCounter = 1;
    bool m_canUndo = false;
    bool m_canRedo = false;
};

class StubSceneService final : public ISceneService {
    Q_OBJECT
public:
    explicit StubSceneService(QObject *parent = nullptr);

    [[nodiscard]] QStringList bodyNames() const override;
    [[nodiscard]] QString selectedBodyName() const override;
    [[nodiscard]] BodyState bodyState(const QString &name) const override;
    [[nodiscard]] QStringList availableMaterials() const override;
    [[nodiscard]] PlaneVisibility planeVisibility() const override;

    void selectBody(const QString &name) override;
    void setBodyMaterial(const QString &name, const QString &material) override;
    void setBodyTransform(const QString &name, const Transform &transform) override;
    void setPlaneVisibility(const PlaneVisibility &visibility) override;
    void requestPlaneFromFace() override;

private:
    QStringList m_bodyOrder;
    QHash<QString, BodyState> m_bodies;
    QString m_selectedBody;
    QStringList m_materials;
    PlaneVisibility m_planes;
};

class StubCommandService final : public ICommandService {
    Q_OBJECT
public:
    explicit StubCommandService(QObject *parent = nullptr);

    [[nodiscard]] QVector<CommandDescriptor> availableCommands() const override;
    [[nodiscard]] QString activeToolId() const override;

    void executeCommand(const QString &commandIdOrLabel) override;
    void setActiveTool(const QString &toolId) override;
    void setWorkspaceContext(WorkspaceMode mode, RibbonTab tab) override;

private:
    QVector<CommandDescriptor> m_commands;
    QString m_activeTool = QStringLiteral("select");
};

class StubViewportService final : public IViewportService {
    Q_OBJECT
public:
    explicit StubViewportService(QObject *parent = nullptr);

    [[nodiscard]] ViewPreset viewPreset() const override;

    void setViewPreset(ViewPreset preset) override;
    void fitToView() override;

private:
    ViewPreset m_preset = ViewPreset::Iso;
};

class StubTimelineService final : public ITimelineService {
    Q_OBJECT
public:
    explicit StubTimelineService(QObject *parent = nullptr);

    [[nodiscard]] int currentStep() const override;
    [[nodiscard]] int stepCount() const override;

    void setCurrentStep(int step) override;
    void stepFirst() override;
    void stepPrevious() override;
    void stepNext() override;
    void stepLast() override;

private:
    int m_stepCount = 100;
    int m_currentStep = 72;
};

class StubBackendHost final : public QObject {
    Q_OBJECT
public:
    explicit StubBackendHost(QObject *parent = nullptr);

    [[nodiscard]] BackendServices services() const;

private:
    StubDocumentService m_document;
    StubSceneService m_scene;
    StubCommandService m_commands;
    StubViewportService m_viewport;
    StubTimelineService m_timeline;
};

} // namespace ncad
