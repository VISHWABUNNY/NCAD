#pragma once

#include "core/Types.h"

#include <QString>
#include <QVector>

namespace ncad::section3 {

// Complete, verbatim Section 3 Design Workspace command & dialog hierarchy
// parsed directly from doc/NEE_CAD_Section_3_Complete_Toolbar_Mind_Map.md.
// Every command is registered once with a stable canonical ID; shared menus
// (ASSEMBLE, CONFIGURE, CONSTRUCT, INSPECT, INSERT, SELECT) are reused by
// node index rather than duplicated.
struct Node {
    int parentIndex;
    int depth;
    const char *label;
    const char *id;
    bool optionalCapability;
    int firstChildOffset;
    int childCount;
};

struct TabEntry {
    RibbonTab tab;
    const char *title;
    const char *section;
    bool contextual;
    int rootNodeIndex;
};

int nodeCount();
const Node &nodeAt(int index);
QVector<int> childrenOf(int index);
int findNodeById(const QString &id);
int findNodeByLabelInTab(RibbonTab tab, const QString &label);
int findNodeByLabelAnywhere(const QString &label);

// Resolves shared group references like "CONSTRUCT (shared: §3.13)" to their
// canonical shared definition node index. Returns nodeIndex itself if not shared.
int resolveSharedGroupIndex(int nodeIndex);

// Returns all Section 3.1 – 3.16 root indices by section key (e.g. "3.1", "3.13", "3.15", "3.16").
QVector<int> sectionRootIndices(const QString &sectionKey);

const QVector<TabEntry> &designTabs();
const TabEntry &tabEntryFor(RibbonTab tab);

// Deduplicated flat list of every executable command across all tabs & shared menus
// for Command Search (Section 3.1 / 3.16).
QVector<CommandDescriptor> allCommandDescriptors();

// Human-readable breadcrumb path for a node (e.g. "SOLID / CREATE / Extrude").
QString breadcrumbFor(int nodeIndex);

} // namespace ncad::section3
