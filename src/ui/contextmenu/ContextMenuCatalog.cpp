#include "ui/contextmenu/ContextMenuCatalog.h"
#include "core/DesignTypePolicy.h"

namespace ncad {

const QVector<ContextMenuItemSpec> &contextMenuItemsFor(ContextTarget target)
{
    static const QVector<ContextMenuItemSpec> emptyViewport = {
        {QStringLiteral("repeat_last"), QStringLiteral("Repeat Last Command"), false, true},
        {QStringLiteral("create_sketch"), QStringLiteral("Create Sketch"), true},
        {QStringLiteral("command_search"), QStringLiteral("Command Search")},
        {QStringLiteral("fit_all"), QStringLiteral("Fit All"), true},
        {QStringLiteral("home_view"), QStringLiteral("Home View")},
        {QStringLiteral("display_settings"), QStringLiteral("Display Settings")}
    };

    static const QVector<ContextMenuItemSpec> vertex = {
        {QStringLiteral("measure"), QStringLiteral("Measure")},
        {QStringLiteral("create_point"), QStringLiteral("Create Point")},
        {QStringLiteral("select_connected"), QStringLiteral("Select Connected"), true}
    };

    static const QVector<ContextMenuItemSpec> edge = {
        {QStringLiteral("fillet"), QStringLiteral("Fillet")},
        {QStringLiteral("chamfer"), QStringLiteral("Chamfer")},
        {QStringLiteral("measure"), QStringLiteral("Measure"), true},
        {QStringLiteral("create_axis"), QStringLiteral("Create Axis")},
        {QStringLiteral("select_tangent_chain"), QStringLiteral("Select Tangent Chain"), true}
    };

    static const QVector<ContextMenuItemSpec> face = {
        {QStringLiteral("create_sketch"), QStringLiteral("Create Sketch")},
        {QStringLiteral("press_pull"), QStringLiteral("Press Pull")},
        {QStringLiteral("offset_face"), QStringLiteral("Offset Face")},
        {QStringLiteral("delete_face"), QStringLiteral("Delete Face"), true},
        {QStringLiteral("appearance"), QStringLiteral("Appearance"), true},
        {QStringLiteral("measure"), QStringLiteral("Measure")}
    };

    static const QVector<ContextMenuItemSpec> body = {
        {QStringLiteral("rename"), QStringLiteral("Rename")},
        {QStringLiteral("move_copy"), QStringLiteral("Move / Copy")},
        {QStringLiteral("hide_show"), QStringLiteral("Show / Hide"), true},
        {QStringLiteral("isolate"), QStringLiteral("Isolate")},
        {QStringLiteral("create_selection_set"), QStringLiteral("Create Selection Set")},
        {QStringLiteral("physical_material"), QStringLiteral("Physical Material"), true},
        {QStringLiteral("appearance"), QStringLiteral("Appearance")},
        {QStringLiteral("properties"), QStringLiteral("Properties")},
        {QStringLiteral("export"), QStringLiteral("Export"), true},
        {QStringLiteral("remove"), QStringLiteral("Remove / Delete")}
    };

    static const QVector<ContextMenuItemSpec> component = {
        {QStringLiteral("activate"), QStringLiteral("Activate Component")},
        {QStringLiteral("rename"), QStringLiteral("Rename")},
        {QStringLiteral("hide_show"), QStringLiteral("Show / Hide")},
        {QStringLiteral("isolate"), QStringLiteral("Isolate")},
        {QStringLiteral("select_all_children"), QStringLiteral("Select All Children")},
        {QStringLiteral("create_selection_set"), QStringLiteral("Create Selection Set"), true},
        {QStringLiteral("ground_unground"), QStringLiteral("Ground / Unground"), true},
        {QStringLiteral("create_joint"), QStringLiteral("Create Joint")},
        {QStringLiteral("edit_in_place"), QStringLiteral("Edit in Place")},
        {QStringLiteral("move_copy"), QStringLiteral("Move / Copy")},
        {QStringLiteral("properties"), QStringLiteral("Properties"), true},
        {QStringLiteral("suppress_unsuppress"), QStringLiteral("Suppress / Unsuppress")},
        {QStringLiteral("remove"), QStringLiteral("Delete / Remove"), true}
    };

    static const QVector<ContextMenuItemSpec> sketch = {
        {QStringLiteral("edit_sketch"), QStringLiteral("Edit Sketch")},
        {QStringLiteral("rename"), QStringLiteral("Rename")},
        {QStringLiteral("show_dimensions"), QStringLiteral("Show Dimensions"), true},
        {QStringLiteral("export_dxf"), QStringLiteral("Export DXF")},
        {QStringLiteral("hide_show"), QStringLiteral("Hide / Show"), true},
        {QStringLiteral("delete"), QStringLiteral("Delete")}
    };

    static const QVector<ContextMenuItemSpec> meshBody = {
        {QStringLiteral("repair"), QStringLiteral("Repair")},
        {QStringLiteral("reduce"), QStringLiteral("Reduce")},
        {QStringLiteral("convert_mesh"), QStringLiteral("Convert Mesh"), true},
        {QStringLiteral("properties"), QStringLiteral("Properties"), true},
        {QStringLiteral("export"), QStringLiteral("Export")}
    };

    static const QVector<ContextMenuItemSpec> timelineFeature = {
        {QStringLiteral("edit_feature"), QStringLiteral("Edit Feature")},
        {QStringLiteral("edit_sketch"), QStringLiteral("Edit Sketch")},
        {QStringLiteral("rename"), QStringLiteral("Rename")},
        {QStringLiteral("suppress_unsuppress"), QStringLiteral("Suppress / Unsuppress"), true},
        {QStringLiteral("reorder"), QStringLiteral("Reorder Feature")},
        {QStringLiteral("delete"), QStringLiteral("Delete")},
        {QStringLiteral("roll_marker_here"), QStringLiteral("Rollback / Roll Marker Here"), true},
        {QStringLiteral("group_ungroup"), QStringLiteral("Group / Ungroup")},
        {QStringLiteral("show_dependencies"), QStringLiteral("Find Upstream / Downstream Dependencies"), true},
        {QStringLiteral("recompute"), QStringLiteral("Recompute")},
        {QStringLiteral("show_errors"), QStringLiteral("Show Errors")}
    };

    switch (target) {
    case ContextTarget::EmptyViewport: return emptyViewport;
    case ContextTarget::Vertex: return vertex;
    case ContextTarget::Edge: return edge;
    case ContextTarget::Face: return face;
    case ContextTarget::Body: return body;
    case ContextTarget::Component: return component;
    case ContextTarget::Sketch: return sketch;
    case ContextTarget::MeshBody: return meshBody;
    case ContextTarget::TimelineFeature: return timelineFeature;
    }
    return emptyViewport;
}

QVector<ContextMenuItemSpec> contextMenuItemsFor(ContextTarget target, DesignType designType)
{
    QVector<ContextMenuItemSpec> filtered;
    for (const auto &spec : contextMenuItemsFor(target)) {
        if (designType == DesignType::Part &&
            (spec.id == QStringLiteral("activate") || spec.id == QStringLiteral("ground_unground") ||
             spec.id == QStringLiteral("create_joint") || spec.id == QStringLiteral("edit_in_place"))) {
            continue;
        }
        if (designType == DesignType::Assembly &&
            (spec.id == QStringLiteral("create_sketch") || spec.id == QStringLiteral("press_pull") ||
             spec.id == QStringLiteral("fillet") || spec.id == QStringLiteral("chamfer") ||
             spec.id == QStringLiteral("edit_sketch"))) {
            continue;
        }
        if (designType == DesignType::Drawing &&
            (spec.id == QStringLiteral("create_sketch") || spec.id == QStringLiteral("press_pull") ||
             spec.id == QStringLiteral("fillet") || spec.id == QStringLiteral("chamfer") ||
             spec.id == QStringLiteral("create_joint") || spec.id == QStringLiteral("home_view"))) {
            continue;
        }
        filtered.append(spec);
    }
    return filtered;
}

QString contextTargetDisplayName(ContextTarget target)
{
    switch (target) {
    case ContextTarget::EmptyViewport: return QStringLiteral("Viewport");
    case ContextTarget::Vertex: return QStringLiteral("Vertex");
    case ContextTarget::Edge: return QStringLiteral("Edge");
    case ContextTarget::Face: return QStringLiteral("Face");
    case ContextTarget::Body: return QStringLiteral("Body");
    case ContextTarget::Component: return QStringLiteral("Component");
    case ContextTarget::Sketch: return QStringLiteral("Sketch");
    case ContextTarget::MeshBody: return QStringLiteral("Mesh Body");
    case ContextTarget::TimelineFeature: return QStringLiteral("Timeline Feature");
    }
    return QStringLiteral("Viewport");
}

} // namespace ncad
