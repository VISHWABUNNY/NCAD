#pragma once

#include "core/Types.h"

#include <QString>
#include <QVector>

namespace ncad::policy {

struct CommandAvailability {
    bool allowed = true;
    QString reason;
};

struct ConversionCheck {
    bool allowed = false;
    bool createsLinkedDocument = false;
    QString reason;
};

bool isDesignTabVisible(DesignType designType,
                        WorkspaceMode workspace,
                        RibbonTab tab,
                        ContextualMode contextualMode);

CommandAvailability checkCommandAvailability(DesignType designType,
                                             const QString &commandIdOrLabel);

ConversionCheck checkDesignConversion(DesignType from,
                                      DesignType to,
                                      const QVector<ComponentOccurrence> &components,
                                      const QVector<JointInfo> &joints,
                                      qsizetype bodyCount);

} // namespace ncad::policy
