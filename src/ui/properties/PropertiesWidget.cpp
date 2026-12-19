#include "ui/properties/PropertiesWidget.h"
#include "ui_PropertiesWidget.h"

#include <QPushButton>
#include <QSignalBlocker>

namespace ncad {

PropertiesWidget::PropertiesWidget(QWidget *parent)
    : FloatingPalette(QStringLiteral("Properties"), 228, parent)
    , m_bodyUi(std::make_unique<Ui::PropertiesBody>())
{
    auto *bodyWidget = new QWidget(this);
    m_bodyUi->setupUi(bodyWidget);
    setBodyWidget(bodyWidget);

    bindCollapsibleSection(m_bodyUi->selHeader, m_bodyUi->selContent, true);
    bindCollapsibleSection(m_bodyUi->posHeader, m_bodyUi->posContent, true);
    bindCollapsibleSection(m_bodyUi->rotHeader, m_bodyUi->rotContent, false);
    bindCollapsibleSection(m_bodyUi->scaleHeader, m_bodyUi->scaleContent, false);
    bindCollapsibleSection(m_bodyUi->planesHeader, m_bodyUi->planesContent, true);

    QPushButton *fromFaceBtn = addFooterButton(QStringLiteral("Plane from Face"));
    connect(fromFaceBtn, &QPushButton::clicked, this, &PropertiesWidget::planeFromFaceRequested);

    connect(m_bodyUi->selectionCombo, &QComboBox::currentTextChanged, this, &PropertiesWidget::bodySelected);
    connect(m_bodyUi->materialCombo, &QComboBox::currentTextChanged, this, &PropertiesWidget::materialChanged);

    for (QDoubleSpinBox *box : {m_bodyUi->posX, m_bodyUi->posY, m_bodyUi->posZ,
                                m_bodyUi->rotX, m_bodyUi->rotY, m_bodyUi->rotZ,
                                m_bodyUi->scaleX, m_bodyUi->scaleY, m_bodyUi->scaleZ}) {
        connect(box, qOverload<double>(&QDoubleSpinBox::valueChanged), this, [this](double) {
            emitTransform();
        });
    }
    for (QCheckBox *chk : {m_bodyUi->planeXY, m_bodyUi->planeYZ, m_bodyUi->planeXZ}) {
        connect(chk, &QCheckBox::toggled, this, [this](bool) {
            emitPlanes();
        });
    }

    adjustSize();
}

PropertiesWidget::~PropertiesWidget() = default;

void PropertiesWidget::setBodyNames(const QStringList &names)
{
    const QSignalBlocker blocker(m_bodyUi->selectionCombo);
    m_bodyUi->selectionCombo->clear();
    m_bodyUi->selectionCombo->addItems(names);
}

void PropertiesWidget::setMaterials(const QStringList &materials)
{
    const QSignalBlocker blocker(m_bodyUi->materialCombo);
    m_bodyUi->materialCombo->clear();
    m_bodyUi->materialCombo->addItems(materials);
}

void PropertiesWidget::setBodyState(const BodyState &state)
{
    const QSignalBlocker bSel(m_bodyUi->selectionCombo);
    const QSignalBlocker bMat(m_bodyUi->materialCombo);
    const QSignalBlocker bPx(m_bodyUi->posX);
    const QSignalBlocker bPy(m_bodyUi->posY);
    const QSignalBlocker bPz(m_bodyUi->posZ);
    const QSignalBlocker bRx(m_bodyUi->rotX);
    const QSignalBlocker bRy(m_bodyUi->rotY);
    const QSignalBlocker bRz(m_bodyUi->rotZ);
    const QSignalBlocker bSx(m_bodyUi->scaleX);
    const QSignalBlocker bSy(m_bodyUi->scaleY);
    const QSignalBlocker bSz(m_bodyUi->scaleZ);

    const int selIdx = m_bodyUi->selectionCombo->findText(state.name);
    if (selIdx >= 0) m_bodyUi->selectionCombo->setCurrentIndex(selIdx);

    const int matIdx = m_bodyUi->materialCombo->findText(state.material);
    if (matIdx >= 0) m_bodyUi->materialCombo->setCurrentIndex(matIdx);

    m_bodyUi->posX->setValue(state.transform.position.x);
    m_bodyUi->posY->setValue(state.transform.position.y);
    m_bodyUi->posZ->setValue(state.transform.position.z);
    m_bodyUi->rotX->setValue(state.transform.rotation.x);
    m_bodyUi->rotY->setValue(state.transform.rotation.y);
    m_bodyUi->rotZ->setValue(state.transform.rotation.z);
    m_bodyUi->scaleX->setValue(state.transform.scale.x);
    m_bodyUi->scaleY->setValue(state.transform.scale.y);
    m_bodyUi->scaleZ->setValue(state.transform.scale.z);
}

void PropertiesWidget::setPlaneVisibility(const PlaneVisibility &planes)
{
    const QSignalBlocker bXY(m_bodyUi->planeXY);
    const QSignalBlocker bYZ(m_bodyUi->planeYZ);
    const QSignalBlocker bXZ(m_bodyUi->planeXZ);
    m_bodyUi->planeXY->setChecked(planes.xy);
    m_bodyUi->planeYZ->setChecked(planes.yz);
    m_bodyUi->planeXZ->setChecked(planes.xz);
}

void PropertiesWidget::emitTransform()
{
    Transform t;
    t.position = {m_bodyUi->posX->value(), m_bodyUi->posY->value(), m_bodyUi->posZ->value()};
    t.rotation = {m_bodyUi->rotX->value(), m_bodyUi->rotY->value(), m_bodyUi->rotZ->value()};
    t.scale = {m_bodyUi->scaleX->value(), m_bodyUi->scaleY->value(), m_bodyUi->scaleZ->value()};
    emit transformChanged(t);
}

void PropertiesWidget::emitPlanes()
{
    emit planeVisibilityChanged({
        m_bodyUi->planeXY->isChecked(),
        m_bodyUi->planeYZ->isChecked(),
        m_bodyUi->planeXZ->isChecked()
    });
}

} // namespace ncad
