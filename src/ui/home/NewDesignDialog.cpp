#include "ui/home/NewDesignDialog.h"
#include "ui_NewDesignDialog.h"

#include <QButtonGroup>
#include <QAbstractButton>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QVariant>

namespace ncad {

NewDesignDialog::NewDesignDialog(QWidget *parent, const QString &initialDesignType)
    : QDialog(parent, Qt::Dialog | Qt::FramelessWindowHint)
{
    Ui::NewDesignDialog form;
    form.setupUi(this);
    m_designTitle = form.designDetailTitle;
    m_designDescription = form.designDescription;
    m_unitsCombo = form.unitCombo;
    m_unitsCombo->setItemData(0, QStringLiteral("mm"));
    m_unitsCombo->setItemData(1, QStringLiteral("cm"));
    m_unitsCombo->setItemData(2, QStringLiteral("m"));
    m_unitsCombo->setItemData(3, QStringLiteral("in"));

    // Form-authored design cards carry stable designType and description properties.
    QAbstractButton *initial = form.partCard;
    for (QAbstractButton *card : form.cardGroup->buttons()) {
        const QString type = card->property("designType").toString();
        if (type == initialDesignType) initial = card;
        connect(card, &QAbstractButton::clicked, this, [this, card]() {
            setSelectedDesign(card->property("designType").toString(),
                              card->property("designDescription").toString());
        });
    }
    initial->setChecked(true);
    setSelectedDesign(initial->property("designType").toString(),
                      initial->property("designDescription").toString());

    connect(form.dialogClose, &QToolButton::clicked, this, &QDialog::reject);
    connect(form.cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(form.createButton, &QPushButton::clicked, this, &QDialog::accept);
}

void NewDesignDialog::setDefaultUnits(const QString &units)
{
    const int index = m_unitsCombo->findData(units);
    if (index >= 0) m_unitsCombo->setCurrentIndex(index);
}

DocumentCreationOptions NewDesignDialog::documentOptions() const
{
    return {m_selectedDesignType, m_unitsCombo->currentData().toString()};
}

void NewDesignDialog::setSelectedDesign(const QString &designType, const QString &description)
{
    m_selectedDesignType = designType;
    m_designTitle->setText(designType);
    m_designDescription->setText(description);
}

} // namespace ncad
