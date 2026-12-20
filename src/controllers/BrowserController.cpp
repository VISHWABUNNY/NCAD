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
    const DocumentInfo doc = m_documents->activeDocument();
    m_browser->setDocumentName(doc.name, doc.units);
    m_browser->setBodies(m_scene->bodyNames(), m_scene->selectedBodyName());
    m_browser->setPlaneVisibility(m_scene->planeVisibility());

    connect(m_browser, &BrowserWidget::bodySelected, m_scene, &ISceneService::selectBody);
    connect(m_browser, &BrowserWidget::bodyVisibilityToggled, m_scene, &ISceneService::setBodyVisibility);
    connect(m_browser, &BrowserWidget::allBodiesVisibilityToggled, m_scene, &ISceneService::setAllBodiesVisible);
    connect(m_browser, &BrowserWidget::viewPresetRequested, m_viewport, &IViewportService::setViewPreset);
    connect(m_browser, &BrowserWidget::planeVisibilityToggled, this, &BrowserController::togglePlaneByName);
    connect(m_browser, &BrowserWidget::originFolderVisibilityToggled, this, &BrowserController::setAllOriginPlanes);
    connect(m_browser, &BrowserWidget::statusHint, this, &BrowserController::statusMessage);

    connect(m_documents, &IDocumentService::activeDocumentChanged, this, [this](const DocumentInfo &active) {
        m_browser->setDocumentName(active.name, active.units);
    });
    connect(m_scene, &ISceneService::sceneChanged, this, [this]() {
        m_browser->setBodies(m_scene->bodyNames(), m_scene->selectedBodyName());
        QHash<QString,bool> visibility;
        for(const QString &name:m_scene->bodyNames())visibility.insert(name,m_scene->bodyState(name).visible);
        m_browser->setBodyVisibilities(visibility);
    });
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
