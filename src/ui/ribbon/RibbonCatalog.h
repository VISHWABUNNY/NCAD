#pragma once

#include "core/Types.h"

#include <QString>
#include <QStringList>
#include <QVector>

namespace ncad {

struct RibbonMenuItemSpec {
    QString id;
    QString label;
    int nodeIndex = -1;
    bool optionalCapability = false;
    QVector<RibbonMenuItemSpec> children;
    QString iconKey;
};

struct RibbonToolSpec {
    QString id;
    QString label;
    QString iconKey;
    QString tooltip;
    int nodeIndex = -1;
    bool highlight = false;
    bool optionalCapability = false;
};

struct RibbonGroupSpec {
    QString id;
    QString title;
    int sourceNodeIndex = -1;
    QVector<RibbonToolSpec> tools;
    QVector<RibbonMenuItemSpec> menuTree;
};

struct RibbonTabSpec {
    RibbonTab tab;
    QString title;
    bool contextual = false;
    QVector<RibbonGroupSpec> groups;
};

struct DrawingTabSpec {
    QString id;
    QString title;
    QVector<RibbonGroupSpec> groups;
};

const QVector<RibbonTabSpec> &ribbonCatalog();
const RibbonTabSpec &ribbonSpecFor(RibbonTab tab);
const QVector<DrawingTabSpec> &drawingCatalog();

} // namespace ncad
