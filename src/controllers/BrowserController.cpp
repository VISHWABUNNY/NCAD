#include "controllers/BrowserController.h"

#include "interfaces/IBackendServices.h"
#include "ui/browser/BrowserWidget.h"

namespace ncad {

BrowserController::BrowserController(BrowserWidget *browser,
                                     IDocumentService *documents,
                                     ISceneService *scene,
                                     IViewportService *viewport,
                                     QObject *parent)
    : QObject(parent)
    , m_browser(browser)
    , m_documents(documents)
    , m_scene(scene)
    , m_viewport(viewport)
{
    auto syncContext = [this]() {
        const DocumentInfo doc = m_documents->activeDocument();
        m_browser->setDocumentContext(doc,
                                      m_scene->components(),
                                      m_scene->activeComponentId(),
                                      m_scene->joints(),
                                      m_scene->sketches(),
                                      m_scene->drawingSheets(),
                                      m_scene->activeDrawingSheetId(),
                                      m_scene->contactSets(),
                                      m_scene->motionStudies(),
                                      m_scene->constructionItems(),
                                      m_scene->analyses());
        m_browser->setBodies(m_scene->bodyNames(), m_scene->selectedBodyName());
        QHash<QString, bool> visibility;
        QHash<QString, QString> compIds;
        for (const QString &name : m_scene->bodyNames()) {
            const BodyState st = m_scene->bodyState(name);
            visibility.insert(name, st.visible);
            if (!st.componentId.isEmpty()) compIds.insert(name, st.componentId);
        }
        m_browser->setBodyVisibilities(visibility);
        m_browser->setBodyComponentMap(compIds);
        m_browser->setPlaneVisibility(m_scene->planeVisibility());
    };
    syncContext();

    connect(m_browser, &BrowserWidget::bodySelected, m_scene, &ISceneService::selectBody);
    connect(m_browser, &BrowserWidget::bodyVisibilityToggled, m_scene, &ISceneService::setBodyVisibility);
    connect(m_browser, &BrowserWidget::allBodiesVisibilityToggled, m_scene, &ISceneService::setAllBodiesVisible);
    connect(m_browser, &BrowserWidget::viewPresetRequested, m_viewport, &IViewportService::setViewPreset);
    connect(m_browser, &BrowserWidget::planeVisibilityToggled, this, &BrowserController::togglePlaneByName);
    connect(m_browser, &BrowserWidget::originFolderVisibilityToggled, this, &BrowserController::setAllOriginPlanes);
    connect(m_browser, &BrowserWidget::activeComponentRequested, m_scene, &ISceneService::setActiveComponent);
    connect(m_browser, &BrowserWidget::componentVisibilityToggled, m_scene, &ISceneService::setComponentVisibility);
    connect(m_browser, &BrowserWidget::activeDrawingSheetRequested, m_scene, &ISceneService::setActiveDrawingSheet);
    connect(m_browser, &BrowserWidget::convertDesignTypeRequested, this, [this](const QString &targetType) {
        const auto result = m_documents->convertDesignType(targetType);
        if (!result.ok) emit statusMessage(result.error);
    });
    connect(m_browser, &BrowserWidget::createLinkedDrawingRequested, this, [this]() {
        const auto result = m_documents->createLinkedDrawing();
        if (!result.ok) emit statusMessage(result.error);
    });
    connect(m_browser, &BrowserWidget::statusHint, this, &BrowserController::statusMessage);

    connect(m_documents, &IDocumentService::activeDocumentChanged, this, [syncContext](const DocumentInfo &) {
        syncContext();
    });
    connect(m_scene, &ISceneService::sceneChanged, this, syncContext);
    connect(m_scene, &ISceneService::selectedBodyChanged, m_browser, &BrowserWidget::setSelectedBody);
    connect(m_scene, &ISceneService::planeVisibilityChanged, m_browser, &BrowserWidget::setPlaneVisibility);
}

void BrowserController::togglePlaneByName(const QString &planeName)
{
    PlaneVisibility planes = m_scene->planeVisibility();
    if (planeName == QStringLiteral("XY")) planes.xy = !planes.xy;
    else if (planeName == QStringLiteral("YZ")) planes.yz = !planes.yz;
    else if (planeName == QStringLiteral("XZ")) planes.xz = !planes.xz;
    m_scene->setPlaneVisibility(planes);
}

void BrowserController::setAllOriginPlanes(bool visible)
{
    m_scene->setPlaneVisibility({visible, visible, visible});
}

} // namespace ncad
