#include "ui/icons/MenuIcons.h"
#include "ui_MenuIconCatalog.h"

#include <QAction>
#include <QHash>
#include <QStringList>
#include <QVector>
#include <QWidget>

namespace ncad::menu_icons {

QIcon iconFor(const QString &key)
{
    // QIcons are implicitly shared. Read the Designer action icons once,
    // then destroy the temporary form; no extra widget is shown.
    static const QHash<QString, QIcon> icons = [] {
        QWidget form;
        Ui::MenuIconCatalog ui;
        ui.setupUi(&form);
        QHash<QString, QIcon> result;
        for (const QAction *action : form.findChildren<QAction *>()) {
            if (action->objectName().startsWith(QStringLiteral("icon_"))) {
                result.insert(action->objectName().mid(5), action->icon());
            }
        }
        return result;
    }();
    return icons.value(key, icons.value(QStringLiteral("generic_tool")));
}

QString keyForLabel(const QString &label, const QString &fallback)
{
    const QString l = label.toLower();
    // More specific operations precede broader families. Variants that
    // describe parameters inherit their parent command's icon.
    static const QVector<QPair<QString, QStringList>> rules = {
        {QStringLiteral("boundary_fill"), {QStringLiteral("boundary fill")}},
        {QStringLiteral("bounding_solid"), {QStringLiteral("bounding solid")}},
        {QStringLiteral("fluid_volume"), {QStringLiteral("fluid volume")}},
        {QStringLiteral("find_features"), {QStringLiteral("find feature"), QStringLiteral("find dependencies")}},
        {QStringLiteral("sketch"), {QStringLiteral("sketch")}},
        {QStringLiteral("derive"), {QStringLiteral("derive")}},
        {QStringLiteral("extrude"), {QStringLiteral("extrude"), QStringLiteral("flange"), QStringLiteral("boss"), QStringLiteral("pad")}},
        {QStringLiteral("revolve"), {QStringLiteral("revolve")}},
        {QStringLiteral("sweep"), {QStringLiteral("sweep")}},
        {QStringLiteral("loft"), {QStringLiteral("loft")}},
        {QStringLiteral("rib"), {QStringLiteral("rib")}},
        {QStringLiteral("web"), {QStringLiteral("web")}},
        {QStringLiteral("emboss"), {QStringLiteral("emboss")}},
        {QStringLiteral("hole"), {QStringLiteral("hole"), QStringLiteral("drill")}},
        {QStringLiteral("thread"), {QStringLiteral("thread")}},
        {QStringLiteral("primitives"), {QStringLiteral("primitive"), QStringLiteral("sphere"), QStringLiteral("cylinder"), QStringLiteral("cone"), QStringLiteral("torus"), QStringLiteral("box")}},
        {QStringLiteral("pattern"), {QStringLiteral("pattern"), QStringLiteral("snap")}},
        {QStringLiteral("mirror"), {QStringLiteral("mirror"), QStringLiteral("symmetry")}},
        {QStringLiteral("thicken"), {QStringLiteral("thicken")}},
        {QStringLiteral("press_pull"), {QStringLiteral("press pull"), QStringLiteral("offset face"), QStringLiteral("edit form"), QStringLiteral("offset")}},
        {QStringLiteral("fillet"), {QStringLiteral("fillet"), QStringLiteral("chamfer"), QStringLiteral("smooth"), QStringLiteral("blend")}},
        {QStringLiteral("shell"), {QStringLiteral("shell"), QStringLiteral("draft"), QStringLiteral("heal"), QStringLiteral("repair"), QStringLiteral("transparent")}},
        {QStringLiteral("combine"), {QStringLiteral("combine"), QStringLiteral("stitch"), QStringLiteral("merge"), QStringLiteral("join"), QStringLiteral("boolean")}},
        {QStringLiteral("split"), {QStringLiteral("split"), QStringLiteral("trim"), QStringLiteral("separate"), QStringLiteral("subdivide"), QStringLiteral("rip")}},
        {QStringLiteral("move"), {QStringLiteral("move"), QStringLiteral("align"), QStringLiteral("copy")}},
        {QStringLiteral("joint"), {QStringLiteral("joint"), QStringLiteral("constraint"), QStringLiteral("mate")}},
        {QStringLiteral("config_table"), {QStringLiteral("table"), QStringLiteral("bill of materials"), QStringLiteral("bom")}},
        {QStringLiteral("configure"), {QStringLiteral("configure"), QStringLiteral("settings"), QStringLiteral("properties"), QStringLiteral("preference")}},
        {QStringLiteral("parameters"), {QStringLiteral("parameter"), QStringLiteral("material"), QStringLiteral("script"), QStringLiteral("macro")}},
        {QStringLiteral("rules"), {QStringLiteral("rule"), QStringLiteral("validate"), QStringLiteral("diagnostic"), QStringLiteral("check")}},
        {QStringLiteral("offset_plane"), {QStringLiteral("plane"), QStringLiteral("axis"), QStringLiteral("coordinate"), QStringLiteral("point")}},
        {QStringLiteral("measure"), {QStringLiteral("measure"), QStringLiteral("distance"), QStringLiteral("clearance"), QStringLiteral("dimension")}},
        {QStringLiteral("section"), {QStringLiteral("section"), QStringLiteral("analysis"), QStringLiteral("interference"), QStringLiteral("zebra"), QStringLiteral("curvature")}},
        {QStringLiteral("canvas"), {QStringLiteral("canvas"), QStringLiteral("decal"), QStringLiteral("image"), QStringLiteral("screenshot")}},
        {QStringLiteral("export"), {QStringLiteral("export"), QStringLiteral("send to")}},
        {QStringLiteral("insert_mesh"), {QStringLiteral("mesh"), QStringLiteral("tessellate"), QStringLiteral("print")}},
        {QStringLiteral("delete"), {QStringLiteral("delete"), QStringLiteral("remove")}},
        {QStringLiteral("eye"), {QStringLiteral("show"), QStringLiteral("hide"), QStringLiteral("visibility")}},
        {QStringLiteral("select"), {QStringLiteral("select"), QStringLiteral("isolate"), QStringLiteral("pick")}},
        {QStringLiteral("component"), {QStringLiteral("component"), QStringLiteral("body")}},
        {QStringLiteral("repeat"), {QStringLiteral("repeat"), QStringLiteral("rollback")}},
        {QStringLiteral("sync"), {QStringLiteral("recompute"), QStringLiteral("refresh"), QStringLiteral("synchronize")}},
        {QStringLiteral("search"), {QStringLiteral("search"), QStringLiteral("find")}},
        {QStringLiteral("home"), {QStringLiteral("home view")}},
        {QStringLiteral("fit"), {QStringLiteral("fit")}},
        {QStringLiteral("finish"), {QStringLiteral("finish"), QStringLiteral("confirm")}},
        {QStringLiteral("configure"), {QStringLiteral("edit"), QStringLiteral("rename"), QStringLiteral("appearance")}}
    };
    for (const auto &rule : rules) {
        for (const auto &term : rule.second) {
            // Prevent incidental matches (e.g. "describe" matching "rib").
            if (term == QStringLiteral("rib") || term == QStringLiteral("web")) {
                if (l == term || l.startsWith(term + QLatin1Char(' '))) return rule.first;
            } else if (l.contains(term)) {
                return rule.first;
            }
        }
    }
    return fallback;
}

} // namespace ncad::menu_icons
