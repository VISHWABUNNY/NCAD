#include "controllers/PropertiesController.h"

#include "interfaces/IBackendServices.h"
#include "ui/properties/PropertiesWidget.h"

namespace ncad {

PropertiesController::PropertiesController(PropertiesWidget *properties, ISceneService *scene, QObject *parent)
    : QObject(parent)
    , m_properties(properties)
    , m_scene(scene)
{
    m_properties->setBodyNames(m_scene->bodyNames());
    m_properties->setMaterials(m_scene->availableMaterials());
    m_properties->setBodyState(m_scene->bodyState(m_scene->selectedBodyName()));
    m_properties->setPlaneVisibility(m_scene->planeVisibility());

    connect(m_properties, &PropertiesWidget::bodySelected, m_scene, &ISceneService::selectBody);
    connect(m_properties, &PropertiesWidget::materialChanged, this, [this](const QString &material) {
        m_scene->setBodyMaterial(m_scene->selectedBodyName(), material);
    });
    connect(m_properties, &PropertiesWidget::transformChanged, this, [this](const Transform &transform) {
        m_scene->setBodyTransform(m_scene->selectedBodyName(), transform);
    });
    connect(m_properties, &PropertiesWidget::planeVisibilityChanged, m_scene, &ISceneService::setPlaneVisibility);
    connect(m_properties, &PropertiesWidget::planeFromFaceRequested, m_scene, &ISceneService::requestPlaneFromFace);

    connect(m_scene, &ISceneService::sceneChanged, this, [this]() {
        m_properties->setBodyNames(m_scene->bodyNames());
        m_properties->setBodyState(m_scene->bodyState(m_scene->selectedBodyName()));
    });
    connect(m_scene, &ISceneService::selectedBodyChanged, this, [this](const QString &name) {
        m_properties->setBodyState(m_scene->bodyState(name));
    });
    connect(m_scene, &ISceneService::bodyStateChanged, this, [this](const BodyState &state) {
        if (state.name == m_scene->selectedBodyName()) {
            m_properties->setBodyState(state);
        }
    });
    connect(m_scene, &ISceneService::planeVisibilityChanged, m_properties, &PropertiesWidget::setPlaneVisibility);
}

} // namespace ncad
