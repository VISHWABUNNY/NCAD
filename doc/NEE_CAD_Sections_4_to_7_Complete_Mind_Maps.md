# NEE CAD — Complete Application Architecture & Mind Map

## Sections 4–7: Shared Menus, Browser, Command Interaction and Viewport

NEE CAD | Expanded Qt 6 / C++ geometry modelling requirements

Continuation of Section 3, Design Workspace — Complete Toolbar Mind Map. These are proposed product requirements, not a claim that every capability is already implemented in the geometry engine. The command names and behavioural relationships are shared across the Design workspace. Optional capabilities need engine support, validation and, where applicable, licensed translators. The numbering follows the requested sections: Viewport Navigation is §7 here (it appeared as §9 in the earlier outline). Sketch-specific viewport behaviour is included under §7.

# 4. Shared Dropdowns Mind Map

## 4.1 Complete common command catalogue

A shared menu is registered once, reused by the eligible tabs and filtered according to the active document, edit mode, selection and engine capabilities. An executable leaf opens its command dialog or directly performs the action; its descendants describe options or parameter fields, not necessarily nested menu items. This catalogue preserves the shared definitions in Section 3.13.

```text
COMMON TOOLBAR MENUS
├── CONSTRUCT
│   ├── Planes
│   │   ├── Offset Plane
│   │   │   ├── Base plane / planar face
│   │   │   └── Distance / flip
│   │   ├── Plane at Angle
│   │   │   ├── Axis / edge
│   │   │   └── Angle
│   │   ├── Tangent Plane
│   │   │   ├── Curved face
│   │   │   └── Point / angle
│   │   ├── Midplane
│   │   │   └── Two planar faces / planes
│   │   ├── Plane Through Two Edges
│   │   │   └── Coplanar lines / edges
│   │   ├── Plane Through Three Points
│   │   │   └── Three non-collinear points
│   │   ├── Plane Along Path
│   │   │   ├── Curve
│   │   │   └── Absolute distance / normalized location
│   │   ├── Plane Through Point and Normal
│   │   │   └── Point / direction
│   │   ├── Plane Through Point and Parallel to Plane
│   │   ├── Plane Through Axis and Point
│   │   ├── Plane Perpendicular to Curve at Point
│   │   ├── Plane at Coordinate
│   │   │   ├── X / Y / Z orientation
│   │   │   └── Position
│   │   └── Best-fit plane from points (optional)
│   ├── Axes
│   │   ├── Axis Through Cylinder / Cone / Torus
│   │   │   └── Axis of analytic surface
│   │   ├── Axis Through Two Planes
│   │   ├── Axis Through Two Points
│   │   ├── Axis Through Edge
│   │   ├── Axis Perpendicular to Face
│   │   │   └── Face / point
│   │   ├── Axis Through Point and Direction
│   │   ├── Axis Parallel to Reference
│   │   ├── Axis Normal to Surface at Point
│   │   ├── Axis Along Curve Tangent
│   │   └── Best-fit line (optional)
│   ├── Points
│   │   ├── Point at Vertex
│   │   ├── Point Through Two Edges
│   │   │   └── Intersection / closest point where supported
│   │   ├── Point Through Three Planes
│   │   ├── Point at Centre
│   │   │   └── Circle / arc / sphere centre
│   │   ├── Point Along Path
│   │   │   └── Distance / fraction
│   │   ├── Point at Coordinate
│   │   │   └── X / Y / Z
│   │   ├── Point at Midpoint
│   │   ├── Point on Face
│   │   ├── Point at Curve Intersection
│   │   ├── Point at Axis Intersection
│   │   ├── Project Point
│   │   │   └── Onto curve / plane / surface
│   │   ├── Centre of Gravity reference
│   │   └── Points from CSV
│   ├── Curves
│   │   ├── Intersection Curve
│   │   │   ├── Surface / surface
│   │   │   └── Surface / plane
│   │   ├── Project Curve
│   │   │   └── Along direction / closest point
│   │   ├── Curve Through Points
│   │   │   └── Polyline / interpolated spline
│   │   ├── Offset Curve
│   │   │   └── Planar / surface curve
│   │   ├── Helix
│   │   │   └── Axis / radius / pitch / turns
│   │   ├── Spiral
│   │   │   └── Plane / radius / pitch / turns
│   │   ├── Silhouette Curve
│   │   │   └── View / direction
│   │   ├── Curve from Edge
│   │   ├── Section Curve
│   │   │   └── Plane / bodies
│   │   └── Composite Curve
│   │       └── Join edge chains
│   ├── Coordinate System
│   │   ├── Origin
│   │   ├── X / Y / Z directions
│   │   ├── From face / edge / point
│   │   ├── From three points
│   │   ├── From existing frame
│   │   ├── Translate / rotate / flip axes
│   │   └── Right-handed validation
│   └── Reference options
│       ├── Name
│       ├── Parent component
│       ├── Associative / independent
│       ├── Visibility
│       └── Edit / suppress / delete
├── INSPECT
│   ├── Measure
│   │   ├── Distance
│   │   │   ├── Point to point
│   │   │   ├── Point to curve
│   │   │   ├── Point to plane
│   │   │   ├── Edge to edge
│   │   │   ├── Face to face
│   │   │   ├── Minimum gap
│   │   │   └── Maximum gap (where computable)
│   │   ├── Length
│   │   │   ├── Edge / curve
│   │   │   └── Path / chain
│   │   ├── Angle
│   │   │   ├── Lines / axes
│   │   │   └── Faces / planes
│   │   ├── Radius / diameter
│   │   ├── Arc length
│   │   ├── Coordinates
│   │   │   └── Global / local coordinate system
│   │   ├── Area
│   │   │   └── Face / selected profile / projected area
│   │   ├── Volume
│   │   │   └── Closed solid / region
│   │   ├── Delta X / Y / Z
│   │   ├── Clearance
│   │   ├── Precision / units
│   │   ├── Copy result
│   │   └── Save measurement
│   ├── Properties
│   │   ├── Document
│   │   ├── Component
│   │   ├── Body
│   │   ├── Face / surface
│   │   ├── Curve / edge
│   │   ├── Physical properties
│   │   │   ├── Density
│   │   │   ├── Mass
│   │   │   ├── Surface area
│   │   │   ├── Volume
│   │   │   ├── Centre of Mass
│   │   │   ├── Inertia tensor
│   │   │   └── Principal axes / moments
│   │   ├── Bounding dimensions
│   │   └── Material and appearance
│   ├── Interference
│   │   ├── Selected bodies / components
│   │   ├── Whole active assembly
│   │   ├── Include / exclude coincident contact
│   │   ├── Report body pairs and overlap volume
│   │   └── Isolate conflicting geometry
│   ├── Centre of Mass
│   │   ├── Selection scope
│   │   ├── Coordinate frame
│   │   ├── Display marker
│   │   └── Export values
│   ├── Bounding Box
│   │   ├── Axis aligned
│   │   ├── Oriented
│   │   ├── Body / component / assembly
│   │   └── Dimensions / volume
│   ├── Section Analysis
│   │   ├── Plane / face / axis
│   │   ├── Offset
│   │   ├── Flip
│   │   ├── Cut display
│   │   ├── Cap / colour
│   │   ├── Save section
│   │   └── Multiple section planes
│   ├── Draft Analysis
│   │   ├── Pull direction
│   │   ├── Draft angle threshold
│   │   └── Positive / negative / zero regions
│   ├── Zebra Analysis
│   │   ├── Stripe density / orientation
│   │   └── Reflection continuity
│   ├── Curvature Map Analysis
│   │   ├── Mean curvature
│   │   ├── Gaussian curvature
│   │   ├── Minimum / maximum principal curvature
│   │   ├── Radius map
│   │   └── Colour scale / limits
│   ├── Isocurve Analysis
│   │   ├── U direction
│   │   ├── V direction
│   │   └── Grid density
│   ├── Thickness Analysis
│   │   ├── Sampling resolution
│   │   ├── Min / max threshold
│   │   └── Thickness colour map
│   ├── Geometry Validation
│   │   ├── Topological validity
│   │   ├── Open / non-manifold boundaries
│   │   ├── Degenerate entities
│   │   ├── Self-intersections
│   │   └── Tolerances
│   ├── Continuity Analysis
│   │   ├── G0 positional gap
│   │   ├── G1 tangent deviation
│   │   └── G2 curvature deviation
│   ├── Curvature Comb
│   │   ├── Curve / surface section
│   │   └── Scale / samples
│   ├── Surface Normal Analysis
│   │   ├── Display normal vectors
│   │   └── Orientability check
│   ├── Deviation Analysis
│   │   ├── Reference geometry
│   │   ├── Target geometry
│   │   ├── Pointwise / surface distance
│   │   ├── Colour map / tolerance
│   │   └── Max / mean / RMS sampled deviation
│   ├── Geometry Comparison
│   │   ├── Added / removed / modified geometry
│   │   ├── Volume / area differences
│   │   └── Tolerance
│   └── Visual analysis controls
│       ├── Create / rename / delete analysis
│       ├── Show / hide
│       ├── Edit settings
│       ├── Colour legend
│       └── Export analysis image / data
├── INSERT
│   ├── Insert CAD File
│   │   ├── STEP / STP
│   │   ├── IGES / IGS
│   │   ├── BREP / BRP
│   │   ├── Native NEE CAD
│   │   ├── Additional proprietary formats (licensed translators only)
│   │   └── Options
│   │       ├── Units / scale
│   │       ├── Import as bodies / assembly / reference
│   │       ├── Heal / sew
│   │       ├── Preserve hierarchy
│   │       ├── Preserve colours / names
│   │       ├── Coordinate transform
│   │       └── Link / embed
│   ├── Insert Component
│   │   ├── Project file
│   │   ├── Local library
│   │   ├── Standard component
│   │   ├── Linked / independent
│   │   └── Placement and orientation
│   ├── Insert Mesh
│   │   ├── STL
│   │   ├── OBJ
│   │   ├── PLY
│   │   ├── 3MF
│   │   └── Options (units / axis / weld / normals)
│   ├── Insert DXF
│   │   ├── Sketch plane
│   │   ├── Layer selection
│   │   ├── Units / scale
│   │   ├── Origin / placement
│   │   └── Curve healing
│   ├── Insert SVG
│   │   ├── Sketch plane
│   │   ├── Units / scale
│   │   ├── Origin / placement
│   │   └── Convert supported paths
│   ├── Insert Canvas
│   │   ├── Image file
│   │   ├── Select face / plane
│   │   ├── Offset / rotate
│   │   ├── Calibrate scale
│   │   ├── Opacity
│   │   └── Show / hide
│   ├── Insert Decal
│   │   ├── Image / target face
│   │   ├── Placement / rotation / scale
│   │   ├── Projection type
│   │   └── Transparency
│   ├── Insert Reference Image
│   │   ├── Front / side / top / custom plane
│   │   └── Calibrate reference
│   ├── Insert External Reference
│   │   ├── Link document / component / sketch / material
│   │   ├── Relative / absolute path
│   │   ├── Source revision
│   │   └── Update policy
│   ├── Insert Point Cloud (optional)
│   │   ├── XYZ / PLY / supported CSV
│   │   ├── Units / frame
│   │   └── Sampling / crop
│   ├── Insert Coordinates
│   │   ├── Point table / CSV
│   │   └── Curve from coordinates
│   ├── Insert Material Library
│   │   ├── NEE material dataset
│   │   └── Supported property file
│   ├── Insert Parameter Table
│   │   └── CSV / JSON
│   └── Import profiles / objects
│       ├── Named profile library
│       ├── Sketch block
│       └── Geometry template
└── SELECT
    ├── Selection Mode
    │   ├── Single Selection
    │   ├── Window Selection
    │   ├── Crossing Selection
    │   ├── Freeform Selection
    │   ├── Paint Selection
    │   └── Pick from list
    ├── Selection Priority
    │   ├── Component
    │   ├── Body
    │   ├── Face
    │   ├── Edge
    │   ├── Vertex
    │   ├── Sketch
    │   ├── Mesh
    │   ├── Construction
    │   └── Joint
    ├── Selection Filters
    │   ├── Components
    │   ├── Bodies
    │   │   ├── Solid bodies
    │   │   ├── Surface bodies
    │   │   ├── Form bodies
    │   │   └── Sheet metal bodies
    │   ├── Faces
    │   │   ├── Planar
    │   │   ├── Cylindrical
    │   │   ├── Conical
    │   │   ├── Spherical
    │   │   └── Freeform
    │   ├── Edges
    │   │   ├── Linear
    │   │   ├── Circular
    │   │   ├── Curved
    │   │   ├── Sharp
    │   │   └── Boundary
    │   ├── Vertices
    │   ├── Sketch Curves
    │   │   ├── Lines
    │   │   ├── Circles / arcs
    │   │   ├── Splines
    │   │   └── Construction curves
    │   ├── Sketch Points
    │   ├── Sketch Profiles
    │   ├── Sketch Dimensions
    │   ├── Sketch Constraints
    │   ├── Construction Planes
    │   ├── Construction Axes
    │   ├── Construction Points
    │   ├── Reference Curves
    │   ├── Coordinate Systems
    │   ├── Mesh Bodies
    │   ├── Mesh Faces / Edges / Vertices
    │   ├── Mesh Face Groups
    │   ├── Form control vertices / edges / faces
    │   ├── Joint Origins
    │   ├── Joints
    │   ├── Feature objects
    │   ├── Analysis objects
    │   ├── Canvases / decals
    │   ├── Named regions
    │   └── Locked / hidden objects (explicit opt-in)
    ├── Select All
    ├── Deselect All
    ├── Invert Selection
    ├── Select Through
    ├── Select Other
    ├── Select Connected
    │   ├── Tangent edges
    │   ├── Tangent faces
    │   ├── Edge loop
    │   ├── Face loop
    │   ├── Connected shell
    │   └── Connected mesh region
    ├── Select by Rule
    │   ├── Name
    │   ├── Type
    │   ├── Material
    │   ├── Feature
    │   ├── Surface class
    │   ├── Area / length / radius range
    │   ├── Colour / layer
    │   └── Visibility
    ├── Expand / Shrink Selection
    ├── Select Parent / Children
    ├── Create Selection Set
    │   ├── Name / selected entities
    │   └── Static / rule-based
    ├── Manage Selection Sets
    │   ├── Activate
    │   ├── Add / remove items
    │   └── Rename / duplicate / delete
    ├── Selection history
    │   ├── Previous / next
    │   └── Clear
    └── Selection options
        ├── Add
        ├── Subtract
        ├── Replace
        ├── Toggle
        ├── Visible only
        └── Allow occluded selection
```

## 4.2 Shared menu placement and availability

```text
SHARED MENU REGISTRY
├── CONSTRUCT
│   ├── Solid / Surface → reference geometry for modelling
│   ├── Sketch → eligible references and projected inputs
│   ├── Mesh → geometric reference tools where supported
│   ├── Form → reference geometry where compatible
│   ├── Sheet Metal → construction planes / axes / points
│   ├── Plastic → construction references and pull direction
│   ├── Assembly → joint and placement reference geometry
│   └── Output → Construction folder of owning component
├── INSPECT
│   ├── Solid / Surface / Sheet Metal / Plastic → B-rep geometry
│   ├── Sketch → dimensions / distances / profile validation
│   ├── Mesh → mesh-compatible measures and integrity checks
│   ├── Form → form/surface-compatible diagnostics
│   ├── Assembly → component properties / interference / clearance
│   ├── Manage / Utilities → document properties and validation as relevant
│   └── Output → temporary measurement or saved Analysis object
├── INSERT
│   ├── Solid / Surface / Sheet Metal / Plastic → compatible CAD and references
│   ├── Sketch → DXF / SVG / image / supported sketch inputs
│   ├── Mesh → mesh formats
│   ├── Form → compatible reference inputs
│   ├── Assembly → linked or independent components
│   └── Output → document objects / references in appropriate browser folders
├── SELECT
│   ├── Applicable to all interactive design tabs
│   ├── Sketch mode → sketch points / curves / profiles / dimensions / constraints
│   ├── Mesh mode → mesh bodies / facets / groups
│   ├── Form mode → control vertices / edges / faces
│   ├── Assembly mode → instances / joint origins / joints
│   ├── Command running → active selection slot determines allowed entity types
│   └── Output → shared selection model / optional saved Selection Set
└── Availability rules
    ├── No active document → disable model-dependent commands
    ├── Read-only document → allow inspection and navigation, block mutation
    ├── Wrong edit mode → hide or disable incompatible commands
    ├── No suitable object / reference → request selection or disable with reason
    ├── Missing translator / engine capability → show unsupported status
    └── Preview or edit active → prevent conflicting transactions
```

## 4.3 Menu interaction and shared command lifecycle

```text
DROPDOWN
├── Closed
│   ├── Click arrow → open menu
│   ├── Click pinned command → invoke command
│   └── Keyboard shortcut / command search → same command ID
├── Open menu
│   ├── Icon / label / shortcut / enabled state
│   ├── Hover or keyboard focus → tooltip and optional submenu
│   ├── Expand category → list applicable commands
│   ├── Disabled item → reason, no execution
│   ├── Pin / unpin command (optional customization)
│   ├── Escape / click outside → dismiss menu only
│   └── Select executable item
│       ├── Immediate action → execute with eligibility check
│       ├── Interactive command → open selection / command panel
│       └── File action → open compatible file chooser
├── Command invocation
│   ├── Resolve active document and component
│   ├── Resolve edit mode, selected entities, permissions
│   ├── Apply input defaults and allowed entity filters
│   ├── Open dialog / guided interaction if required
│   ├── Validate / preview / commit (see §6)
│   └── Return success, error or cancellation
└── State synchronization
    ├── Update menu state when selection changes
    ├── Recompute enablement when mode changes
    ├── Persist user toolbar customization separately from project data
    └── Use same command implementation from toolbar, shortcuts and browser
```

## 4.4 Shared menu results and dependencies

| Menu | Inputs | Main result | Sidebar destination | Timeline behaviour |
|---|---|---|---|---|
| Construct | Planes, surfaces, curves, points, coordinates | Reference geometry | Construction | Add/edit a feature if parametric history applies |
| Inspect | Model entities, scope, analysis settings | Measurements or diagnostic overlays | Analysis when saved | No feature for transient inspection; saved data tracked per document policy |
| Insert | File / library item and placement options | Body, component, sketch, mesh or reference | Type-specific folder and External References where linked | Import or link feature in parametric mode where supported |
| Select | Picking filters and existing objects | Shared selection set | Selection Sets when saved | Temporary selection is not geometry history |


# 5. Left Sidebar — Browser Architecture

## 5.1 Complete browser hierarchy

The Browser is the document's live object tree. It displays the active design's geometry, references, component occurrences, relationships, derived data and stored analyses. It does not duplicate the chronological feature Timeline. Empty folders may be hidden by a user preference.

```text
BROWSER
├── Browser header
│   ├── Collapse / expand panel
│   ├── Search objects
│   ├── Filter
│   │   ├── All objects
│   │   ├── Visible / hidden
│   │   ├── Active component
│   │   ├── Solids / surfaces / sheet metal
│   │   ├── Sketches / references
│   │   ├── Components / joints
│   │   ├── Mesh / form
│   │   ├── External links
│   │   └── Errors / warnings / suppressed
│   ├── Expand all / collapse all
│   ├── Reveal selected object
│   ├── Sort (name / type / creation order where applicable)
│   └── Browser preferences
└── Document — [design name]
    ├── Document Settings
    │   ├── Units
    │   │   ├── Length (mm / cm / m / inch / foot)
    │   │   ├── Angle (degree / radian)
    │   │   ├── Mass (kg / g / lb)
    │   │   ├── Derived area / volume / density units
    │   │   └── Display precision
    │   ├── Design Mode
    │   │   ├── Parametric / history based
    │   │   └── Direct modelling (confirm destructive conversions)
    │   ├── Modelling Tolerance
    │   │   ├── Document / operation policy
    │   │   ├── Linear / angular reporting precision
    │   │   └── Geometry validation settings
    │   ├── Default Material
    │   ├── Default Appearance
    │   ├── Coordinate orientation / up axis
    │   ├── Active Configuration (where enabled)
    │   └── Document Properties
    │       ├── Name / version / description
    │       ├── Author / custom properties
    │       └── Last saved revision / dirty state
    ├── Named Views
    │   ├── Home
    │   ├── Top / Bottom
    │   ├── Front / Back
    │   ├── Left / Right
    │   ├── Isometric
    │   └── Custom Views
    │       └── [View name]
    │           ├── Camera orientation / target / distance
    │           ├── Projection / lens parameters
    │           ├── Optional visibility and section state
    │           └── Restore / update / rename / delete
    ├── Origin
    │   ├── Origin Point
    │   ├── X Axis
    │   ├── Y Axis
    │   ├── Z Axis
    │   ├── XY Plane
    │   ├── YZ Plane
    │   └── XZ Plane
    ├── Bodies
    │   ├── Solid Bodies
    │   │   └── [Solid body]
    │   │       ├── Body name / persistent ID
    │   │       ├── Visibility
    │   │       ├── Geometry / topology (lazy expansion optional)
    │   │       │   ├── Shells
    │   │       │   ├── Faces
    │   │       │   ├── Edges
    │   │       │   └── Vertices
    │   │       ├── Material
    │   │       ├── Appearance
    │   │       ├── Volume / surface area / mass (properties)
    │   │       ├── Owning component
    │   │       └── Creation / modifying features (references)
    │   ├── Surface Bodies
    │   │   └── [Surface body]
    │   │       ├── Faces / patches
    │   │       ├── Open boundaries / seams
    │   │       ├── Continuity and validity status
    │   │       └── Material / appearance
    │   └── Sheet Metal Bodies
    │       └── [Sheet metal body]
    │           ├── Base geometry
    │           ├── Sheet Metal Rule
    │           ├── Thickness / bend relief
    │           ├── Flanges / bends
    │           ├── Flat Pattern (derived)
    │           │   ├── Flat geometry
    │           │   ├── Bend lines
    │           │   ├── Fixed face
    │           │   └── Flat-only features / export status
    │           └── Material / appearance
    ├── Sketches
    │   └── [Sketch name]
    │       ├── Support plane / reference face
    │       ├── Sketch geometry
    │       │   ├── Points
    │       │   ├── Lines / polylines
    │       │   ├── Circles / arcs / ellipses
    │       │   ├── Splines
    │       │   ├── Text
    │       │   ├── Projected / included geometry
    │       │   ├── Construction curves / centrelines
    │       │   └── Closed / open profiles (derived)
    │       ├── Dimensions
    │       │   ├── Driving
    │       │   └── Driven / reference
    │       ├── Constraints
    │       │   ├── Geometric
    │       │   ├── Dimensional
    │       │   └── External references
    │       ├── Solver status
    │       │   ├── Fully constrained
    │       │   ├── Under-constrained
    │       │   ├── Over-constrained / conflicting
    │       │   └── Broken reference / invalid
    │       └── Consuming features (dependency links)
    ├── Construction
    │   ├── Planes
    │   │   └── [Plane] → support / offset / angle / orientation
    │   ├── Axes
    │   │   └── [Axis] → reference points / direction
    │   ├── Points
    │   │   └── [Point] → coordinates / association
    │   ├── Curves
    │   │   └── [Curve] → curve geometry / source references
    │   └── Coordinate Systems
    │       └── [Frame] → origin / X / Y / Z directions
    ├── Components
    │   └── [Component occurrence]
    │       ├── Occurrence identity / instance number
    │       ├── Activation indicator
    │       ├── Definition reference
    │       │   ├── Local component definition
    │       │   ├── Linked external definition
    │       │   └── Independent copied definition
    │       ├── Placement / transformation
    │       ├── Grounded / free / partially constrained
    │       ├── Origin
    │       ├── Bodies
    │       │   ├── Solid
    │       │   ├── Surface
    │       │   └── Sheet metal
    │       ├── Sketches
    │       ├── Construction
    │       ├── Mesh Bodies
    │       ├── Form Bodies
    │       ├── Joints / joint origins (at appropriate assembly level)
    │       ├── Analysis / reference objects
    │       └── Subcomponents
    │           └── [Child occurrence] → same recursive hierarchy
    ├── Mesh Bodies
    │   └── [Mesh body]
    │       ├── Mesh source / imported file
    │       ├── Vertices / triangles / polygon count
    │       ├── Face Groups
    │       │   └── [Group] → name / face membership
    │       ├── Connected regions / shells
    │       ├── Mesh quality / manifold / watertight status
    │       ├── Normals / attributes
    │       └── Converted geometry reference (if created)
    ├── Form Bodies
    │   └── [Form body]
    │       ├── Control cage
    │       │   ├── Control vertices
    │       │   ├── Control edges / creases
    │       │   └── Control faces
    │       ├── Symmetry references
    │       ├── Smooth preview
    │       └── Conversion / validation status
    ├── Joints
    │   └── [Joint]
    │       ├── Type (rigid / revolute / slider / cylindrical / pin-slot / planar / ball)
    │       ├── Component A / Component B references
    │       ├── Origin / orientation / offset
    │       ├── Motion limits
    │       ├── Drive / current position
    │       └── Solver status / suppression
    ├── Joint Origins
    │   └── [Joint origin] → reference geometry / frame / offset
    ├── Rigid Groups
    │   └── [Group] → member occurrences / fixed relative transforms
    ├── Contact Sets
    │   └── [Contact set] → component pairs / enabled state / result status
    ├── Analysis
    │   ├── Saved Measurements
    │   ├── Section Analysis
    │   ├── Interference Analysis
    │   ├── Centre of Mass / Bounding Box
    │   ├── Draft / Thickness Analysis
    │   ├── Zebra / Curvature Map / Isocurve Analysis
    │   ├── Continuity / Curvature Comb / Normal Analysis
    │   ├── Deviation / Geometry Comparison
    │   └── Geometry Validation Reports
    ├── Canvases
    │   └── [Canvas image]
    │       ├── Source / embedded image
    │       ├── Support plane / transform
    │       ├── Calibration / dimensions
    │       ├── Opacity / visibility
    │       └── Lock / edit placement
    ├── Decals
    │   └── [Decal] → image / target face / placement / scale / opacity
    ├── Selection Sets
    │   ├── Static Sets
    │   │   └── [Set] → stored object references
    │   └── Rule-based Sets
    │       └── [Set] → selection rules / scope / evaluated members
    ├── External References
    │   └── [Reference]
    │       ├── Source URI / relative path
    │       ├── Source document / revision
    │       ├── Linked objects
    │       ├── Update policy
    │       ├── Current / stale / unresolved / update failed
    │       └── Refresh / relink / break link
    └── Optional NEE Spectrum data
        ├── Named Regions
        │   ├── Face Groups
        │   ├── Body Groups
        │   └── Region ID / name / material association
        ├── Material Mapping
        │   └── Material ID / assigned body or face / validity
        └── Handoff References
            └── Export revision / destination / status
```

## 5.2 Browser row anatomy and object states

```text
BROWSER ROW
├── Expand arrow
│   ├── Expand / collapse children
│   └── Lazy-load large collections (topology / mesh groups)
├── Visibility indicator
│   ├── Visible
│   ├── Hidden
│   ├── Mixed children
│   └── Inherited hidden state (parent hidden)
├── Type icon
│   ├── Folder / document / view / origin
│   ├── Solid / surface / sheet metal / mesh / form
│   ├── Sketch / plane / axis / point / curve / frame
│   ├── Component occurrence / joint / group
│   └── Analysis / image / link / selection set
├── Display name
│   ├── User-defined editable name
│   ├── Stable object ID independent of name
│   └── Optional instance suffix
├── State indicator
│   ├── Active component / editing
│   ├── Locked / read-only / grounded
│   ├── Linked / stale / missing reference
│   ├── Suppressed (not merely hidden)
│   ├── Inactive configuration
│   ├── Warning / failed rebuild
│   └── Sketch constraint status
└── Interaction
    ├── Click → select and highlight matching object
    ├── Ctrl / Shift → toggle / range-select tree rows
    ├── Double-click → applicable default action
    ├── Click visibility icon → show / hide, not select
    ├── Right-click → type-specific context menu
    └── Hover → type, owning component, status and permitted tooltip
```

Rules: visibility is not deletion; suppression changes feature/relationship evaluation where supported. A hidden parent masks child display without destroying individual child visibility preferences. An invalid object is not automatically removed; show its state and allow reference repair. Type icons and status indicators should retain accessible labels rather than relying only on colour.

## 5.3 Root and folder context menus

```text
ROOT DOCUMENT
├── Rename / Properties
├── Activate root component
├── New component
├── Recompute all
├── Manage parameters
├── Configure design
├── Document settings
├── Show all / hide all (with scope)
├── Expand all / collapse all
├── Export document
└── Save / Save As

FOLDER
├── Expand / Collapse
├── Show contents / Hide contents
├── Select all eligible children
├── Search / filter this folder
├── Create applicable object
│   ├── Bodies → invoke modelling command
│   ├── Sketches → Create Sketch
│   ├── Construction → Construct submenu
│   ├── Components → New / Insert Component
│   ├── Mesh Bodies → Insert Mesh
│   ├── Named Views → Capture Current View
│   ├── Analysis → create applicable analysis command
│   └── Selection Sets → create set
└── Properties / count
```

## 5.4 Geometry node context menus

```text
SOLID BODY
├── Select / fit selected
├── Rename
├── Show / Hide
├── Isolate / Unisolate
├── Move / Copy
├── Align
├── Assign Physical Material
├── Appearance
├── Properties (mass / volume / area / inertia, if valid)
├── Inspect / Validate
├── Find in Timeline
├── Show Dependencies
├── Create Component from Body (where valid)
├── Export selected body
├── Remove (history-aware)
└── Delete (dependency-checked)

SURFACE BODY
├── Rename / Visibility / Isolate
├── Move / Copy / Align
├── Surface properties
├── Stitch / Unstitch
├── Thicken
├── Inspect → boundaries / continuity / curvature
├── Appearance
├── Find feature and dependencies
├── Export
└── Remove / Delete

SHEET METAL BODY
├── Rename / Visibility / Isolate
├── Edit Sheet Metal Rule
├── Edit thickness / material settings (validate consistency)
├── Create / Edit Flat Pattern
├── Update Flat Pattern
├── Suppress or remove eligible flat-only features
├── Inspect bends / flat geometry
├── Export Flat Pattern
├── Properties / dependencies / Find in Timeline
└── Remove / Delete

SKETCH
├── Edit Sketch → activate contextual Sketch mode
├── Rename
├── Show / Hide
├── Look At
├── Show / Hide dimensions
├── Show / Hide constraints
├── Validate Sketch / Diagnose constraints
├── Change support plane (dependency-checked)
├── Show dependencies
├── Find in Timeline
├── Copy / paste sketch where valid
├── Export DXF
└── Delete (check consuming features)

CONSTRUCTION ENTITY
├── Edit Feature / Edit Definition
├── Rename / Show / Hide
├── Measure / Properties
├── Look At (plane)
├── Use as sketch support / reference (eligible entity)
├── Find in Timeline
├── Show Dependencies
├── Suppress / Unsuppress (parametric mode)
└── Delete (dependency-checked)

MESH BODY / GROUP
├── Rename / Visibility / Isolate
├── Select mesh regions
├── Edit / Create Face Group (mesh mode)
├── Repair
├── Reduce / Remesh / Smooth
├── Convert Mesh (optional conversion engine)
├── Export
├── Properties / Validate Mesh
└── Remove / Delete

FORM BODY
├── Rename / Visibility / Isolate
├── Edit Form
├── Show / Hide control cage
├── Toggle smooth preview
├── Convert Form (where supported)
├── Inspect validity
├── Find in Timeline (if applicable)
└── Remove / Delete
```

## 5.5 Assembly node context menus

```text
COMPONENT OCCURRENCE
├── Activate component
├── Edit in Place / Return to parent
├── Rename occurrence / Edit definition name
├── Show / Hide / Isolate / Ghost others
├── Select all contained objects
├── Fit Selected
├── Move / Copy / Align
├── Ground / Unground
├── Create Joint / As-built Joint
├── Create Joint Origin
├── Create Rigid Group
├── Inspect interference / Properties
├── Find in Timeline / Show dependencies (if applicable)
├── Duplicate occurrence (shared definition)
├── Make independent (new definition, check references)
├── Open source / Get latest / Relink (external only)
├── Break Link (confirm)
├── Export component
└── Remove occurrence / Delete definition (distinct, dependency-checked)

JOINT
├── Edit joint
├── Rename / Visibility
├── Edit motion limits
├── Drive joint
├── Animate joint preview
├── Suppress / Unsuppress
├── Inspect participating components
├── Find in Timeline
└── Delete

JOINT ORIGIN
├── Edit reference / offset / axis orientation
├── Rename / Visibility
├── Use in Joint
├── Find dependencies
└── Delete

RIGID GROUP
├── Rename
├── Edit members
├── Enable / disable or suppress if supported
├── Select group members
└── Delete

CONTACT SET
├── Rename / Edit members
├── Enable / Disable
├── Show or inspect pairs
├── Validate references
└── Delete
```

## 5.6 Data, analysis and reference context menus

```text
DOCUMENT SETTINGS
├── Units → edit display units / precision
├── Design Mode → switch mode with explicit consequences
├── Modelling Tolerance → inspect / configure available tolerances
├── Default Material → select material
├── Default Appearance → select appearance
└── Active Configuration → activate / edit

NAMED VIEW
├── Restore view
├── Set as Home
├── Update from current camera
├── Capture current visibility (optional)
├── Rename / Duplicate
└── Delete (custom views only)

ORIGIN / STANDARD REFERENCE
├── Show / Hide
├── Select
├── Look At (planes)
├── Create Sketch (planes)
├── Measure / Copy coordinates
└── Properties (protected; cannot delete standard references)

ANALYSIS OBJECT
├── Show / Hide result
├── Edit analysis / input selection / settings
├── Recompute against current geometry
├── View values / legend / validation details
├── Isolate affected entities
├── Copy results / Export data or image
├── Rename
└── Delete analysis (not source geometry)

CANVAS / DECAL
├── Rename / Show / Hide
├── Edit placement
├── Calibrate (canvas)
├── Edit opacity / scale / rotation
├── Replace image / Relink source
├── Lock / Unlock
└── Delete

SELECTION SET
├── Activate selection
├── Add selected members / Remove selected members
├── Edit rule (rule-based)
├── Validate / Refresh membership
├── Show / Hide / Isolate members (temporary or explicit visibility operation)
├── Rename / Duplicate
└── Delete set (not members)

EXTERNAL REFERENCE
├── Open source
├── Show linked instances / dependants
├── Check for update
├── Update / Refresh
├── Relink missing source
├── Change update policy
├── Resolve conflicts / inspect failed mappings
├── Break link (confirm, convert to independent if supported)
└── Remove reference (dependency-checked)

NAMED REGION / MATERIAL MAPPING
├── Select region geometry
├── Add / Remove members
├── Rename / Properties
├── Map material ID
├── Validate stale references
├── Export eligible region metadata
└── Delete mapping or region (not geometry)
```

## 5.7 Browser interaction with viewport, timeline and commands

```text
BROWSER SYNCHRONIZATION
├── Select object in Browser
│   ├── Update central selection model
│   ├── Highlight corresponding visible geometry in viewport
│   ├── Populate property / command selection slot if compatible
│   ├── Optionally reveal associated feature in Timeline
│   └── Keep camera unchanged unless Fit / Look At requested
├── Pick geometry in viewport
│   ├── Resolve picked entity and owning occurrence
│   ├── Apply filters / pick priority
│   ├── Update selection model
│   ├── Highlight relevant Browser row
│   └── Reveal parent path if enabled
├── Select Timeline feature
│   ├── Resolve feature inputs / outputs
│   ├── Highlight surviving entities in viewport
│   ├── Highlight Browser object(s)
│   └── Open dependency view / edit feature when requested
├── Create feature successfully
│   ├── Add or update geometry in model
│   ├── Update correct component folder(s)
│   ├── Create feature entry if parametric
│   └── Render committed result
├── Edit feature
│   ├── Preserve object IDs where mappings remain reliable
│   ├── Recompute affected dependants
│   ├── Rebind valid references
│   ├── Flag ambiguous / lost subshape references for repair
│   └── Refresh affected rows and viewport
├── Visibility / isolation
│   ├── Recompute effective visibility through hierarchy
│   ├── Update viewport without topology change
│   ├── Remove or flag non-pickable selections under current policy
│   └── Restore previous display state on unisolate
└── Undo / Redo
    ├── Restore committed model state
    ├── Update Browser / Timeline / viewport
    ├── Revalidate active selection, references and active component
    └── Never leave orphaned tree rows
```

## 5.8 Activation, editing and dependency handling

```text
COMPONENT ACTIVATION
├── Root active → root-owned modelling targets
├── Activate occurrence
│   ├── Resolve active definition and occurrence transform
│   ├── Verify document and definition are editable
│   ├── Switch local coordinate context
│   ├── Mark active path in Browser
│   ├── Ghost inactive model context optionally
│   └── Create new features in active definition
├── Shared definition edited → all dependent occurrences reflect change
├── Edit external reference → open source / controlled edit if permitted
└── Finish / Return to parent → restore edit context and prior filters

DELETE / REMOVE / SUPPRESS
├── Resolve selected objects and owning component
├── Find dependent features, sketches, joints and external links
├── No dependants → perform valid requested operation
├── Dependants exist
│   ├── Show affected objects and reasons
│   ├── Cancel
│   ├── Repair / reassign references before deletion
│   └── Confirm supported cascading operation with explicit consequences
├── Commit one undoable transaction
└── Recompute and update all views; rollback on unhandled failure
```

## 5.9 Qt/C++ browser architecture

```text
BROWSER CONTROLLER
├── Qt presentation
│   ├── Dock / resizable tree panel
│   ├── QTreeView
│   ├── QAbstractItemModel-based document tree adapter
│   ├── Filter proxy / custom item delegate
│   ├── Search field / visibility toggle / context menu
│   └── Persistent expand and scroll state
├── Browser model roles
│   ├── Object ID / occurrence ID / parent ID / entity type
│   ├── Name / icon / visibility / effective visibility
│   ├── Activation / suppression / editability
│   ├── Error / warning / reference status
│   └── Domain object handle (not raw transient topology as identity)
├── Domain services
│   ├── Document and component graph
│   ├── Shape / occurrence repository
│   ├── Feature and dependency graph
│   ├── Selection service
│   ├── Visibility service
│   ├── Command registry / undo transactions
│   └── Reference resolver
└── Updates
    ├── Model changes → insert / remove / update affected nodes
    ├── Selection changes → synchronized tree selection
    ├── State / visibility changes → affected role updates
    ├── Use stable IDs, not displayed row index, to preserve identity
    ├── Guard against browser ↔ viewport recursive selection events
    └── UI-thread updates after background computation results are accepted
```


# 6. Dropdown and Command Dialog Interaction

## 6.1 Level-wise interaction hierarchy

```text
APPLICATION INTERACTION
└── Level 1 — Workspace
    └── Design
        └── Level 2 — Toolbar tab / contextual mode
            ├── Solid
            ├── Sketch
            ├── Surface
            ├── Mesh
            ├── Form
            ├── Sheet Metal
            ├── Plastic
            ├── Assembly
            ├── Manage
            ├── Utilities
            ├── Automation
            └── NEE Spectrum Integration
                └── Level 3 — Toolbar group / dropdown
                    ├── Create / Modify / Assemble / Configure
                    ├── Construct / Inspect / Insert / Select
                    └── Mode-specific groups
                        └── Level 4 — Command or nested submenu
                            ├── Command ID
                            ├── Availability / required mode
                            ├── Tooltip / shortcut
                            └── Invoke executable command
                                └── Level 5 — Dialog / interaction type
                                    ├── Immediate action
                                    ├── Guided in-canvas command
                                    ├── Modeless command panel
                                    ├── Parameter editor / table
                                    ├── File picker
                                    └── Confirmatory modal dialog
                                        └── Level 6 — Inputs and conditional fields
                                            ├── Geometry references
                                            ├── Numeric values / expressions / units
                                            ├── Mode / subtype / operation
                                            ├── Contextual advanced parameters
                                            └── Selection / output scope
                                                └── Level 7 — Validate and preview
                                                    ├── Field validation
                                                    ├── Selection highlight
                                                    ├── Temporary result
                                                    ├── Warnings / diagnostic state
                                                    └── Final geometry check
                                                        └── Level 8 — Complete command
                                                            ├── OK / Finish / Commit
                                                            ├── Apply (repeatable)
                                                            ├── Reset
                                                            └── Cancel / Close
```

The nested levels are a conceptual interaction path, not a requirement to nest actual Qt widgets eight levels deep. Keyboard shortcuts, command search, context menus and pinned toolbar buttons enter at the same command invocation level.

## 6.2 Standard modeless command panel

```text
┌───────────────────────────────────────────────┐
│ COMMAND NAME                      Help   ×   │
├───────────────────────────────────────────────┤
│ Active component   [Current component      ] │
│ Mode               [Option                 ▼] │
│ Geometry           [Select...          0/1 ] │
│ Optional reference [Select...              ] │
│ Value              [25.00 mm               ] │
│ Direction          [Forward                ▼] │
│ Output             [New Body               ▼] │
│                                               │
│ Advanced settings                          ▾ │
│ ☐ Keep input objects                          │
│ ☑ Preview                                     │
│                                               │
│ [Validation message / warning / progress]     │
│                       [Reset] [OK] [Cancel]   │
└───────────────────────────────────────────────┘
```

```text
COMMAND PANEL
├── Header
│   ├── Command title
│   ├── Help / documentation
│   ├── Pin / collapse (optional)
│   └── Close → Cancel semantics
├── Context summary
│   ├── Active document and component
│   ├── Edit mode
│   └── Output target / configuration where relevant
├── Dynamic input form
│   ├── Input groups
│   │   ├── Primary parameters
│   │   ├── Geometry references
│   │   ├── Direction / transform
│   │   ├── Result / operation
│   │   └── Advanced settings
│   ├── Geometry selection field
│   │   ├── Select / active state
│   │   ├── Eligible object types and cardinality
│   │   ├── Current object name or count
│   │   ├── Replace / clear / remove member
│   │   └── Resolve lost reference
│   ├── Number field
│   │   ├── Value / unit
│   │   ├── Min / max / sign rules
│   │   ├── Parameter name or expression
│   │   ├── Evaluation result
│   │   └── Dimension compatibility
│   ├── Enum / dropdown
│   │   ├── Supported values
│   │   ├── Disabled values and reason
│   │   └── Conditional child fields
│   ├── Checkboxes / radio choices
│   ├── Vector / coordinate field
│   │   ├── X / Y / Z
│   │   ├── Local / global frame
│   │   └── Pick direction or reference
│   ├── Ordered list selector (e.g. loft sections)
│   │   ├── Add / remove
│   │   ├── Reorder
│   │   └── Reverse direction
│   └── File / material / preset selector
├── In-canvas controls
│   ├── Arrow / distance handle
│   ├── Rotation ring / manipulator
│   ├── Axis / plane gizmo
│   ├── Flip direction
│   ├── Editable dimension annotation
│   ├── Temporary selection highlight
│   └── Synchronized dialog values
├── Result panel
│   ├── Preview on / off
│   ├── Temporary preview geometry
│   ├── Warnings / errors
│   ├── Progress / cancellation
│   └── Output summary
└── Footer
    ├── OK / Commit → valid inputs, validated final result
    ├── Apply → commit then reset / retain supported defaults
    ├── Reset → restore initial inputs (not undo committed operations)
    └── Cancel → discard uncommitted inputs and preview
```

## 6.3 Command types and execution patterns

```text
COMMAND EXECUTION TYPES
├── Instant action
│   ├── Show / Hide
│   ├── Select All / Deselect All
│   ├── Fit All / standard view
│   └── Undo / Redo
│       → No geometry dialog; apply action through relevant service
├── Guided pointer command
│   ├── Sketch Line / Arc / Rectangle
│   ├── Sketch constraints / dimensions
│   ├── Point selection
│   └── Measure
│       → Step prompts, transient construction, escape to cancel step or command
├── Modeless geometry command
│   ├── Extrude / Revolve / Sweep / Loft
│   ├── Fillet / Chamfer / Shell
│   ├── Combine / Split Body
│   └── Construct / Align / Joint
│       → Dialog stays available while interacting with viewport and Browser
├── Persistent contextual editor
│   ├── Sketch edit
│   ├── Form edit
│   ├── Flat Pattern edit
│   ├── Component edit
│   └── Mesh edit
│       → Context toolbar; explicit finish / cancel editor
├── Table / management dialog
│   ├── Parameters
│   ├── Materials
│   ├── Configurations
│   └── References
│       → Validate rows; apply as controlled changes
├── File workflow
│   ├── Import / Insert
│   ├── Export
│   └── External link / component library
│       → File selection → format options → placement / preview → result
└── Confirmation / diagnostic dialog
    ├── Dependency-sensitive removal
    ├── Risky mode conversion
    ├── Rebuild / import report
    └── Unsupported operation
        → Confirm meaningful changes; never silently discard data
```

## 6.4 Geometry selection interaction

```text
ACTIVE SELECTION SLOT
├── Initialize
│   ├── Set allowed entity types
│   ├── Set minimum / maximum count
│   ├── Set active document / component scope
│   ├── Accept compatible preselection
│   └── Save previous global selection filters
├── Await selection
│   ├── Hover eligible object → prehighlight
│   ├── Click object / use Browser row
│   ├── Disambiguate overlapping candidates → Select Other
│   ├── Add / remove / replace based on slot rules
│   └── Reject incompatible pick with specific guidance
├── Resolve selected reference
│   ├── Document ID
│   ├── Component occurrence path
│   ├── Object ID
│   ├── Subshape / topology reference strategy
│   ├── Local-to-world transform
│   └── Current geometry revision
├── Populate slot
│   ├── Display object name / count / ordered list
│   ├── Highlight selected entities
│   ├── Check cardinality, compatibility and uniqueness
│   ├── Advance to next required slot when appropriate
│   └── Request preview when required inputs become valid
└── Exit
    ├── Clear slot-specific highlighting
    ├── Restore prior filters
    ├── Restore appropriate selection state
    └── Re-enable normal viewport selection
```

Command restrictions take precedence over a general pick filter. For example, Fillet accepts edges or a supported face-based mode; a selected whole component is not automatically an edge. Camera tools never fill geometry slots. A stale or ambiguously remapped reference requires user repair rather than guessing a new face.

## 6.5 Conditional field architecture

```text
DIALOG SCHEMA
├── Field metadata
│   ├── Stable parameter ID / label / data type
│   ├── Unit dimension and default
│   ├── Required / optional
│   ├── Allowed values / expression policy
│   ├── Validation rule
│   └── Help text
├── Condition rules
│   ├── Show when
│   ├── Enable when
│   ├── Require when
│   ├── Choice list filtered by context
│   └── Clear or cache inactive values under explicit policy
├── Dependency updates
│   ├── Parent mode changes
│   ├── Show / hide relevant fields
│   ├── Re-evaluate selections and numeric bounds
│   ├── Invalidate previous preview
│   └── Rebuild only after coherent input
└── Submission
    ├── Serialize active applicable fields only
    ├── Resolve parameters into canonical units
    ├── Validate field and cross-field constraints
    ├── Pass typed command arguments to engine adapter
    └── Persist supported parameters for future feature editing
```

## 6.6 Detailed example: Extrude

```text
DESIGN → SOLID → CREATE → EXTRUDE
├── Type
│   ├── Solid
│   │   └── Closed sketch profile / planar face
│   └── Thin wall
│       ├── Eligible open or closed profile(s)
│       ├── Wall thickness
│       └── Wall side (inside / outside / symmetric where defined)
├── Profiles
│   ├── Select one / multiple compatible profiles
│   ├── Preview selected areas
│   └── Clear / replace selection
├── Start
│   ├── Profile plane
│   ├── Offset
│   │   └── Offset distance
│   └── From object
│       └── Start reference
├── Direction
│   ├── One side
│   │   ├── Side 1 extent type
│   │   ├── Side 1 extent parameters
│   │   └── Taper angle
│   ├── Two sides
│   │   ├── Side 1 extent / taper
│   │   └── Side 2 extent / taper
│   └── Symmetric
│       ├── Half length / full length convention
│       └── Compatible symmetric extent parameters
├── Extent type (per applicable side)
│   ├── Distance
│   │   └── Distance value
│   ├── Through all
│   │   └── Target scope required where applicable
│   ├── To object
│   │   ├── Target face / plane / supported object
│   │   └── Offset from target (where supported)
│   └── Until next face
│       └── Eligible target geometry / direction
├── Operation
│   ├── New Body
│   │   └── Name / active component
│   ├── New Component
│   │   └── Component name / parent
│   ├── Join
│   │   └── Compatible intersecting or touching target(s)
│   ├── Cut
│   │   └── Selected target body or bodies
│   └── Intersect
│       └── Selected compatible target bodies
├── Advanced
│   ├── Flip direction
│   ├── Keep relevant input objects where supported
│   └── Tolerance policy (if exposed)
├── Preview
│   ├── Extrusion direction arrow
│   ├── Distance / angle annotation
│   ├── Translucent or distinctly styled temporary result
│   ├── Report missing / invalid profiles
│   └── Report non-intersecting or invalid boolean operation
└── OK / Apply / Cancel
```

Illustrative default panel:

```text
┌───────────────────────────────────────────┐
│ EXTRUDE                         Help   × │
├───────────────────────────────────────────┤
│ Type           [Solid                  ▼] │
│ Profiles       [1 profile selected     ×] │
│ Start          [Profile Plane          ▼] │
│ Direction      [One Side               ▼] │
│ Extent         [Distance               ▼] │
│ Distance       [25.00 mm                ] │
│ Taper Angle    [0.00°                   ] │
│ Operation      [New Body               ▼] │
│                                           │
│ Advanced Options                       ▸ │
│ ☑ Preview                                 │
│ Ready                                     │
│                         [OK]    [Cancel]  │
└───────────────────────────────────────────┘
```

Validation: require valid input profiles and start reference, non-degenerate extent, supported direction and operation; target bodies for booleans; final result must satisfy expected topology. A selected profile's visibility and linked sketch references are managed without destroying its source.

## 6.7 Additional command dialogue examples

```text
FILLET — Solid / Modify
├── Input
│   ├── Edges / applicable face-based selection
│   └── Tangent propagation
├── Type
│   ├── Constant radius → radius
│   ├── Variable radius → ordered points / radius values
│   └── Other modes only if supported
├── Continuity / corner options (engine-dependent)
├── Preview / failed edges
└── Commit → update body / feature

SKETCH LINE — Sketch / Create
├── Activate sketch / local frame
├── Pick start point or enter coordinates
├── Pick end point or enter length and angle
├── Infer candidate snaps/constraints
├── Confirm segment
├── Continue polyline or finish
└── Cancel → discard unfinished segment; retain previously committed segments per editor policy

OFFSET PLANE — Construct / Planes
├── Select reference plane / planar face
├── Offset value / expression
├── Flip normal
├── Preview construction plane
├── Associative option where supported
└── Create reference plane under Construction

SECTION ANALYSIS — Inspect
├── Select plane / face / axis as applicable
├── Offset / flip
├── Select clipped body / component scope
├── Cap / display / legend
├── Update clipping preview
└── Save named analysis or close transient result

IMPORT CAD — Insert
├── Select supported file
├── Detect format / units / hierarchy
├── Import as assembly / bodies / reference
├── Preserve names / colours
├── Placement / coordinate mapping
├── Validate / heal where supported
├── Linked / embedded
├── Import diagnostics
└── Commit only accepted objects; summarize any skipped or unsupported data

JOINT — Assembly
├── Select first component reference / origin
├── Select second component reference / origin
├── Joint type
│   ├── Rigid (no relative DOF)
│   ├── Revolute (rotation about axis)
│   ├── Slider (translation along axis)
│   ├── Cylindrical (rotation + translation along axis)
│   ├── Pin-slot (supported rotation / translation)
│   ├── Planar (in-plane translation / rotation)
│   └── Ball (rotational DOF)
├── Local frames / orientation / flip
├── Offsets / limits applicable to enabled DOF
├── Position preview / constraint solver status
└── Commit joint and solved placement if valid
```

The command-specific input catalogue for other tools remains in Section 3. Dialog constraints are evaluated for the active operation and actual engine capabilities.

## 6.8 State machine and user interaction during an active command

```text
COMMAND STATE MACHINE
├── Idle
│   └── Invoke → eligibility check
├── Ineligible
│   └── Explain reason → Idle
├── Initialize
│   ├── Snapshot document revision and context
│   ├── Create transient command session
│   └── Load defaults / accept valid preselection
├── Collecting Inputs
│   ├── Missing required fields → prompt, OK disabled
│   ├── Invalid inputs → explain, OK disabled
│   ├── Valid inputs → Ready or Preview Pending
│   └── Cancel → Cancelling
├── Preview Pending
│   └── Debounce input changes → Preview Running
├── Preview Running
│   ├── New input → invalidate old result and queue latest
│   ├── Cancellation → discard outdated result
│   ├── Success → Preview Ready
│   └── Failure → Preview Error
├── Preview Ready / Ready without preview
│   ├── Change input → Collecting Inputs
│   ├── OK / Apply → Final Validation and Commit
│   └── Cancel → Cancelling
├── Preview Error
│   ├── Change inputs / repair references → Collecting Inputs
│   └── Cancel → Cancelling
├── Final Validation and Commit
│   ├── Check references and document revision
│   ├── Execute final operation / validate result
│   ├── Commit transaction → Completed
│   └── Failure → Rollback → return editable error state
├── Completed
│   ├── Update Browser / Timeline / viewport
│   ├── Apply → new session for repeatable command
│   └── OK → cleanup / Idle
└── Cancelling
    ├── Stop or safely abandon pending jobs
    ├── Discard preview and uncommitted changes
    ├── Restore filters and edit context
    └── Idle
```

```text
ACTIVE COMMAND INPUT ROUTING
├── Clicking viewport geometry → active selection slot / command step
├── Browser selection → same slot resolver (if permitted)
├── Mouse drag on manipulator → parameter changes
├── Mouse navigation gesture → camera movement only
├── Keyboard numeric input → focused field / in-canvas dimension
├── Enter → commit field or accept current step; commit command only when appropriate
├── Escape
│   ├── Close open submenu first
│   ├── Cancel unfinished in-canvas step where applicable
│   └── Cancel active command when no child interaction remains
├── Tab / Shift+Tab → focus navigation
├── Other editing command → finish/cancel current command before conflicting action
├── Switch document → explicitly finish/cancel or safely preserve supported draft
└── Close active document → handle uncommitted command then unsaved document changes
```

## 6.9 Preview, validation, errors and undo

```text
PREVIEW SYSTEM
├── Build transient preview request
│   ├── Typed inputs
│   ├── Reference snapshot / revision
│   └── Request sequence ID
├── Compute
│   ├── Debounce parameter edits
│   ├── Background worker where engine permits
│   ├── Serialize non-thread-safe operations
│   └── Never mutate committed document during preview
├── Display
│   ├── Overlay / ghost result
│   ├── Affected geometry highlight
│   ├── Manipulators / annotations
│   ├── Loading and warning status
│   └── Discard stale asynchronous results
└── Clear on cancel, commit, document change or preview off

VALIDATION
├── Input field
│   ├── Required
│   ├── Numeric / unit / expression validity
│   ├── Parameter cycle / unevaluated expression
│   └── Range and dimension compatibility
├── Selection
│   ├── Entity type / count / uniqueness
│   ├── Ownership / editability
│   ├── Stale or lost topology reference
│   └── Selection scope
├── Geometry
│   ├── Degenerate input
│   ├── Non-closed profile where solid requires closure
│   ├── Invalid intersection / boolean
│   ├── Non-manifold or invalid topology
│   └── Operation-specific tolerance / continuity
├── Dependency
│   ├── Illegal cyclic relationship
│   ├── Broken downstream references
│   └── Unsupported configuration state
└── Feedback
    ├── Field message → offending input
    ├── Canvas highlight → offending geometry where known
    ├── Warning → non-blocking only when safe and clearly explained
    ├── Error → block commit
    └── Detailed kernel diagnostic and repair suggestion when available

UNDOABLE COMMIT
├── Snapshot / begin document transaction
├── Apply validated command arguments
├── Create or replace model objects and feature definitions
├── Update stable object references / dependency graph
├── Rebuild and validate affected dependants
├── Success
│   ├── Commit transaction
│   ├── Append one logical Undo record
│   ├── Clear incompatible Redo branch
│   └── Mark document dirty and notify views
└── Failure
    ├── Roll back model and graph
    ├── Preserve previous successful committed state
    ├── Discard preview
    └── Report failure and return to correction state
```

## 6.10 Qt/C++ command system architecture

```text
COMMAND FRAMEWORK
├── CommandRegistry
│   ├── Stable command ID → command definition
│   ├── Display name / icon / shortcut / placement aliases
│   ├── Eligibility predicate
│   ├── Dialog schema / parameter model
│   └── Command factory / executor
├── MenuController
│   ├── Creates toolbar groups and menus
│   ├── Resolves available command IDs
│   ├── Binds QAction or custom controls to same command
│   └── Observes mode / selection / document changes
├── CommandSession
│   ├── Current document / component / edit context
│   ├── Typed input model / expressions
│   ├── Selection slots
│   ├── Lifecycle state
│   └── Cancellation / revision token
├── CommandPanel
│   ├── Qt docked or floating modeless panel
│   ├── Data-driven field widgets
│   ├── Conditional visibility / enabled state
│   └── Validation and focus feedback
├── SelectionController
│   ├── Central selection service
│   ├── Viewport picking
│   ├── Browser selection bridge
│   └── Command-specific filter scope
├── PreviewController
│   ├── Schedule / cancel preview
│   ├── Engine adapter / thread policy
│   └── Overlay and latest-result guard
├── Geometry/Domain Command Executor
│   ├── Explicit typed inputs
│   ├── Geometry kernel adapter
│   ├── Feature / dependency / assembly updates
│   └── Transaction and Undo manager
└── Event notifications
    ├── Model changed
    ├── Selection changed
    ├── Feature committed / edited
    ├── Browser objects changed
    ├── Viewport presentation invalidated
    └── Status / command completed
```


# 7. Viewport Navigation Mind Map

## 7.1 Viewport structure and controls

The central viewport displays committed model geometry, transient command previews, selection feedback and visible engineering overlays. Navigation is independent of modelling: moving the camera must never change model coordinates, geometry, feature history or assembly placements.

```text
┌───────────────────────────────────────────────────────────────────────┐
│ [Active view / projection]                           [Home]          │
│                                                      ┌──────────┐    │
│                                                      │ ViewCube │    │
│                                                      └──────────┘    │
│                                                                       │
│                       CAD GEOMETRY                                   │
│                  (solids / surfaces / meshes)                         │
│                                                                       │
│                  Selection / command previews         Command         │
│                                                       panel           │
│                                                                       │
│     Z                                                                 │
│     ↑                                                                 │
│     O→ X         [Orbit] [Pan] [Zoom] [Display] [Grid] [Layout]         │
└───────────────────────────────────────────────────────────────────────┘
```

```text
3D VIEWPORT
├── Scene
│   ├── Solid / Surface / Sheet Metal geometry
│   ├── Mesh / Form geometry
│   ├── Sketches / construction geometry
│   ├── Assembly occurrence instances
│   ├── Canvases / decals / external references
│   ├── Analysis overlays / named regions
│   └── Temporary command previews
├── Orientation widgets
│   ├── Home button
│   ├── ViewCube / orientation control
│   └── Axis triad (X / Y / Z)
├── Navigation toolbar
│   ├── Orbit
│   ├── Pan
│   ├── Zoom
│   ├── Zoom Window
│   ├── Fit All / Fit Selected
│   ├── Look At
│   ├── Previous / Next View
│   └── Reset Camera
├── Display Settings
│   ├── Visual style
│   ├── Camera projection
│   ├── Environment / lighting
│   ├── Geometry visibility
│   ├── Section clipping / analysis overlay
│   └── Rendering performance
├── Grid and Snaps
│   ├── Work plane / grid
│   ├── Grid settings
│   ├── Snap rules
│   └── Coordinate readout
├── Viewport Layout
│   ├── Single view
│   ├── Two horizontal / two vertical
│   ├── Four views
│   └── Active viewport / linked cameras
├── In-canvas interaction
│   ├── Hover / preselection
│   ├── Selection and region selection
│   ├── Select Other / object disambiguation
│   ├── Drag manipulators
│   ├── Editable dimensions
│   └── Context menu / command prompts
└── Status
    ├── Active view / projection / command
    ├── Cursor coordinate / units
    ├── Selected entity count
    ├── Performance / processing state (where enabled)
    └── Error / warning messaging
```

## 7.2 ViewCube, named orientations and axis triad

```text
VIEWCUBE
├── Home
│   ├── Restore default home camera
│   ├── Set current view as Home
│   └── Reset to default Home
├── Faces — six standard orthogonal directions
│   ├── Front
│   ├── Back (Rear)
│   ├── Left
│   ├── Right
│   ├── Top
│   └── Bottom
├── Edges — 12 adjacent-face directions
│   ├── Front-Top / Front-Bottom
│   ├── Front-Left / Front-Right
│   ├── Back-Top / Back-Bottom
│   ├── Back-Left / Back-Right
│   ├── Top-Left / Top-Right
│   └── Bottom-Left / Bottom-Right
├── Corners — eight three-face directions
│   ├── Front-Top-Left / Front-Top-Right
│   ├── Front-Bottom-Left / Front-Bottom-Right
│   ├── Back-Top-Left / Back-Top-Right
│   └── Back-Bottom-Left / Back-Bottom-Right
├── Isometric
│   ├── Default isometric orientation
│   ├── Alternative corner directions
│   └── Orthographic / perspective projection remains explicit
├── Rotate view
│   ├── Roll clockwise / counterclockwise (90°)
│   ├── Drag to freely orient camera
│   └── Snap to eligible orientation (optional)
├── Orientation menu
│   ├── Set current as Front (view convention only)
│   ├── Set current as Top (view convention only)
│   ├── Reset standard orientations
│   ├── Capture Named View
│   └── Show / Hide orientation widget
└── Axis triad
    ├── Global X / Y / Z
    ├── Active component local axes (optional distinct indication)
    ├── Rotate with camera
    └── Click axis (optional) → look along axis
```

The widget adjusts the camera, not geometry or engineering coordinate systems. Default orientation follows the configured document axes. View changes preserve target and zoom where sensible, with an optional Fit on view change preference.

## 7.3 Navigation commands

```text
NAVIGATION
├── Orbit
│   ├── Free Orbit
│   │   ├── Trackball / arcball rotation
│   │   ├── Rotate around pivot
│   │   └── Roll permitted
│   ├── Constrained Orbit
│   │   ├── Preserve chosen up-axis convention
│   │   ├── Horizontal / vertical rotation
│   │   └── Prevent unstable pole behaviour
│   ├── Orbit Centre
│   │   ├── Current camera target
│   │   ├── Model bounding centre
│   │   ├── Selected object centre
│   │   └── Pick pivot point
│   ├── Drag sensitivity / invert
│   └── Exit Orbit tool → restore normal picking
├── Pan
│   ├── Translate camera and target together
│   ├── Screen-plane translation
│   ├── Speed scaled to zoom
│   └── Keep orientation unchanged
├── Zoom
│   ├── Mouse wheel / touchpad pinch where supported
│   ├── Drag zoom control
│   ├── Zoom at cursor / viewport centre
│   ├── Orthographic → adjust view scale
│   ├── Perspective → adjust camera distance or focal length according to mode
│   └── Minimum / maximum sensible scale and clipping updates
├── Zoom Window
│   ├── Activate window tool
│   ├── Drag rectangle
│   ├── Compute rectangle fit
│   ├── Preserve orientation / projection
│   └── Return to selection tool
├── Fit All
│   ├── Compute bounds of visible eligible geometry
│   ├── Exclude infinite construction planes and screen overlays
│   ├── Include actual visible occurrences' transforms
│   ├── Adjust camera target / scale / clipping
│   └── Empty scene → stable default view / informative state
├── Fit Selected
│   ├── Resolve selected visible objects or subshapes
│   ├── Compute combined bounds
│   ├── Frame selection with margin
│   └── No eligible selection → disable / explain
├── Look At
│   ├── Selected planar face / construction plane / sketch plane
│   ├── Choose view normal / flipped normal
│   ├── Orient view to stable in-plane axes
│   └── Non-planar face → require defined point and local normal mode where supported
├── Previous / Next View
│   ├── Camera history separate from model Undo/Redo
│   ├── Restore camera and projection
│   └── Bound history per viewport
├── Named Views
│   ├── Restore predefined orientation
│   ├── Capture camera as custom view
│   ├── Restore saved camera / optional display state
│   └── Update / rename / delete custom view
└── Reset Camera
    ├── Default orientation
    ├── Default target
    ├── Default projection / zoom
    └── Fit model if appropriate
```

## 7.4 Camera projection and view parameters

```text
CAMERA
├── Projection
│   ├── Orthographic
│   │   ├── Parallel projection
│   │   ├── View scale / framing
│   │   └── Default for precise engineering and sketch views
│   └── Perspective
│       ├── Field of view / focal length option
│       ├── Near and far clipping
│       └── Camera distance / perspective framing
├── Camera state
│   ├── Eye / position
│   ├── Target / pivot
│   ├── Up vector or orientation quaternion
│   ├── Projection type
│   ├── Orthographic scale or perspective FOV
│   ├── Near / far planes
│   └── Viewport aspect ratio (derived)
├── Camera transition
│   ├── Instant
│   ├── Smooth timed transition (optional)
│   ├── Interrupt on new user input
│   └── Avoid unstable flips and invalid clipping during transition
└── Coordinate conversion
    ├── Screen pixel → pick ray or unprojected view coordinate
    ├── Ray → geometry intersection
    ├── World coordinate → active component local coordinate
    ├── World coordinate → sketch frame coordinate
    └── Project selected point → screen annotation
```

## 7.5 Display settings mind map

```text
DISPLAY SETTINGS
├── Visual Style
│   ├── Shaded
│   ├── Shaded with Edges
│   ├── Wireframe
│   ├── Hidden Line (visible edges; hidden edges removed)
│   ├── Hidden Edges Visible (distinguished hidden lines)
│   ├── Transparent / X-ray
│   ├── Mesh Facets / Mesh Edges (where relevant)
│   └── Form Control Cage / Smooth Surface (form mode)
├── Appearance and colour
│   ├── Material appearance
│   ├── Body / component colour overrides
│   ├── Face / region colour overrides (where supported)
│   ├── Default neutral CAD theme
│   ├── Selection highlight / prehighlight
│   └── Error / warning / analysis colour legend
├── Background / Environment
│   ├── Solid colour
│   ├── Gradient
│   ├── Light / Dark / System preference
│   ├── Engineering ground plane
│   └── Optional environment map
├── Lighting
│   ├── Default studio lighting
│   ├── Directional / ambient lights
│   ├── Headlight (camera-relative)
│   ├── Light intensity
│   └── Shadows / reflections (where render backend supports)
├── Object display
│   ├── Show / Hide selected
│   ├── Show All (within scope)
│   ├── Isolate / Unisolate
│   ├── Ghost other components
│   ├── Show / Hide Origins
│   ├── Show / Hide Sketches
│   ├── Show / Hide Construction geometry
│   ├── Show / Hide Joint origins
│   ├── Show / Hide Mesh / Form cages
│   └── Show / Hide Analysis / reference image overlays
├── Section Clipping
│   ├── Temporary clipping plane
│   ├── Reference plane / orientation
│   ├── Offset / flip
│   ├── Clipping scope
│   ├── Cap display / colour (if supported)
│   ├── Add / remove clipping plane
│   ├── Restore uncut display
│   └── Save as Section Analysis via Inspect
├── Analysis presentation
│   ├── Enable active analysis overlays
│   ├── Colour map / range / legend
│   ├── Show labels / vector arrows / sampling points
│   ├── Inspect value at cursor where available
│   └── Clear overlay without deleting saved analysis
└── Performance
    ├── Tessellation quality (visual meshing, not simulation mesh)
    ├── Curve / edge drawing quality
    ├── Anti-aliasing
    ├── Level of detail / progressive rendering where supported
    ├── Disable expensive shadows / overlays while navigating (optional)
    ├── GPU capabilities / software fallback policy
    └── Redraw / refresh presentation
```

Display shading, tessellation and section clipping must not mutate source geometry. A visually tessellated solid remains the exact modelling representation in the document.

## 7.6 Grid, work planes and snaps

```text
GRID AND SNAPS
├── Grid visibility
│   ├── Show / Hide layout grid
│   ├── Show / Hide origin axes
│   └── Show / Hide sketch grid
├── Work plane
│   ├── XY / YZ / XZ
│   ├── Active sketch plane
│   ├── Custom construction plane
│   ├── Active component coordinate frame
│   └── Reset to default
├── Grid spacing
│   ├── Automatic (view-adaptive display)
│   ├── Manual
│   │   ├── Major spacing
│   │   └── Minor spacing / subdivisions
│   ├── Unit-aware labels
│   └── Grid extents / display density
├── Snap to Grid
│   ├── On / Off
│   ├── Snap increment
│   └── Grid origin / alignment
├── Snap to Point
│   ├── Vertex / endpoints
│   ├── Midpoint
│   ├── Centre point
│   ├── Intersection
│   ├── Quadrant / reference points (where supported)
│   └── Sketch / construction points
├── Snap to Geometry
│   ├── Nearest point on eligible edge / curve
│   ├── Existing sketch geometry
│   ├── Surface point (3D selection where supported)
│   ├── Perpendicular / tangent inference
│   ├── Horizontal / vertical alignment
│   └── Extension / projected guide
├── Angular snap
│   ├── On / Off
│   ├── Angle step
│   └── Relative / absolute mode where available
├── Snap feedback
│   ├── Candidate marker / guideline
│   ├── Candidate type label
│   ├── Priority / proximity threshold in screen pixels
│   ├── Reject invalid or out-of-scope candidates
│   └── Temporary disable / explicit numeric input
└── Coordinate readout
    ├── Global X / Y / Z
    ├── Active component local coordinates
    ├── Sketch U / V
    ├── Units / precision
    └── No valid intersection → indicate no world/plane position
```

A snap is a temporary candidate position; a constraint is a stored geometric relationship. In Sketch mode, infer and preview eligible automatic constraints before committing according to the sketch solver policy. Do not convert every navigation or hover event into constraints.

## 7.7 Sketch viewport navigation and palette

```text
DESIGN → SKETCH EDIT MODE
├── Enter sketch
│   ├── Resolve sketch support plane and local coordinates
│   ├── Save previous 3D camera / view state
│   ├── Look At sketch plane (optional auto-orient)
│   ├── Prefer orthographic view
│   └── Activate Sketch toolbar and palette
├── Sketch Palette
│   ├── Look At
│   ├── Sketch Grid
│   ├── Snap
│   ├── Slice (display clipping only)
│   ├── Show Profiles
│   ├── Show Points
│   ├── Show Dimensions
│   ├── Show Constraints
│   ├── Show Projected Geometry
│   ├── Construction / Centreline (geometry creation mode)
│   └── 3D Sketch (optional distinct mode)
├── 2D viewport
│   ├── Pan / zoom / fit
│   ├── Standard plane orientation
│   ├── Cursor U / V coordinates
│   ├── Selection of sketch entities / profile regions
│   ├── Inferred snaps and constraint preview
│   └── Optional orbit to inspect surrounding geometry
├── 3D sketch mode (optional)
│   ├── Choose active drawing plane / axis
│   ├── Set point coordinates in local or global frame
│   ├── Orbit freely with depth-aware picking
│   ├── Display spatial guides / work planes
│   └── Validate spatial constraints according to solver capability
└── Exit sketch
    ├── Finish Sketch → validate and commit sketch edit
    ├── Cancel Sketch → restore uncommitted state
    ├── Restore applicable camera and selection state
    └── Return to previous modelling tab
```

## 7.8 Multi-viewport layout

```text
VIEWPORT LAYOUT
├── Single View
│   └── One active 3D camera
├── Two Horizontal Views
│   ├── Upper viewport (e.g. Top)
│   └── Lower viewport (e.g. Isometric)
├── Two Vertical Views
│   ├── Left viewport (e.g. Front)
│   └── Right viewport (e.g. Isometric)
├── Four Views
│   ├── Front
│   ├── Top
│   ├── Right
│   └── Isometric / free camera
├── Layout controls
│   ├── Set active viewport
│   ├── Resize splitters
│   ├── Maximize selected viewport / restore layout
│   ├── Reset layout
│   └── Persist per-document or application layout preference
├── Camera state
│   ├── Independent cameras by default
│   ├── Link pan / zoom (optional)
│   ├── Link orientation (optional)
│   └── Fit active / all viewports
└── Shared model and interaction
    ├── Same committed document / geometry in all views
    ├── Shared selection model
    ├── Shared active command and preview
    ├── Select in one view → update highlight across views
    ├── Independent display styles where supported
    └── Coordinate manipulator input through active viewport
```

## 7.9 Mouse, keyboard and touchpad controls

Proposed default NEE CAD bindings — user-configurable, not copied from another application's proprietary UI. Do not bind a gesture to two active operations at once.

| Input | Proposed normal action | During active command |
|---|---|---|
| Left click | Select eligible geometry | Pick active selection slot / command point |
| Left drag from empty canvas | Window/crossing selection if enabled | Region selection only if allowed |
| Ctrl + left click | Toggle selection membership | Add/remove members in multi-selection slot |
| Middle drag | Pan | Pan without affecting input |
| Shift + middle drag | Orbit | Orbit without editing geometry |
| Wheel scroll | Zoom at cursor | Zoom without editing geometry |
| Right click | Context menu | Options relevant to command or current step |
| Esc | Clear selection when idle | Dismiss menu or cancel current interaction |
| F | Fit All | Fit viewport without commit |
| Shift + F | Fit Selected | Fit eligible selected geometry |
| Home | Home camera | Home camera, no geometry change |

```text
INPUT PREFERENCES
├── Navigation profile / custom bindings
├── Mouse button and modifier mappings
├── Zoom direction / speed
├── Orbit mode / sensitivity
├── Pan speed
├── Precise geometry picking threshold
├── Touchpad
│   ├── Two-finger pan (where supported)
│   ├── Pinch zoom
│   └── Configurable orbit gesture where available
├── Optional 3D navigation device integration
└── Reset defaults / detect shortcut conflicts
```

## 7.10 Picking and interaction priority

```text
VIEWPORT INPUT ROUTER
├── Pointer event → determine active viewport and local pixel
├── Hit-test overlay controls first
│   ├── ViewCube / Home
│   ├── Navigation toolbar
│   ├── Manipulator / editable dimension
│   └── Command panel / context menu (separate widget)
├── If navigation gesture
│   ├── Enter camera tool mode
│   ├── Suppress geometry picking
│   └── Restore input mode when gesture ends
├── Otherwise test geometry
│   ├── Convert screen point to pick ray
│   ├── Find candidate intersections
│   ├── Apply visibility / select-through mode
│   ├── Apply selection priority and command filters
│   ├── Rank candidate distance / depth
│   └── Disambiguate using Select Other when required
├── Hover
│   ├── Prehighlight eligible candidate
│   └── Show minimal useful entity info
├── Click / region select
│   ├── Add / toggle / replace selection
│   ├── Resolve subshape or occurrence ID
│   ├── Notify centralized selection service
│   └── Update Browser and active command
└── Camera/geometry input arbitration
    ├── Manipulator capture overrides scene picking until release
    ├── Camera navigation never commits model feature
    ├── Overlay hit does not pick geometry behind it
    ├── Exclude hidden/suppressed entities unless explicit eligible selection mode
    └── Cancel stale interaction if document or active context changes
```

## 7.11 Viewport contextual actions and screenshot

```text
EMPTY VIEWPORT CONTEXT MENU
├── Repeat Last Command (if eligible)
├── Create Sketch
├── Command Search
├── Orbit / Pan / Zoom Window
├── Fit All
├── Home View
├── Previous View
├── Display Settings
├── Grid / Snaps
└── Capture Screenshot

SELECTED ENTITY CONTEXT MENU
├── Entity-type command group (see §5 browser/context actions)
├── Fit Selected
├── Look At (eligible planar entity)
├── Isolate / Show / Hide
├── Measure / Properties
├── Select Other / Connected
├── Reveal in Browser
└── Find related feature in Timeline

SCREENSHOT
├── Active viewport / all viewports
├── Current resolution / custom export size (where supported)
├── Include / exclude grid, orientation widgets and annotations
├── Include / exclude analysis overlay
├── Transparent background (where supported)
├── Save image to user-selected path
└── No modification of model geometry
```

## 7.12 Qt/C++ viewport architecture

```text
VIEWPORT SUBSYSTEM
├── ViewportHost
│   ├── Qt central widget / native rendering integration
│   ├── Splitter-based multi-view layout
│   ├── Active viewport tracking
│   └── Resize / DPI / focus events
├── Rendering adapter
│   ├── Geometry presentation (e.g. OCCT AIS where adopted)
│   ├── Tessellation and display cache
│   ├── Instance transforms
│   ├── Lighting / styles / clipping
│   ├── Scene overlay layer
│   └── Context loss / resource lifetime handling
├── CameraController per viewport
│   ├── Orientation and projection
│   ├── Orbit / pan / zoom / fit
│   ├── Named views / view history
│   └── Clipping and viewport aspect management
├── InputRouter
│   ├── Qt pointer / keyboard / gesture events
│   ├── Overlay hit testing
│   ├── Navigation tool states
│   ├── Entity picking / selection modes
│   └── Command manipulator routing
├── Presentation mapping
│   ├── Persistent domain object and occurrence ID
│   ├── Current shape / mesh presentation
│   ├── Pickable subshape resolution
│   ├── Visibility / highlight state
│   └── Revision and invalidation handling
├── Grid / SnapController
│   ├── Work plane basis
│   ├── Screen-to-model projection
│   ├── Candidate snapping
│   └── Coordinate / inference overlays
├── Preview and Analysis overlays
│   ├── Temporary geometry / manipulator / measurements
│   ├── Per-command session identifier
│   ├── Analysis colour map and legend
│   └── Clear / update on session or model revision
└── Synchronization
    ├── Document change → presentation update
    ├── Selection service → highlight all linked views
    ├── Browser visibility → scene visibility state
    ├── Timeline rebuild → invalidate changed shapes
    ├── Command preview → transient render layer
    └── Camera changes → redraw only, not feature history
```

# Integration summary — how Sections 3–7 work together

```text
USER
├── Toolbar / shared dropdown (Sections 3–4)
├── Browser tree / context action (Section 5)
├── Keyboard shortcut / command search
└── Viewport context action (Section 7)
          │
          ▼
    Command Registry
          │
          ▼
    Command Session + Dialog (Section 6)
          │
          ├── Selection service ◄──► Browser
          │          ▲
          │          └────────────► Viewport picking / highlighting
          │
          ├── Parameter model ◄──► Dialog / in-canvas manipulator
          │
          ├── Preview service ─────► Viewport transient overlay
          │
          ▼
    Validate + execute transaction
          │
          ▼
    Document model + geometry kernel + feature/dependency graph
          │
          ├──► Browser updates (objects and states)
          ├──► Timeline updates (parametric feature history)
          ├──► Viewport updates (committed geometry)
          └──► Undo/Redo + saveable document changes

VIEWPORT CAMERA / DISPLAY
    └── Navigation and display controller → redraw only
        (does not modify geometry or feature history)
```

## Acceptance checks for engineering implementation

- All shared toolbar placements invoke the same stable registered command IDs; availability responds to active edit mode, selection, engine support and read-only state.
- Browser selection, viewport selection and supported command inputs remain synchronized without recursive update loops.
- Creating, editing, removing, suppressing, undoing or redoing model objects updates the Browser, Timeline (where applicable), and viewport consistently.
- Multiple occurrences can reference the same component definition, but have distinct instance identity and transforms. Activating and editing affects the intended definition.
- Conditional fields never submit inactive stale values. Invalid or missing geometry references block execution with actionable feedback.
- Preview results do not become persistent geometry before commit. Cancel clears uncommitted previews; late asynchronous results cannot overwrite a newer preview.
- Command failures roll back the affected transaction without losing previously committed work.
- Camera navigation, fit, orientation, projection, visual style and clipping remain distinct from geometry modification.
- Picking resolves the intended object and occurrence in every view. Hidden, suppressed and inactive objects obey the specified selection policy.
- Optional commands are gated and accurately labelled until their implementations, translators and validation are available.


