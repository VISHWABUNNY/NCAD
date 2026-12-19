#pragma once

#include <QObject>

namespace ncad {

class ISceneService;
class PropertiesWidget;

class PropertiesController final : public QObject {
    Q_OBJECT
public:
    PropertiesController(PropertiesWidget *properties, ISceneService *scene, QObject *parent = nullptr);

private:
    PropertiesWidget *m_properties = nullptr;
    ISceneService *m_scene = nullptr;
};

} // namespace ncad
