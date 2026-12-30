#pragma once

#include <QString>
#include <QStringList>
#include <QVector>

namespace ncad {

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    bool operator==(const Vec3 &other) const = default;
};

struct Transform {
    Vec3 position;
    Vec3 rotation;
    Vec3 scale{1.0, 1.0, 1.0};

    bool operator==(const Transform &other) const = default;
};

struct PlaneVisibility {
    bool xy = false;
    bool yz = false;
    bool xz = false;

    bool operator==(const PlaneVisibility &other) const = default;
};

enum class ViewPreset {
    Front,
    Rear,
    Left,
    Right,
    Top,
    Bottom,
    Iso
};

enum class ProjectionMode {
    Orthographic,
    Perspective
};

enum class DisplayStyle {
    Shaded,
    ShadedWithEdges,
    Wireframe,
    HiddenLine,
    Transparent
};

enum class WorkspaceMode {
    Design,
    Render,
    Animation,
    Simulation,
    Manufacture,
    Drawing
};

enum class DesignType {
    Part,
    Assembly,
    Hybrid,
    Drawing
};

inline DesignType designTypeFromString(const QString &value)
{
    const QString trimmed = value.trimmed();
    if (trimmed.compare(QStringLiteral("Assembly Design"), Qt::CaseInsensitive) == 0) {
        return DesignType::Assembly;
    }
    if (trimmed.compare(QStringLiteral("Hybrid Design"), Qt::CaseInsensitive) == 0) {
        return DesignType::Hybrid;
    }
    if (trimmed.compare(QStringLiteral("Drawing"), Qt::CaseInsensitive) == 0) {
        return DesignType::Drawing;
    }
    return DesignType::Part;
}

inline QString designTypeToString(DesignType type)
{
    switch (type) {
    case DesignType::Part: return QStringLiteral("Part Design");
    case DesignType::Assembly: return QStringLiteral("Assembly Design");
    case DesignType::Hybrid: return QStringLiteral("Hybrid Design");
    case DesignType::Drawing: return QStringLiteral("Drawing");
    }
    return QStringLiteral("Part Design");
}

inline bool isSupportedDesignType(const QString &value)
{
    const QString trimmed = value.trimmed();
    return trimmed == QStringLiteral("Part Design") ||
           trimmed == QStringLiteral("Assembly Design") ||
           trimmed == QStringLiteral("Hybrid Design") ||
           trimmed == QStringLiteral("Drawing");
}

inline WorkspaceMode defaultWorkspaceFor(DesignType type)
{
    return type == DesignType::Drawing ? WorkspaceMode::Drawing : WorkspaceMode::Design;
}

// All 12 Design Workspace tabs from Section 3.1.
// Sketch and Form are contextual tabs (visible/highlighted when editing).
enum class RibbonTab {
    Solid,
    Sketch,
    Surface,
    Mesh,
    Form,
    SheetMetal,
    Plastic,
    Assembly,
    Manage,
    Utilities,
    Automation,
    Spectrum
};

inline RibbonTab defaultRibbonTabFor(DesignType type)
{
    return type == DesignType::Assembly ? RibbonTab::Assembly : RibbonTab::Solid;
}

// All 9 contextual edit modes from Sections 3.1 and 3.15.
enum class ContextualMode {
    None,
    SketchEdit,
    FormEdit,
    FlatPatternEdit,
    ComponentEdit,
    DirectEdit,
    FeatureEdit,
    ConfigurationEdit,
    MeshEdit,
    ReferenceEdit
};

enum class ContextTarget {
    EmptyViewport,
    Vertex,
    Edge,
    Face,
    Body,
    Component,
    Sketch,
    MeshBody,
    TimelineFeature
};

struct BodyState {
    QString id;
    QString name;
    QString material;
    Transform transform;
    bool visible = true;
    QString componentId;
};

struct ComponentOccurrence {
    QString id;
    QString name;
    bool visible = true;
    bool grounded = false;
    bool external = false;
    QString sourcePath;

    bool operator==(const ComponentOccurrence &other) const = default;
};

struct JointInfo {
    QString id;
    QString name;
    QString type = QStringLiteral("Rigid");
    QString componentA;
    QString componentB;
    bool suppressed = false;

    bool operator==(const JointInfo &other) const = default;
};

struct SketchInfo {
    QString id;
    QString name;
    QString plane = QStringLiteral("XY");
    bool visible = true;

    bool operator==(const SketchInfo &other) const = default;
};

struct DrawingSheetInfo {
    QString id;
    QString name = QStringLiteral("Sheet 1");
    QString paperSize = QStringLiteral("A3");
    QString standard = QStringLiteral("ISO");
    QStringList views;

    bool operator==(const DrawingSheetInfo &other) const = default;
};

struct CommandDescriptor {
    QString id;
    QString label;
    QString category;
    QString shortcut;
    QString path;
    bool optionalCapability = false;
    bool available = true;
    QString unavailableReason;
};

struct DocumentInfo {
    QString id;
    QString name;
    QString units = QStringLiteral("mm");
    bool dirty = false;
    QString designType = QStringLiteral("Part Design");
    QString filePath;  // native project destination, not the source interchange file
    QString referencedDesignId;
    QString referencedDesignName;

    bool operator==(const DocumentInfo &other) const = default;
};

struct FileResult {
    bool ok = false;
    QString error;
};

struct DocumentCreationOptions {
    QString designType = QStringLiteral("Part Design");
    QString units = QStringLiteral("mm");
};

} // namespace ncad
