#pragma once

#include "core/Types.h"

#include <QPoint>
#include <QString>
#include <QVector>

namespace ncad {

struct ContextMenuItemSpec {
    QString id;
    QString label;
    bool separatorBefore = false;
    bool isRepeatLast = false;
};

struct ContextMenuRequest {
    ContextTarget target = ContextTarget::EmptyViewport;
    QString entityName;
    int timelineStep = -1;
    QPoint globalPos;
    bool fromViewport = false;
};

const QVector<ContextMenuItemSpec> &contextMenuItemsFor(ContextTarget target);
QVector<ContextMenuItemSpec> contextMenuItemsFor(ContextTarget target, DesignType designType);
QString contextTargetDisplayName(ContextTarget target);

} // namespace ncad
