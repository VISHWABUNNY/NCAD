#include "ui/ribbon/RibbonCatalog.h"
#include "ui/ribbon/Section3Catalog.h"
#include "ui/icons/MenuIcons.h"

#include <QSet>

namespace ncad {

namespace {

QString inferIconKey(const QString &label, const QString &groupTitle)
{
    const QString l = label.toLower();
    const QString g = groupTitle.toLower();

    if (l.contains(QStringLiteral("sketch"))) return QStringLiteral("sketch");
    if (l.contains(QStringLiteral("extrude")) || l.contains(QStringLiteral("flange")) || l.contains(QStringLiteral("boss")) || l.contains(QStringLiteral("pad"))) return QStringLiteral("extrude");
    if (l.contains(QStringLiteral("revolve"))) return QStringLiteral("revolve");
    if (l.contains(QStringLiteral("hole")) || l.contains(QStringLiteral("quadball")) || l.contains(QStringLiteral("sphere"))) return QStringLiteral("hole");
    if (l.contains(QStringLiteral("pattern")) || l.contains(QStringLiteral("snap"))) return QStringLiteral("pattern");
    if (l.contains(QStringLiteral("press pull")) || l.contains(QStringLiteral("edit form")) || l.contains(QStringLiteral("offset"))) return QStringLiteral("press_pull");
    if (l.contains(QStringLiteral("fillet")) || l.contains(QStringLiteral("chamfer")) || l.contains(QStringLiteral("unfold")) || l.contains(QStringLiteral("blend")) || l.contains(QStringLiteral("smooth")) || l.contains(QStringLiteral("reverse"))) return QStringLiteral("fillet");
    if (l.contains(QStringLiteral("shell")) || l.contains(QStringLiteral("draft")) || l.contains(QStringLiteral("thicken")) || l.contains(QStringLiteral("heal")) || l.contains(QStringLiteral("repair"))) return QStringLiteral("shell");
    if (l.contains(QStringLiteral("combine")) || l.contains(QStringLiteral("stitch")) || l.contains(QStringLiteral("merge")) || l.contains(QStringLiteral("join")) || l.contains(QStringLiteral("boolean"))) return QStringLiteral("combine");
    if (l.contains(QStringLiteral("split")) || l.contains(QStringLiteral("trim")) || l.contains(QStringLiteral("separate")) || l.contains(QStringLiteral("subdivide")) || l.contains(QStringLiteral("flat pattern")) || l.contains(QStringLiteral("rip"))) return QStringLiteral("split");
    if (l.contains(QStringLiteral("move")) || l.contains(QStringLiteral("bridge")) || l.contains(QStringLiteral("align")) || l.contains(QStringLiteral("drive"))) return QStringLiteral("move");
    if (l.contains(QStringLiteral("parameter")) || l.contains(QStringLiteral("compute")) || l.contains(QStringLiteral("api")) || l.contains(QStringLiteral("script")) || l.contains(QStringLiteral("material")) || l.contains(QStringLiteral("macro"))) return QStringLiteral("parameters");
    if (l.contains(QStringLiteral("joint")) || l.contains(QStringLiteral("constraint")) || l.contains(QStringLiteral("mate"))) return QStringLiteral("joint");
    if (l.contains(QStringLiteral("component")) || l.contains(QStringLiteral("tessellate")) || l.contains(QStringLiteral("box")) || l.contains(QStringLiteral("insert cad"))) return QStringLiteral("component");
    if (l.contains(QStringLiteral("mirror")) || l.contains(QStringLiteral("symmetry"))) return QStringLiteral("mirror");
    if (l.contains(QStringLiteral("config table")) || l.contains(QStringLiteral("bom")) || l.contains(QStringLiteral("table")) || l.contains(QStringLiteral("bill"))) return QStringLiteral("config_table");
    if (l.contains(QStringLiteral("configure")) || l.contains(QStringLiteral("settings")) || l.contains(QStringLiteral("properties")) || l.contains(QStringLiteral("document")) || l.contains(QStringLiteral("template"))) return QStringLiteral("configure");
    if (l.contains(QStringLiteral("rule")) || l.contains(QStringLiteral("validate")) || l.contains(QStringLiteral("check")) || l.contains(QStringLiteral("advice")) || l.contains(QStringLiteral("diagnostic")) || l.contains(QStringLiteral("add-in"))) return QStringLiteral("rules");
    if (l.contains(QStringLiteral("plane")) || l.contains(QStringLiteral("coordinate")) || l.contains(QStringLiteral("axes")) || l.contains(QStringLiteral("axis"))) return QStringLiteral("offset_plane");
    if (l.contains(QStringLiteral("measure")) || l.contains(QStringLiteral("distance")) || l.contains(QStringLiteral("clearance")) || l.contains(QStringLiteral("statistics"))) return QStringLiteral("measure");
    if (l.contains(QStringLiteral("section")) || l.contains(QStringLiteral("analysis")) || l.contains(QStringLiteral("interference")) || l.contains(QStringLiteral("zebra")) || l.contains(QStringLiteral("curvature")) || l.contains(QStringLiteral("deviation"))) return QStringLiteral("section");
    if (l.contains(QStringLiteral("canvas")) || l.contains(QStringLiteral("decal")) || l.contains(QStringLiteral("image")) || l.contains(QStringLiteral("svg")) || l.contains(QStringLiteral("dxf"))) return QStringLiteral("canvas");
    if (l.contains(QStringLiteral("mesh")) || l.contains(QStringLiteral("print")) || l.contains(QStringLiteral("export")) || l.contains(QStringLiteral("handoff")) || l.contains(QStringLiteral("send to"))) return QStringLiteral("insert_mesh");
    if (l.contains(QStringLiteral("select")) || l.contains(QStringLiteral("pick"))) return QStringLiteral("select");

    if (g.contains(QStringLiteral("construct"))) return QStringLiteral("offset_plane");
    if (g.contains(QStringLiteral("inspect")) || g.contains(QStringLiteral("validation"))) return QStringLiteral("measure");
    if (g.contains(QStringLiteral("insert"))) return QStringLiteral("canvas");
    if (g.contains(QStringLiteral("select"))) return QStringLiteral("select");
    if (g.contains(QStringLiteral("configure")) || g.contains(QStringLiteral("rules"))) return QStringLiteral("configure");
    if (g.contains(QStringLiteral("assemble"))) return QStringLiteral("joint");
    if (g.contains(QStringLiteral("modify")) || g.contains(QStringLiteral("repair"))) return QStringLiteral("fillet");
    if (g.contains(QStringLiteral("create"))) return QStringLiteral("extrude");
    return QStringLiteral("generic_tool");
}

QString cleanGroupTitle(const QString &raw)
{
    const int paren = raw.indexOf(QLatin1Char('('));
    QString base = (paren > 0) ? raw.left(paren) : raw;
    return base.trimmed().toUpper();
}

int maxPinnedToolsForGroup(const QString &groupTitle, int groupCount)
{
    if (groupTitle == QStringLiteral("SELECT")) return 1;
    if (groupTitle == QStringLiteral("CONSTRUCT")) return 1;
    if (groupTitle == QStringLiteral("INSPECT")) return 2;
    if (groupTitle == QStringLiteral("INSERT")) return 2;
    if (groupTitle == QStringLiteral("CREATE")) return groupCount > 6 ? 5 : 6;
    if (groupTitle == QStringLiteral("MODIFY")) return groupCount > 6 ? 6 : 6;
    if (groupTitle == QStringLiteral("FINISH SKETCH") || groupTitle == QStringLiteral("FINISH FORM")) return 2;
    return groupCount > 6 ? 3 : 4;
}

// Keep command submenus browsable (depth <= 2 below group = command -> variants),
// while leaf parameter options open inside the §3.16 Command Dialog instead of
// exploding dropdown menus to 6+ levels deep.
RibbonMenuItemSpec buildMenuItem(int nodeIdx, int remainingDepth, const QString &fallbackKey)
{
    const auto &n = section3::nodeAt(nodeIdx);
    RibbonMenuItemSpec item;
    item.id = QString::fromUtf8(n.id);
    item.label = QString::fromUtf8(n.label);
    item.nodeIndex = nodeIdx;
    item.optionalCapability = n.optionalCapability;
    item.iconKey = menu_icons::keyForLabel(item.label, fallbackKey);

    if (remainingDepth > 0) {
        const auto children = section3::childrenOf(nodeIdx);
        for (int ch : children) {
            const auto &cn = section3::nodeAt(ch);
            // If child itself has children, treat it as a submenu node.
            if (cn.childCount > 0) {
                item.children.append(buildMenuItem(ch, remainingDepth - 1, item.iconKey));
            }
        }
    }
    return item;
}

QVector<RibbonGroupSpec> buildGroupsForTab(const section3::TabEntry &entry)
{
    QVector<RibbonGroupSpec> groups;
    const auto rawGroups = section3::childrenOf(entry.rootNodeIndex);
    const int groupCount = rawGroups.size();

    for (int rawGrpIdx : rawGroups) {
        const auto &rawNode = section3::nodeAt(rawGrpIdx);
        const int resolvedIdx = section3::resolveSharedGroupIndex(rawGrpIdx);
        const QString title = cleanGroupTitle(QString::fromUtf8(rawNode.label));

        RibbonGroupSpec grp;
        grp.id = QString::fromUtf8(rawNode.id);
        grp.title = title;
        grp.sourceNodeIndex = resolvedIdx;

        // Collect all commands from the resolved (canonical shared) group node.
        QVector<int> cmdIndices = section3::childrenOf(resolvedIdx);
        // Merge any tab-specific extensions (e.g. Sketch-specific INSPECT, Mesh-specific SELECT).
        if (resolvedIdx != rawGrpIdx) {
            for (int extIdx : section3::childrenOf(rawGrpIdx)) {
                cmdIndices.append(extIdx);
            }
        }

        // Build full menu tree for the dropdown.
        for (int cmdIdx : cmdIndices) {
            grp.menuTree.append(buildMenuItem(cmdIdx, 2, inferIconKey(QString(), title)));
        }

        // Pick curated top pinned icon buttons for the ribbon strip (keeping layout compact & crisp).
        const int limit = maxPinnedToolsForGroup(title, groupCount);
        QSet<QString> pinnedLabels;
        auto addTool = [&](int cmdIdx, bool highlight = false) {
            const auto &cn = section3::nodeAt(cmdIdx);
            const QString label = QString::fromUtf8(cn.label);
            if (pinnedLabels.contains(label)) return;
            pinnedLabels.insert(label);

            RibbonToolSpec tool;
            tool.id = QString::fromUtf8(cn.id);
            tool.label = label;
            tool.iconKey = inferIconKey(label, title);
            tool.tooltip = cn.optionalCapability
                ? QStringLiteral("%1 (Optional — kernel/translator validation required)").arg(label)
                : label;
            tool.nodeIndex = cmdIdx;
            tool.highlight = highlight;
            tool.optionalCapability = cn.optionalCapability;
            grp.tools.append(tool);
        };

        if (title == QStringLiteral("SELECT")) {
            // Keep Window Selection highlighted like the original Fusion ribbon.
            bool added = false;
            for (int cmdIdx : cmdIndices) {
                for (int sub : section3::childrenOf(cmdIdx)) {
                    if (QString::fromUtf8(section3::nodeAt(sub).label).contains(QStringLiteral("Window Selection"), Qt::CaseInsensitive)) {
                        addTool(sub, true);
                        added = true;
                        break;
                    }
                }
                if (added) break;
            }
            if (!added && !cmdIndices.isEmpty()) {
                addTool(cmdIndices.first(), true);
            }
        } else if (entry.tab == RibbonTab::Solid && title == QStringLiteral("CREATE")) {
            for (const char *want : {"Create Sketch", "Extrude", "Revolve", "Hole", "Pattern"}) {
                for (int cmdIdx : cmdIndices) {
                    if (QString::fromUtf8(section3::nodeAt(cmdIdx).label).compare(QString::fromUtf8(want), Qt::CaseInsensitive) == 0) {
                        addTool(cmdIdx);
                        break;
                    }
                }
            }
        } else if (entry.tab == RibbonTab::Solid && title == QStringLiteral("MODIFY")) {
            for (const char *want : {"Press Pull", "Fillet", "Shell", "Combine", "Split Body", "Move / Copy", "Change Parameters"}) {
                for (int cmdIdx : cmdIndices) {
                    if (QString::fromUtf8(section3::nodeAt(cmdIdx).label).compare(QString::fromUtf8(want), Qt::CaseInsensitive) == 0) {
                        addTool(cmdIdx);
                        break;
                    }
                }
            }
        } else {
            for (int cmdIdx : cmdIndices) {
                if (grp.tools.size() >= limit) break;
                addTool(cmdIdx);
            }
        }

        groups.append(grp);
    }

    return groups;
}

} // namespace

const QVector<RibbonTabSpec> &ribbonCatalog()
{
    static const QVector<RibbonTabSpec> catalog = []() {
        QVector<RibbonTabSpec> out;
        const auto &tabs = section3::designTabs();
        out.reserve(tabs.size());
        for (const auto &entry : tabs) {
            RibbonTabSpec spec;
            spec.tab = entry.tab;
            spec.title = QString::fromUtf8(entry.title);
            spec.contextual = entry.contextual;
            spec.groups = buildGroupsForTab(entry);
            out.append(spec);
        }
        return out;
    }();
    return catalog;
}

const RibbonTabSpec &ribbonSpecFor(RibbonTab tab)
{
    const auto &catalog = ribbonCatalog();
    for (const auto &spec : catalog) {
        if (spec.tab == tab) {
            return spec;
        }
    }
    return catalog.first();
}

const QVector<DrawingTabSpec> &drawingCatalog()
{
    static const QVector<DrawingTabSpec> tabs = []() {
        auto makeTool = [](const QString &id, const QString &label, const QString &iconKey, bool highlight = false) {
            return RibbonToolSpec{id, label, iconKey, label, -1, highlight, false};
        };
        auto makeItem = [](const QString &id, const QString &label, const QString &iconKey) {
            return RibbonMenuItemSpec{id, label, -1, false, {}, iconKey};
        };
        return QVector<DrawingTabSpec>{
            {
                QStringLiteral("drawing.views"),
                QStringLiteral("DRAWING VIEWS"),
                {
                    {
                        QStringLiteral("drawing.views.create"),
                        QStringLiteral("CREATE"),
                        -1,
                        {
                            makeTool(QStringLiteral("base_view"), QStringLiteral("Base View"), QStringLiteral("view"), true),
                            makeTool(QStringLiteral("projected_view"), QStringLiteral("Projected View"), QStringLiteral("viewports")),
                            makeTool(QStringLiteral("section_view"), QStringLiteral("Section View"), QStringLiteral("section")),
                            makeTool(QStringLiteral("detail_view"), QStringLiteral("Detail View"), QStringLiteral("zoom")),
                            makeTool(QStringLiteral("new_sheet"), QStringLiteral("New Sheet"), QStringLiteral("drawing"))
                        },
                        {
                            makeItem(QStringLiteral("base_view"), QStringLiteral("Base View"), QStringLiteral("view")),
                            makeItem(QStringLiteral("projected_view"), QStringLiteral("Projected View"), QStringLiteral("viewports")),
                            makeItem(QStringLiteral("section_view"), QStringLiteral("Section View"), QStringLiteral("section")),
                            makeItem(QStringLiteral("detail_view"), QStringLiteral("Detail View"), QStringLiteral("zoom")),
                            makeItem(QStringLiteral("new_sheet"), QStringLiteral("New Sheet"), QStringLiteral("drawing"))
                        }
                    },
                    {
                        QStringLiteral("drawing.views.modify"),
                        QStringLiteral("MODIFY"),
                        -1,
                        {
                            makeTool(QStringLiteral("move"), QStringLiteral("Move / Copy"), QStringLiteral("move")),
                            makeTool(QStringLiteral("line"), QStringLiteral("Line"), QStringLiteral("sketch")),
                            makeTool(QStringLiteral("2-point rectangle"), QStringLiteral("2-Point Rectangle"), QStringLiteral("primitives"))
                        },
                        {
                            makeItem(QStringLiteral("move"), QStringLiteral("Move / Copy"), QStringLiteral("move")),
                            makeItem(QStringLiteral("line"), QStringLiteral("Line"), QStringLiteral("sketch")),
                            makeItem(QStringLiteral("2-point rectangle"), QStringLiteral("2-Point Rectangle"), QStringLiteral("primitives"))
                        }
                    }
                }
            },
            {
                QStringLiteral("drawing.dimensions"),
                QStringLiteral("DIMENSIONS"),
                {
                    {
                        QStringLiteral("drawing.dimensions.dim"),
                        QStringLiteral("DIMENSIONS"),
                        -1,
                        {
                            makeTool(QStringLiteral("measure"), QStringLiteral("Measure"), QStringLiteral("measure"), true),
                            makeTool(QStringLiteral("linear_dimension"), QStringLiteral("Linear Dimension"), QStringLiteral("measure")),
                            makeTool(QStringLiteral("radial_dimension"), QStringLiteral("Radial Dimension"), QStringLiteral("measure")),
                            makeTool(QStringLiteral("angular_dimension"), QStringLiteral("Angular Dimension"), QStringLiteral("measure"))
                        },
                        {
                            makeItem(QStringLiteral("measure"), QStringLiteral("Measure"), QStringLiteral("measure")),
                            makeItem(QStringLiteral("linear_dimension"), QStringLiteral("Linear Dimension"), QStringLiteral("measure")),
                            makeItem(QStringLiteral("radial_dimension"), QStringLiteral("Radial Dimension"), QStringLiteral("measure")),
                            makeItem(QStringLiteral("angular_dimension"), QStringLiteral("Angular Dimension"), QStringLiteral("measure"))
                        }
                    }
                }
            },
            {
                QStringLiteral("drawing.annotations"),
                QStringLiteral("ANNOTATIONS"),
                {
                    {
                        QStringLiteral("drawing.annotations.text"),
                        QStringLiteral("TEXT & SYMBOLS"),
                        -1,
                        {
                            makeTool(QStringLiteral("note"), QStringLiteral("Note"), QStringLiteral("sketch")),
                            makeTool(QStringLiteral("leader"), QStringLiteral("Leader"), QStringLiteral("move")),
                            makeTool(QStringLiteral("surface_texture"), QStringLiteral("Surface Texture"), QStringLiteral("rules")),
                            makeTool(QStringLiteral("datum"), QStringLiteral("Datum"), QStringLiteral("offset_plane"))
                        },
                        {
                            makeItem(QStringLiteral("note"), QStringLiteral("Note"), QStringLiteral("sketch")),
                            makeItem(QStringLiteral("leader"), QStringLiteral("Leader"), QStringLiteral("move")),
                            makeItem(QStringLiteral("surface_texture"), QStringLiteral("Surface Texture"), QStringLiteral("rules")),
                            makeItem(QStringLiteral("weld"), QStringLiteral("Weld"), QStringLiteral("combine")),
                            makeItem(QStringLiteral("datum"), QStringLiteral("Datum"), QStringLiteral("offset_plane"))
                        }
                    },
                    {
                        QStringLiteral("drawing.annotations.sketch"),
                        QStringLiteral("2D GEOMETRY"),
                        -1,
                        {
                            makeTool(QStringLiteral("line"), QStringLiteral("Line"), QStringLiteral("sketch")),
                            makeTool(QStringLiteral("center diameter circle"), QStringLiteral("Center Diameter Circle"), QStringLiteral("hole"))
                        },
                        {
                            makeItem(QStringLiteral("line"), QStringLiteral("Line"), QStringLiteral("sketch")),
                            makeItem(QStringLiteral("2-point rectangle"), QStringLiteral("2-Point Rectangle"), QStringLiteral("primitives")),
                            makeItem(QStringLiteral("center diameter circle"), QStringLiteral("Center Diameter Circle"), QStringLiteral("hole"))
                        }
                    }
                }
            },
            {
                QStringLiteral("drawing.tables"),
                QStringLiteral("TABLES"),
                {
                    {
                        QStringLiteral("drawing.tables.bom"),
                        QStringLiteral("TABLES"),
                        -1,
                        {
                            makeTool(QStringLiteral("parts_list"), QStringLiteral("Parts List"), QStringLiteral("config_table"), true),
                            makeTool(QStringLiteral("title_block"), QStringLiteral("Title Block"), QStringLiteral("configure"))
                        },
                        {
                            makeItem(QStringLiteral("parts_list"), QStringLiteral("Parts List"), QStringLiteral("config_table")),
                            makeItem(QStringLiteral("title_block"), QStringLiteral("Title Block"), QStringLiteral("configure"))
                        }
                    }
                }
            },
            {
                QStringLiteral("drawing.output"),
                QStringLiteral("DRAWING OUTPUT"),
                {
                    {
                        QStringLiteral("drawing.output.export"),
                        QStringLiteral("OUTPUT"),
                        -1,
                        {
                            makeTool(QStringLiteral("export_dxf"), QStringLiteral("Export DXF"), QStringLiteral("insert_mesh"), true),
                            makeTool(QStringLiteral("export_pdf"), QStringLiteral("Export PDF"), QStringLiteral("drawing"))
                        },
                        {
                            makeItem(QStringLiteral("export_dxf"), QStringLiteral("Export DXF"), QStringLiteral("insert_mesh")),
                            makeItem(QStringLiteral("export_pdf"), QStringLiteral("Export PDF"), QStringLiteral("drawing"))
                        }
                    }
                }
            }
        };
    }();
    return tabs;
}

} // namespace ncad
