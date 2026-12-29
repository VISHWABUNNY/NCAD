#pragma once

#include "core/Types.h"

#include <QDialog>

class QComboBox;
class QLabel;

namespace ncad {

class NewDesignDialog final : public QDialog {
    Q_OBJECT
public:
    explicit NewDesignDialog(QWidget *parent = nullptr,
                             const QString &initialDesignType = QStringLiteral("Part Design"));

    [[nodiscard]] DocumentCreationOptions documentOptions() const;
    void setDefaultUnits(const QString &units);

private:
    void setSelectedDesign(const QString &designType, const QString &description);

    QLabel *m_designTitle = nullptr;
    QLabel *m_designDescription = nullptr;
    QComboBox *m_unitsCombo = nullptr;
    QString m_selectedDesignType;
};

} // namespace ncad
