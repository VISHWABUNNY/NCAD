#pragma once

#include "core/Types.h"
#include "ui/palette/FloatingPalette.h"

#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class PropertiesBody;
}
QT_END_NAMESPACE

namespace ncad {

// Floating Fusion-style PROPERTIES palette backed by FloatingPalette.ui and
// PropertiesWidget.ui.
class PropertiesWidget final : public FloatingPalette {
    Q_OBJECT
public:
    explicit PropertiesWidget(QWidget *parent = nullptr);
    ~PropertiesWidget() override;

    void setBodyNames(const QStringList &names);
    void setMaterials(const QStringList &materials);
    void setBodyState(const BodyState &state);
    void setPlaneVisibility(const PlaneVisibility &planes);

signals:
    void bodySelected(const QString &name);
    void materialChanged(const QString &material);
    void transformChanged(const ncad::Transform &transform);
    void planeVisibilityChanged(const ncad::PlaneVisibility &planes);
    void planeFromFaceRequested();

private:
    void emitTransform();
    void emitPlanes();

    std::unique_ptr<Ui::PropertiesBody> m_bodyUi;
};

} // namespace ncad
