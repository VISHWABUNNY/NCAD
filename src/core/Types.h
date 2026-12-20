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
