#include "core/DesignTypePolicy.h"

namespace ncad::policy {

namespace {

bool matchesAny(const QString &key, std::initializer_list<const char *> names)
{
    for (const char *n : names) {
        if (key == QString::fromUtf8(n)) return true;
    }
    return false;
}

} // namespace

bool isDesignTabVisible(DesignType designType,
                        WorkspaceMode workspace,
                        RibbonTab tab,
                        ContextualMode contextualMode)
{
    if (workspace == WorkspaceMode::Drawing || designType == DesignType::Drawing) {
        return false;
    }

    if (tab == RibbonTab::Sketch) {
        if (designType == DesignType::Assembly) return false;
        return contextualMode == ContextualMode::SketchEdit;
    }
    if (tab == RibbonTab::Form) {
        if (designType == DesignType::Assembly) return false;
        return contextualMode == ContextualMode::FormEdit;
    }

    switch (designType) {
    case DesignType::Part:
        return tab != RibbonTab::Assembly;
    case DesignType::Assembly:
        return tab == RibbonTab::Assembly ||
               tab == RibbonTab::Manage ||
               tab == RibbonTab::Utilities ||
               tab == RibbonTab::Automation ||
               tab == RibbonTab::Spectrum;
    case DesignType::Hybrid:
        return true;
    case DesignType::Drawing:
        return false;
    }
    return true;
}

CommandAvailability checkCommandAvailability(DesignType designType,
                                             const QString &commandIdOrLabel)
{
    const QString key = commandIdOrLabel.trimmed().toLower();
    if (key.isEmpty()) return {true, {}};

    // Always allowed navigation/inspection (except 3D orbit in 2D Drawing)
    if (matchesAny(key, {"select", "window selection", "pan", "zoom", "measure",
                         "bounding box", "properties", "fit", "fit all", "home view",
                         "command search"})) {
        return {true, {}};
    }
    if (matchesAny(key, {"orbit", "free orbit", "constrained orbit"})) {
        if (designType == DesignType::Drawing) {
            return {false, QStringLiteral("3D Orbit is disabled in 2D Drawing documents.")};
        }
        return {true, {}};
    }

    // 2D Sketch geometry (Part, Hybrid, and Drawing 2D sketches)
    if (matchesAny(key, {"line", "2-point rectangle", "rectangle",
                         "center diameter circle", "circle", "3-point arc"})) {
        if (designType == DesignType::Assembly) {
            return {false, QStringLiteral("Sketch geometry is disabled in default Assembly Design. Convert to Hybrid Design or edit a Part.")};
        }
        return {true, {}};
    }

    if (matchesAny(key, {"create sketch", "sketch", "edit sketch", "finish sketch", "cancel sketch"})) {
        if (designType == DesignType::Assembly) {
            return {false, QStringLiteral("Create Sketch is disabled in default Assembly Design. Convert to Hybrid Design or open a Part.")};
        }
        return {true, {}};
    }

    // Solid / part modelling features
    if (matchesAny(key, {"box", "create box", "cylinder", "sphere", "torus",
                         "extrude", "revolve", "sweep", "loft", "hole", "fillet",
                         "chamfer", "shell", "combine", "boolean", "split",
                         "split body", "press pull", "body pattern", "mirror"})) {
        if (designType == DesignType::Assembly) {
            return {false, QStringLiteral("Part modelling commands are disabled in default Assembly Design. Convert to Hybrid Design to model directly.")};
        }
        if (designType == DesignType::Drawing) {
            return {false, QStringLiteral("3D modelling commands are unavailable in Drawing documents.")};
        }
        return {true, {}};
    }

    // Internal component creation (Hybrid only)
    if (matchesAny(key, {"new component", "create component", "create internal component", "new_component"})) {
        if (designType == DesignType::Part) {
            return {false, QStringLiteral("Part Design supports one part only. Convert to Assembly or Hybrid Design to add components.")};
        }
        if (designType == DesignType::Assembly) {
            return {false, QStringLiteral("Default Assembly Design inserts external components. Convert to Hybrid Design to create internal components.")};
        }
        if (designType == DesignType::Drawing) {
            return {false, QStringLiteral("Components cannot be created inside a Drawing document.")};
        }
        return {true, {}};
    }

    // External component insertion & assembly relationships (Assembly & Hybrid)
    if (matchesAny(key, {"insert component", "insert external component", "insert_component",
                         "joint", "as-built joint", "create joint", "rigid group",
                         "contact set", "motion study", "component pattern"})) {
        if (designType == DesignType::Part) {
            return {false, QStringLiteral("Assembly relationships require Assembly Design or Hybrid Design.")};
        }
        if (designType == DesignType::Drawing) {
            return {false, QStringLiteral("Assembly relationships are unavailable in Drawing documents.")};
        }
        return {true, {}};
    }

    // 2D Drawing commands
    if (matchesAny(key, {"base view", "base_view", "projected view", "projected_view",
                         "section view", "section_view", "detail view", "detail_view",
                         "new sheet", "new_sheet", "add sheet", "parts list", "parts_list",
                         "title block", "title_block", "linear dimension", "linear_dimension",
                         "radial dimension", "radial_dimension", "angular dimension",
                         "dimension", "leader", "note", "surface texture", "weld", "datum"})) {
        if (designType != DesignType::Drawing) {
            return {false, QStringLiteral("Drawing commands require a Drawing document (use Create Linked Drawing).")};
        }
        return {true, {}};
    }

    return {true, {}};
}

ConversionCheck checkDesignConversion(DesignType from,
                                      DesignType to,
                                      const QVector<ComponentOccurrence> &components,
                                      const QVector<JointInfo> &joints,
                                      qsizetype bodyCount)
{
    if (from == to) {
        return {true, false, {}};
    }
    if (from == DesignType::Drawing) {
        return {false, false, QStringLiteral("A Drawing document cannot be converted into a 3D Design document.")};
    }
    if (to == DesignType::Drawing) {
        return {false, true, QStringLiteral("Drawing is a separate linked document referencing the 3D design.")};
    }

    if (from == DesignType::Part && (to == DesignType::Assembly || to == DesignType::Hybrid)) {
        return {true, false, {}};
    }
    if (from == DesignType::Assembly && to == DesignType::Hybrid) {
        return {true, false, {}};
    }

    if ((from == DesignType::Assembly || from == DesignType::Hybrid) && to == DesignType::Part) {
        if (components.size() > 1) {
            return {false, false, QStringLiteral("Cannot convert to Part Design while multiple components exist.")};
        }
        for (const auto &c : components) {
            if (c.external) {
                return {false, false, QStringLiteral("Cannot convert to Part Design while external component references exist.")};
            }
        }
        if (!joints.isEmpty()) {
            return {false, false, QStringLiteral("Remove assembly joints before converting to Part Design.")};
        }
        return {true, false, {}};
    }

    if (from == DesignType::Hybrid && to == DesignType::Assembly) {
        if (components.isEmpty() && bodyCount > 0) {
            return {false, false, QStringLiteral("Assign or wrap standalone bodies into components before converting to Assembly Design.")};
        }
        return {true, false, {}};
    }

    return {false, false, QStringLiteral("Unsupported design conversion.")};
}

} // namespace ncad::policy
