# 3. Design Workspace — Complete Toolbar Mind Map

NEE CAD | Expanded engineering requirements for Qt 6 / C++ geometry modelling

This is the proposed NEE CAD command catalogue, not a claim of exact menu parity with another CAD product or of implemented OCCT features. A dropdown contains executable commands and may open submenus. Children below an executable command are its variants, modes, options or conditional dialog fields, not necessarily toolbar buttons. Values, units and lists are data-driven. Shared menus are defined once in full in §3.13, reused wherever named; the assembly and configuration groups are fully defined in §3.9 and §3.10. No manufacturing, standalone simulation, drawing, rendering or animation toolbars are expanded here.

## 3.1 Workspace Selector and common design toolbar

```text
DESIGN
├── Workspace selector
│   ├── Design
│   ├── Drawing
│   ├── Render
│   └── Animation
├── Design tabs
│   ├── Solid
│   ├── Sketch (contextual: while editing a sketch)
│   ├── Surface
│   ├── Mesh
│   ├── Form (contextual: while editing a freeform body)
│   ├── Sheet Metal
│   ├── Plastic
│   ├── Assembly
│   ├── Manage
│   ├── Utilities
│   ├── Automation
│   └── NEE Spectrum Integration
├── Contextual modes
│   ├── Sketch editing
│   ├── Form editing
│   ├── Flat Pattern editing
│   ├── Component editing
│   ├── Direct editing
│   ├── Feature editing
│   ├── Configuration editing
│   ├── Mesh editing
│   └── Reference editing
├── Common quick actions
│   ├── New Design
│   ├── Open
│   ├── Save
│   ├── Save As
│   ├── Undo
│   ├── Redo
│   ├── Repeat Last Command
│   ├── Command Search
│   ├── Cancel Active Command
│   ├── Finish Active Edit
│   ├── Recompute Design
│   └── Switch Active Component
└── Toolbar customization
    ├── Show / hide tab
    ├── Show / hide group
    ├── Pin command
    ├── Unpin command
    ├── Reorder commands
    ├── Reset toolbar
    └── Keyboard shortcuts
```

## 3.2 Solid

```text
SOLID
├── CREATE
│   ├── Create Sketch
│   │   ├── Select plane / planar face
│   │   ├── Use origin plane
│   │   ├── Use existing construction plane
│   │   ├── 2D Sketch
│   │   └── 3D Sketch (if enabled)
│   ├── Derive
│   │   ├── Source document / component
│   │   ├── Bodies / sketches / construction geometry / parameters
│   │   ├── Linked / independent
│   │   ├── Link parameters
│   │   ├── Update from source
│   │   └── Break link
│   ├── Extrude
│   │   ├── Profiles / planar faces
│   │   ├── Type
│   │   │   ├── Solid
│   │   │   └── Thin wall
│   │   ├── Start
│   │   │   ├── Profile plane
│   │   │   ├── Offset
│   │   │   └── From object
│   │   ├── Direction
│   │   │   ├── One side
│   │   │   ├── Two sides
│   │   │   └── Symmetric
│   │   ├── Extent
│   │   │   ├── Distance
│   │   │   ├── Through all
│   │   │   ├── To object
│   │   │   └── Until next face
│   │   ├── Taper angle
│   │   ├── Thin wall
│   │   │   ├── Thickness
│   │   │   └── Wall side (inside / outside / symmetric)
│   │   ├── Operation
│   │   │   ├── New Body
│   │   │   ├── New Component
│   │   │   ├── Join
│   │   │   ├── Cut
│   │   │   └── Intersect
│   │   └── Target bodies
│   ├── Revolve
│   │   ├── Profile
│   │   ├── Axis
│   │   ├── Direction
│   │   │   ├── One side
│   │   │   ├── Two sides
│   │   │   └── Symmetric
│   │   ├── Extent
│   │   │   ├── Angle
│   │   │   ├── Full revolution
│   │   │   └── To object
│   │   ├── Thin wall / thickness
│   │   └── Operation (New Body / New Component / Join / Cut / Intersect)
│   ├── Sweep
│   │   ├── Profile
│   │   ├── Path
│   │   ├── Profile orientation
│   │   │   ├── Perpendicular
│   │   │   ├── Parallel
│   │   │   ├── Fixed direction
│   │   │   ├── Guide rail
│   │   │   └── Guide surface
│   │   ├── Extent / distance along path
│   │   ├── Twist angle
│   │   ├── Taper angle
│   │   ├── Scale along path
│   │   ├── Solid / thin wall
│   │   └── Operation (New Body / New Component / Join / Cut / Intersect)
│   ├── Loft
│   │   ├── Profiles / ordered sections
│   │   ├── Rails
│   │   ├── Centreline
│   │   ├── Closed loft
│   │   ├── End conditions
│   │   │   ├── Free
│   │   │   ├── Direction
│   │   │   ├── Tangent
│   │   │   └── Curvature continuous
│   │   ├── Tangent direction / magnitude
│   │   ├── Continuity
│   │   │   ├── G0 position
│   │   │   ├── G1 tangent
│   │   │   └── G2 curvature
│   │   ├── Section alignment
│   │   ├── Guide rail intersection
│   │   └── Operation (New Body / New Component / Join / Cut / Intersect)
│   ├── Rib
│   │   ├── Profile
│   │   ├── Thickness / side
│   │   ├── Extent
│   │   │   ├── To next
│   │   │   └── Distance
│   │   ├── Pull direction / draft
│   │   └── Merge with body
│   ├── Web
│   │   ├── Sketch curves
│   │   ├── Thickness / side
│   │   ├── Depth
│   │   ├── Direction
│   │   ├── Draft
│   │   └── Extend to boundary
│   ├── Emboss
│   │   ├── Sketch profiles
│   │   ├── Target face
│   │   ├── Emboss / Deboss
│   │   ├── Depth
│   │   ├── Alignment / rotation
│   │   └── Wrap direction
│   ├── Hole
│   │   ├── Placement
│   │   │   ├── Face / point
│   │   │   ├── Sketch points
│   │   │   ├── Concentric
│   │   │   └── Offset from edges
│   │   ├── Hole type
│   │   │   ├── Simple
│   │   │   ├── Counterbore
│   │   │   ├── Countersink
│   │   │   └── Spotface
│   │   ├── Hole diameter
│   │   ├── Counterbore diameter / depth
│   │   ├── Countersink diameter / included angle
│   │   ├── Extent
│   │   │   ├── Distance
│   │   │   ├── Through all
│   │   │   └── To face
│   │   ├── Drill point
│   │   │   ├── Flat
│   │   │   └── Angled
│   │   ├── Hole treatment
│   │   │   ├── Standard clearance
│   │   │   ├── Tapped
│   │   │   └── Tapered tapped
│   │   ├── Thread standard / size / pitch / class
│   │   ├── Thread direction / length
│   │   └── Target bodies
│   ├── Thread
│   │   ├── Cylindrical / conical face
│   │   ├── Thread representation
│   │   │   ├── Cosmetic
│   │   │   └── Modelled
│   │   ├── Internal / external
│   │   ├── Standard / designation / size
│   │   ├── Pitch / class
│   │   ├── Right-hand / left-hand
│   │   ├── Full length / partial length
│   │   └── Offset / length
│   ├── Primitives
│   │   ├── Box
│   │   │   ├── Corner / centre placement
│   │   │   └── Length / width / height
│   │   ├── Cylinder
│   │   │   ├── Centre / radius / height
│   │   │   └── Axis
│   │   ├── Sphere
│   │   │   └── Centre / radius
│   │   ├── Cone
│   │   │   ├── Base radius / top radius / height
│   │   │   └── Axis
│   │   ├── Torus
│   │   │   ├── Major radius / minor radius
│   │   │   └── Axis
│   │   ├── Wedge
│   │   │   ├── Length / width / height
│   │   │   └── Taper
│   │   ├── Prism
│   │   │   └── Polygon / sides / height
│   │   ├── Coil
│   │   │   ├── Type
│   │   │   │   ├── Revolution and height
│   │   │   │   ├── Revolution and pitch
│   │   │   │   ├── Height and pitch
│   │   │   │   └── Spiral
│   │   │   ├── Radius / pitch / turns / height
│   │   │   ├── Rotation direction
│   │   │   ├── Section shape
│   │   │   │   ├── Circular
│   │   │   │   ├── Square
│   │   │   │   └── Triangular
│   │   │   └── Section position
│   │   ├── Pipe
│   │   │   ├── Path
│   │   │   ├── Cross section
│   │   │   │   ├── Circular
│   │   │   │   ├── Square
│   │   │   │   ├── Triangular
│   │   │   │   └── Custom profile
│   │   │   ├── Diameter / width
│   │   │   ├── Solid / hollow
│   │   │   └── Wall thickness
│   │   └── Primitive operation (New Body / New Component / Join / Cut / Intersect)
│   ├── Pattern
│   │   ├── Rectangular Pattern
│   │   │   ├── Object type (features / faces / bodies / components)
│   │   │   ├── Direction 1
│   │   │   │   ├── Quantity
│   │   │   │   ├── Extent / spacing
│   │   │   │   └── One direction / symmetric
│   │   │   ├── Direction 2
│   │   │   │   ├── Quantity
│   │   │   │   ├── Extent / spacing
│   │   │   │   └── One direction / symmetric
│   │   │   ├── Suppress instances
│   │   │   └── Compute method (identical / adjusted where supported)
│   │   ├── Circular Pattern
│   │   │   ├── Object type (features / faces / bodies / components)
│   │   │   ├── Axis
│   │   │   ├── Quantity
│   │   │   ├── Full / partial angle
│   │   │   ├── One direction / symmetric
│   │   │   ├── Suppress instances
│   │   │   └── Compute method
│   │   ├── Pattern on Path
│   │   │   ├── Object type (features / bodies / components)
│   │   │   ├── Path
│   │   │   ├── Start point
│   │   │   ├── Quantity
│   │   │   ├── Extent / spacing
│   │   │   ├── Orientation (identical / path aligned)
│   │   │   └── Suppress instances
│   │   ├── Table-Driven Pattern
│   │   │   ├── Position / rotation table
│   │   │   ├── Import CSV
│   │   │   └── Suppress instances
│   │   ├── Variable Pattern
│   │   │   ├── Per-instance parameters
│   │   │   └── Quantity / spacing table
│   │   └── Fill Pattern
│   │       ├── Boundary
│   │       ├── Grid / stagger / circular distribution
│   │       └── Spacing / clearance
│   ├── Mirror
│   │   ├── Object type (features / faces / bodies / components)
│   │   ├── Mirror plane
│   │   ├── Join / separate
│   │   └── Compute method
│   ├── Thicken
│   │   ├── Faces / surface bodies
│   │   ├── Thickness
│   │   ├── Direction (one side / symmetric / two sides)
│   │   ├── Target bodies
│   │   └── Operation
│   ├── Boundary Fill
│   │   ├── Tool bodies / surfaces / planes
│   │   ├── Select enclosed cells
│   │   ├── Remove tool bodies
│   │   └── Operation
│   ├── Bounding Solid
│   │   ├── Target bodies
│   │   ├── Shape (box / cylinder / sphere)
│   │   ├── Axis-aligned / oriented
│   │   └── Clearance / padding
│   ├── Find Features
│   │   ├── Target imported body
│   │   ├── Find holes
│   │   ├── Find rounds / fillets
│   │   ├── Find chamfers
│   │   ├── Find pockets / protrusions
│   │   └── Reconstruct recognised features
│   ├── Fluid Volume
│   │   ├── Internal volume
│   │   │   ├── Seed / cavity
│   │   │   ├── Opening caps
│   │   │   └── Leak check
│   │   ├── External volume
│   │   │   ├── Enclosure shape / dimensions
│   │   │   ├── Clearance
│   │   │   └── Subtract bodies
│   │   ├── Internal and external regions
│   │   └── Name boundaries / regions
│   └── Advanced features (optional)
│       ├── Helical sweep
│       ├── Variable-section sweep
│       ├── Freeform deformation
│       ├── Lattice / infill (geometric preview or explicit geometry)
│       ├── Wrap / project feature
│       └── Reference solid / envelope
├── MODIFY
│   ├── Press Pull
│   │   ├── Profile (extrude)
│   │   ├── Face (offset)
│   │   ├── Edge (round)
│   │   ├── Distance / direction
│   │   └── New feature / edit existing feature
│   ├── Fillet
│   │   ├── Edges / faces / vertices
│   │   ├── Type
│   │   │   ├── Constant radius
│   │   │   ├── Variable radius
│   │   │   ├── Chordal
│   │   │   ├── Face fillet
│   │   │   └── Full round
│   │   ├── Radius / chord length
│   │   ├── Variable-radius stations
│   │   ├── Tangent chain
│   │   ├── Corner treatment / setback
│   │   └── Continuity
│   ├── Chamfer
│   │   ├── Edges
│   │   ├── Equal distance
│   │   ├── Two distances
│   │   ├── Distance and angle
│   │   ├── Tangent chain
│   │   └── Corner treatment
│   ├── Shell
│   │   ├── Faces to remove
│   │   ├── Inside / outside / both
│   │   ├── Uniform / multi-thickness
│   │   └── Thickness
│   ├── Draft
│   │   ├── Fixed / neutral plane
│   │   ├── Parting line
│   │   ├── Pull direction
│   │   ├── Faces
│   │   ├── One side / two sides
│   │   ├── Angle
│   │   └── Tangent propagation
│   ├── Scale
│   │   ├── Bodies / sketches
│   │   ├── Reference point
│   │   ├── Uniform
│   │   └── Non-uniform (X / Y / Z)
│   ├── Combine
│   │   ├── Target body
│   │   ├── Tool bodies
│   │   ├── Join
│   │   ├── Cut
│   │   ├── Intersect
│   │   └── Keep tools
│   ├── Offset Face
│   │   ├── Target faces
│   │   ├── Distance
│   │   ├── Extend / trim neighbours
│   │   └── Tangent chain
│   ├── Replace Face
│   │   ├── Faces to replace
│   │   ├── Replacement face / surface
│   │   └── Extend replacement
│   ├── Split Body
│   │   ├── Bodies
│   │   ├── Splitting surface / plane / sketch
│   │   ├── Extend splitting tool
│   │   └── Keep both / selected side
│   ├── Split Face
│   │   ├── Faces
│   │   ├── Splitting tool
│   │   ├── Projection direction
│   │   └── Extend splitting tool
│   ├── Move / Copy
│   │   ├── Object type (body / component / face / sketch)
│   │   ├── Translate
│   │   ├── Rotate
│   │   ├── Free move
│   │   ├── Point to point
│   │   ├── Point to position
│   │   ├── Coordinate system
│   │   ├── Create copy
│   │   └── Capture position (assembly)
│   ├── Align
│   │   ├── From reference
│   │   ├── To reference
│   │   ├── Flip
│   │   └── Angle / offset
│   ├── Delete Face
│   │   ├── Select faces
│   │   ├── Delete and heal
│   │   ├── Delete and leave open
│   │   └── Tangent chain
│   ├── Remove
│   │   ├── Remove selected body / component from current state
│   │   └── Preserve feature history
│   ├── Delete
│   │   ├── Delete selected feature / entity
│   │   └── Dependency review
│   ├── Physical Material
│   │   ├── Assign / replace / clear
│   │   ├── Material library
│   │   └── Custom material
│   ├── Appearance
│   │   ├── Assign / override / clear
│   │   └── Body / face / component
│   ├── Change Parameters
│   │   ├── Open parameter table
│   │   ├── Edit expression / unit
│   │   └── Recompute
│   ├── Direct edit
│   │   ├── Move Face
│   │   ├── Rotate Face
│   │   ├── Resize cylindrical face
│   │   ├── Edit radius / diameter
│   │   ├── Replace hole
│   │   └── Delete feature geometry
│   └── Reorder / suppress feature
│       ├── Suppress / Unsuppress
│       ├── Edit feature
│       ├── Rollback
│       └── Reorder with dependency checks
├── ASSEMBLE (shared: §3.9)
├── CONFIGURE (shared: §3.10)
├── CONSTRUCT (shared: §3.13)
├── INSPECT (shared: §3.13)
├── INSERT (shared: §3.13)
└── SELECT (shared: §3.13)
```

## 3.3 Sketch — contextual

```text
SKETCH
├── CREATE
│   ├── Line
│   │   ├── Single / chained
│   │   ├── Construction line
│   │   └── 2D / 3D if enabled
│   ├── Rectangle
│   │   ├── Two-Point Rectangle
│   │   ├── Three-Point Rectangle
│   │   ├── Centre Rectangle
│   │   └── Rounded rectangle
│   ├── Circle
│   │   ├── Centre Diameter Circle
│   │   ├── Two-Point Circle
│   │   ├── Three-Point Circle
│   │   ├── Two-Tangent Circle
│   │   └── Three-Tangent Circle
│   ├── Arc
│   │   ├── Three-Point Arc
│   │   ├── Centre Point Arc
│   │   └── Tangent Arc
│   ├── Polygon
│   │   ├── Inscribed Polygon
│   │   ├── Circumscribed Polygon
│   │   ├── Edge Polygon
│   │   └── Number of sides
│   ├── Spline
│   │   ├── Fit Point Spline
│   │   │   ├── Add / remove fit points
│   │   │   ├── Tangent handles
│   │   │   └── Curvature handles
│   │   └── Control Point Spline
│   │       ├── Degree
│   │       ├── Control polygon
│   │       ├── Add / remove control points
│   │       └── Closed / periodic
│   ├── Slot
│   │   ├── Centre-to-Centre Slot
│   │   ├── Overall Slot
│   │   ├── Centre Point Slot
│   │   ├── Three-Point Arc Slot
│   │   └── Centre Point Arc Slot
│   ├── Ellipse
│   │   ├── Centre / axes ellipse
│   │   └── Elliptical arc
│   ├── Conic
│   │   ├── Parabola
│   │   ├── Hyperbola
│   │   └── Rho / eccentricity conic
│   ├── Point
│   │   ├── Sketch point
│   │   └── Construction point
│   ├── Text
│   │   ├── Single line / multiline
│   │   ├── Text on path
│   │   ├── Font / size / style
│   │   ├── Alignment / angle
│   │   └── Convert text to curves
│   ├── Mirror
│   │   ├── Sketch entities
│   │   ├── Mirror line
│   │   └── Associative mirror
│   ├── Rectangular Pattern
│   │   ├── Entities
│   │   ├── Direction 1 (quantity / extent / spacing)
│   │   ├── Direction 2 (quantity / extent / spacing)
│   │   └── Suppress instances
│   ├── Circular Pattern
│   │   ├── Entities
│   │   ├── Centre
│   │   ├── Quantity / angle
│   │   ├── Full / partial
│   │   └── Suppress instances
│   ├── Project / Include
│   │   ├── Project
│   │   │   └── Geometry link on / off
│   │   ├── Intersect
│   │   ├── Include 3D Geometry
│   │   ├── Project to Surface
│   │   │   ├── Closest point
│   │   │   └── Along vector
│   │   ├── Intersection Curve
│   │   ├── Silhouette
│   │   └── Cross section
│   ├── Sketch Dimension
│   │   ├── Linear
│   │   │   ├── Horizontal
│   │   │   ├── Vertical
│   │   │   └── Aligned
│   │   ├── Angular
│   │   ├── Radial
│   │   ├── Diameter
│   │   ├── Arc length
│   │   ├── Curve length
│   │   ├── Distance point-to-line / point-to-point
│   │   ├── Ordinate / coordinate
│   │   ├── Driving dimension
│   │   ├── Reference / driven dimension
│   │   └── Expression / parameter
│   ├── Equation Driven Curve
│   │   ├── Parametric 2D
│   │   ├── Polar
│   │   └── Imported expression
│   └── Construction geometry
│       ├── Toggle normal / construction
│       ├── Centreline
│       └── Reference-only curve
├── MODIFY
│   ├── Fillet
│   │   ├── Select corner / curves
│   │   ├── Radius
│   │   └── Trim corner
│   ├── Chamfer
│   │   ├── Equal distance
│   │   ├── Two distances
│   │   └── Distance and angle
│   ├── Trim
│   ├── Extend
│   ├── Break
│   │   ├── At selected point
│   │   └── At intersection
│   ├── Offset
│   │   ├── Distance
│   │   ├── Single curve / chain
│   │   ├── One side / both sides
│   │   └── Associative offset
│   ├── Sketch Scale
│   │   ├── Base point
│   │   └── Uniform / non-uniform
│   ├── Move / Copy
│   │   ├── Translate
│   │   ├── Rotate
│   │   ├── Point to point
│   │   └── Create copy
│   ├── Stretch
│   ├── Join curves
│   ├── Reverse curve direction
│   ├── Convert to construction
│   ├── Convert to normal
│   ├── Flatten 3D sketch (where supported)
│   ├── Edit spline
│   │   ├── Insert / delete control point
│   │   ├── Change tangent
│   │   ├── Change degree
│   │   └── Close / open curve
│   ├── Delete
│   │   ├── Entity
│   │   ├── Constraint
│   │   └── Dimension
│   └── Repair sketch
│       ├── Find open loops
│       ├── Find overlaps
│       ├── Close small gaps
│       ├── Find duplicate curves
│       └── Resolve self-intersections
├── CONSTRAINTS
│   ├── Horizontal / Vertical
│   │   ├── Horizontal line / points
│   │   └── Vertical line / points
│   ├── Coincident
│   ├── Tangent
│   ├── Equal
│   ├── Parallel
│   ├── Perpendicular
│   ├── Fix / Unfix
│   ├── Midpoint
│   ├── Concentric
│   ├── Collinear
│   ├── Symmetry
│   ├── Curvature
│   ├── Point on object
│   ├── Equal length
│   ├── Equal radius
│   ├── Equal curvature
│   ├── Distance
│   ├── Angle
│   ├── Lock coordinate
│   ├── Remove constraint
│   └── Constraint diagnostics
│       ├── Degrees of freedom
│       ├── Under-constrained geometry
│       ├── Fully constrained geometry
│       ├── Redundant constraints
│       ├── Conflicting / over-constrained geometry
│       ├── Solve / recompute
│       └── Find failed references
├── SKETCH PALETTE
│   ├── Sketch view / look at
│   ├── Construction mode
│   ├── Centreline mode
│   ├── Show profile regions
│   ├── Show points
│   ├── Show constraints
│   ├── Show dimensions
│   ├── Show projected geometry
│   ├── Show grid
│   ├── Snap to grid
│   ├── Inference / automatic constraints
│   ├── 3D sketch mode
│   ├── Slice / section view
│   ├── Show degrees of freedom
│   └── Hide external bodies
├── INSPECT (shared: §3.13)
│   └── Sketch-specific
│       ├── Measure curve / profile
│       ├── Profile area / perimeter
│       ├── Open profile check
│       ├── Self-intersection check
│       ├── Constraint report
│       └── Sketch geometry validation
├── INSERT (shared: §3.13)
├── SELECT (shared: §3.13)
└── FINISH SKETCH
    ├── Validate sketch
    ├── Commit sketch
    └── Cancel edit / discard changes
```

## 3.4 Surface

```text
SURFACE
├── CREATE
│   ├── Create Sketch
│   ├── Extrude
│   │   ├── Curves / profile
│   │   ├── Distance / direction / extents
│   │   └── Taper
│   ├── Revolve
│   │   ├── Curve / axis
│   │   └── Full / partial / symmetric
│   ├── Sweep
│   │   ├── Profile / path
│   │   ├── Guide rail / guide surface
│   │   └── Orientation / twist / taper
│   ├── Loft
│   │   ├── Sections
│   │   ├── Rails / centreline
│   │   ├── G0 / G1 / G2 continuity
│   │   └── Closed / open
│   ├── Patch
│   │   ├── Boundary curves / edges
│   │   ├── Internal guide curves
│   │   ├── Fill surface
│   │   └── G0 / G1 / G2 continuity
│   ├── Offset
│   │   ├── Faces / surfaces
│   │   ├── Offset distance / side
│   │   └── Chain selection
│   ├── Ruled Surface
│   │   ├── Edges
│   │   ├── Direction
│   │   │   ├── Normal
│   │   │   ├── Tangent
│   │   │   ├── Vector
│   │   │   └── Angle
│   │   └── Distance
│   ├── Planar Surface
│   │   └── Closed planar boundary
│   ├── Boundary Surface
│   │   ├── U-direction curves
│   │   ├── V-direction curves
│   │   └── Endpoint continuity
│   ├── Network Surface
│   │   ├── Intersecting guide curves
│   │   └── Boundary conditions
│   ├── Blend Surface
│   │   ├── Edge pairs
│   │   ├── Tangent / curvature continuity
│   │   └── Blend weight
│   ├── Extend Surface from Edge
│   │   ├── Edge
│   │   └── Linear / tangent continuation
│   ├── Extract Surface
│   │   ├── Body faces
│   │   └── Linked / independent
│   ├── Untrim Surface
│   │   └── Restore full underlying surface
│   ├── Pattern
│   │   ├── Rectangular Pattern (directions / quantities / spacing)
│   │   ├── Circular Pattern (axis / quantity / angle)
│   │   └── Pattern on Path (path / quantity / spacing / orientation)
│   └── Mirror
│       └── Surface / plane / merge option
├── MODIFY
│   ├── Stitch
│   │   ├── Surface bodies
│   │   ├── Sew tolerance
│   │   ├── Create solid if closed
│   │   └── Show free edges
│   ├── Unstitch
│   │   └── Faces / separation
│   ├── Trim
│   │   ├── Target surface
│   │   ├── Cutting curve / surface / plane
│   │   └── Keep region / discard region
│   ├── Extend
│   │   ├── Edges
│   │   ├── Distance
│   │   ├── Natural / tangent / linear
│   │   └── Merge result
│   ├── Merge
│   │   └── Connected faces / tolerance
│   ├── Reverse Normal
│   ├── Thicken
│   │   ├── Thickness / side
│   │   └── Solid operation
│   ├── Boundary Fill
│   │   └── Tools / cells / operation
│   ├── Fillet
│   │   └── Edge / face blend / radius
│   ├── Scale
│   │   └── Uniform / non-uniform
│   ├── Split Face
│   │   └── Target / tool / projection
│   ├── Move / Copy
│   ├── Align
│   ├── Delete
│   ├── Offset Surface
│   │   └── Distance / side / tolerance
│   ├── Heal Surface
│   │   ├── Close gaps
│   │   ├── Repair wires
│   │   └── Rebuild face
│   ├── Rebuild Surface
│   │   ├── Degree U / V
│   │   ├── Control points U / V
│   │   └── Tolerance
│   ├── Replace Surface
│   ├── Simplify Surface
│   │   ├── Fit analytic plane / cylinder / cone / sphere
│   │   └── Deviation tolerance
│   └── Match Surface
│       ├── Position
│       ├── Tangency
│       └── Curvature
├── CONSTRUCT (shared: §3.13)
├── INSPECT (shared: §3.13)
│   └── Surface-specific
│       ├── Free boundary edges
│       ├── Surface continuity
│       ├── Surface normal display
│       ├── Curvature comb
│       ├── Zebra Analysis
│       ├── Curvature Map Analysis
│       ├── Isocurve Analysis
│       └── Surface deviation
├── INSERT (shared: §3.13)
└── SELECT (shared: §3.13)
```

## 3.5 Mesh — geometry processing, not a volumetric CFD mesher

```text
MESH
├── CREATE
│   ├── Insert Mesh
│   │   ├── STL / OBJ / PLY / 3MF (supported readers)
│   │   ├── Unit / orientation
│   │   └── Reference / editable
│   ├── Tessellate
│   │   ├── Target CAD faces / bodies
│   │   ├── Linear deflection
│   │   ├── Angular deflection
│   │   ├── Approximation quality
│   │   └── Weld shared vertices
│   ├── Create Mesh Section Sketch
│   │   ├── Mesh
│   │   ├── Section plane
│   │   └── Section offset
│   ├── Fit Curves to Mesh Section
│   │   ├── Curve type
│   │   │   ├── Line
│   │   │   ├── Arc
│   │   │   ├── Circle
│   │   │   ├── Spline
│   │   │   └── Polyline
│   │   └── Fit tolerance
│   ├── Generate primitive mesh
│   │   ├── Box / cylinder / sphere
│   │   └── Resolution
│   └── Reconstruct Surface from Mesh
│       ├── Segment regions
│       ├── Fit planar / cylindrical / freeform patches
│       └── Deviation tolerance
├── PREPARE
│   ├── Repair
│   │   ├── Auto repair
│   │   ├── Close holes
│   │   ├── Remove duplicate triangles
│   │   ├── Remove degenerate triangles
│   │   ├── Fix non-manifold edges
│   │   ├── Resolve self-intersections
│   │   ├── Weld coincident vertices
│   │   ├── Orient normals
│   │   └── Remove isolated islands
│   ├── Generate Face Groups
│   │   ├── Automatic by angle
│   │   ├── By plane / curvature
│   │   ├── By connected region
│   │   └── Manual face selection
│   ├── Combine Face Groups
│   ├── Split Face Groups
│   ├── Reassign Face Groups
│   └── Remap mesh attributes
│       ├── Face groups
│       ├── Normals
│       └── Colours
├── MODIFY
│   ├── Reduce
│   │   ├── Percentage
│   │   ├── Target face count
│   │   ├── Maximum deviation
│   │   └── Preserve boundary / sharp features
│   ├── Remesh
│   │   ├── Uniform triangle
│   │   ├── Adaptive triangle
│   │   ├── Quad remeshing (optional)
│   │   ├── Target edge length
│   │   └── Preserve features
│   ├── Smooth
│   │   ├── Iterations / intensity
│   │   ├── Preserve boundary
│   │   └── Preserve volume
│   ├── Plane Cut
│   │   ├── Cut plane
│   │   ├── Keep positive / negative / both
│   │   └── Fill cut (none / planar / triangulated)
│   ├── Erase and Fill
│   │   ├── Selected region
│   │   └── Fill type (flat / smooth)
│   ├── Separate
│   │   ├── Face group
│   │   ├── Connected shells
│   │   └── Manual selection
│   ├── Combine
│   │   ├── Merge bodies
│   │   └── Mesh Boolean (union / difference / intersection)
│   ├── Reverse Normal
│   │   └── Body / selected faces
│   ├── Convert Mesh
│   │   ├── Faceted BREP
│   │   ├── Analytic reconstruction
│   │   ├── Surface fitting (optional)
│   │   ├── Parametric / direct
│   │   └── Output as solid where watertight
│   ├── Scale
│   ├── Move / Copy
│   ├── Align
│   ├── Offset Mesh
│   │   ├── Thickness / distance
│   │   └── Inside / outside
│   ├── Extrude Mesh Region
│   ├── Mirror Mesh
│   ├── Decimate
│   ├── Delete Faces
│   ├── Split Mesh
│   ├── Merge Vertices
│   ├── Flip Edge
│   ├── Collapse Edge
│   ├── Subdivide
│   ├── Fill Hole
│   └── Retopology (optional)
│       ├── Manual patch
│       ├── Semi-automatic quad layout
│       └── Feature edge constraints
├── INSPECT
│   ├── Measure
│   ├── Mesh Properties
│   │   ├── Vertices / edges / faces
│   │   ├── Area / enclosed volume
│   │   └── Connected components
│   ├── Face Count
│   ├── Mesh Validation
│   │   ├── Open boundary
│   │   ├── Duplicate faces
│   │   ├── Flipped normals
│   │   ├── Non-manifold edges / vertices
│   │   ├── Self-intersections
│   │   ├── Degenerate triangles
│   │   └── Mesh closure
│   ├── Section Analysis
│   ├── Mesh deviation from CAD
│   ├── Triangle quality
│   │   ├── Aspect ratio
│   │   ├── Minimum angle
│   │   └── Edge length distribution
│   ├── Normal / face group display
│   └── Other shared inspection commands (§3.13)
├── CONSTRUCT (shared: §3.13)
├── INSERT (shared: §3.13)
└── SELECT (shared: §3.13)
    └── Mesh-specific filters
        ├── Mesh bodies
        ├── Mesh shells
        ├── Mesh face groups
        ├── Mesh faces
        ├── Mesh edges
        └── Mesh vertices
```

## 3.6 Form — contextual freeform / subdivision modelling

```text
FORM
├── CREATE
│   ├── Box
│   │   └── Dimensions / faces per axis
│   ├── Plane
│   │   └── Dimensions / subdivisions
│   ├── Cylinder
│   │   └── Radius / height / face counts
│   ├── Sphere
│   │   └── Radius / face counts
│   ├── Torus
│   │   └── Major / minor radius / face counts
│   ├── Quadball
│   │   └── Radius / number of faces
│   ├── Extrude
│   │   └── Profile / distance / segments
│   ├── Revolve
│   │   └── Profile / axis / angle / segments
│   ├── Sweep
│   │   └── Profile / path / segments
│   ├── Loft
│   │   └── Sections / rails / segments
│   ├── Face
│   │   ├── Four-point face
│   │   ├── Three-point face
│   │   └── Extend existing edge
│   └── Import control cage (optional)
├── MODIFY
│   ├── Edit Form
│   │   ├── Vertex / edge / face / region
│   │   ├── Translate
│   │   ├── Rotate
│   │   ├── Scale
│   │   ├── Extrude selected faces
│   │   ├── Local / global coordinates
│   │   └── Soft modification
│   │       ├── Falloff radius
│   │       └── Falloff type
│   ├── Edit by Curve
│   │   ├── Control cage edges / target curve
│   │   └── Influence
│   ├── Insert Edge
│   │   ├── Single edge
│   │   ├── Edge loop
│   │   ├── Exact / simple insertion
│   │   └── Position
│   ├── Insert Point
│   ├── Subdivide
│   │   ├── Selected faces
│   │   └── Uniform / local
│   ├── Bridge
│   │   ├── Edge loops
│   │   ├── Number of faces
│   │   └── Twist
│   ├── Fill Hole
│   │   ├── Fill with single face
│   │   ├── Fill with multiple faces
│   │   └── Smooth transition
│   ├── Weld Vertices
│   │   ├── Pair / region
│   │   └── Tolerance
│   ├── Unweld Edges
│   ├── Merge Edge
│   ├── Crease
│   │   ├── Full crease
│   │   └── Partial crease
│   ├── Uncrease
│   ├── Flatten
│   │   ├── Selected points
│   │   └── Reference plane
│   ├── Smooth
│   │   └── Iterations / strength
│   ├── Match
│   │   ├── Curve / edge
│   │   └── Position / tangency / curvature target
│   ├── Pull
│   │   ├── Target surface / mesh
│   │   └── Closest point
│   ├── Thicken
│   │   └── Thickness / side
│   ├── Delete
│   │   └── Faces / edges / vertices
│   ├── Extrude Face
│   ├── Inset Face
│   ├── Bevel Edges
│   ├── Slide Edge
│   ├── Slide Vertex
│   ├── Collapse Edge
│   ├── Dissolve Edge
│   └── Rebuild Form
│       ├── Subdivision scheme
│       └── Control cage resolution
├── SYMMETRY
│   ├── Mirror Internal
│   ├── Mirror Duplicate
│   ├── Circular Internal
│   ├── Circular Duplicate
│   ├── Clear Symmetry
│   ├── Symmetry plane / axis
│   └── Symmetry matching tolerance
├── UTILITIES
│   ├── Repair Body
│   │   ├── Check self-intersection
│   │   ├── Invalid control cage
│   │   ├── Non-manifold edges
│   │   └── Bad topology
│   ├── Make Uniform
│   │   └── Equalize spacing
│   ├── Convert
│   │   ├── Form to BREP surfaces
│   │   ├── Form to solid when closed
│   │   ├── Form to mesh
│   │   └── BREP / mesh to form (optional)
│   ├── Display Mode
│   │   ├── Box / control cage
│   │   ├── Smooth surface
│   │   └── Control cage plus smooth surface
│   ├── Show control points / edges / faces
│   └── Check surface continuity
├── CONSTRUCT (shared: §3.13)
├── INSPECT (shared: §3.13)
├── INSERT (shared: §3.13)
├── SELECT (shared: §3.13)
└── FINISH FORM
    ├── Validate topology
    ├── Preview converted geometry
    ├── Commit form feature
    └── Cancel edit / discard changes
```

## 3.7 Sheet Metal

```text
SHEET METAL
├── CREATE
│   ├── Create Sketch
│   ├── Flange
│   │   ├── Base Flange
│   │   │   ├── Closed sketch / open profile
│   │   │   ├── Thickness direction
│   │   │   └── Sheet Metal Rule
│   │   ├── Edge Flange
│   │   │   ├── Edge chain
│   │   │   ├── Flange length
│   │   │   ├── Length reference (inner / outer / virtual sharp)
│   │   │   ├── Angle
│   │   │   ├── Bend position
│   │   │   ├── Bend radius
│   │   │   ├── Offset / width
│   │   │   └── Relief
│   │   ├── Contour Flange
│   │   │   ├── Open contour
│   │   │   ├── Extrusion direction / width
│   │   │   └── Side
│   │   ├── Miter Flange
│   │   │   ├── Profile / edges
│   │   │   └── Gap and corner treatment
│   │   ├── Hem
│   │   │   ├── Open hem
│   │   │   ├── Closed hem
│   │   │   ├── Teardrop hem
│   │   │   ├── Rolled hem
│   │   │   └── Length / radius / gap
│   │   └── Joggle / Offset Flange
│   │       └── Offset / angle / length
│   ├── Bend
│   │   ├── Bend line / stationary side
│   │   ├── Direction / angle
│   │   └── Radius / relief
│   ├── Convert to Sheet Metal
│   │   ├── Target solid
│   │   ├── Fixed face
│   │   ├── Thickness recognition
│   │   ├── Detect bend radius
│   │   └── Assign rule
│   ├── Extrude
│   │   ├── Profiles
│   │   ├── Cut through sheet
│   │   └── Normal cut / specified direction
│   ├── Hole
│   │   ├── Simple / counterbore / countersink
│   │   └── Placement / diameter / depth
│   ├── Pattern
│   │   ├── Rectangular Pattern
│   │   ├── Circular Pattern
│   │   └── Pattern on Path
│   ├── Mirror
│   ├── Tab
│   │   ├── Edge / profile
│   │   └── Width / length / clearance
│   ├── Slot
│   │   ├── Profile / dimensions
│   │   └── Normal cut
│   ├── Corner Seam
│   │   ├── Edges
│   │   ├── Gap / overlap
│   │   └── Relief type
│   ├── Rip
│   │   ├── Edge / sketch line
│   │   └── Seam gap
│   ├── Fold
│   │   └── Bend line / fixed face / radius / angle
│   ├── Jog
│   │   └── Offset height / length / radius
│   ├── Louver (optional)
│   │   └── Profile / height / length / angle
│   ├── Bead (optional)
│   │   └── Profile / width / depth / radius
│   └── Formed feature (optional)
│       ├── Dimple
│       ├── Emboss
│       ├── Punch / tool shape
│       └── Form depth
├── MODIFY
│   ├── Unfold
│   │   ├── Stationary face
│   │   ├── Select bends
│   │   ├── All bends / selected bends
│   │   └── Preserve bend references
│   ├── Refold
│   │   ├── Select unfolded bends
│   │   └── All / selected
│   ├── Fillet
│   ├── Chamfer
│   ├── Move / Copy
│   ├── Split Body
│   ├── Combine
│   ├── Edit Bend
│   │   ├── Angle / radius / position
│   │   └── Reverse direction
│   ├── Change Thickness
│   │   ├── Reassign sheet rule
│   │   └── Thickness override
│   ├── Corner Relief
│   │   ├── Rectangular
│   │   ├── Round
│   │   ├── Tear
│   │   ├── Obround
│   │   └── Width / depth / offset
│   ├── Bend Relief
│   │   ├── Straight
│   │   ├── Round
│   │   ├── Tear
│   │   └── Width / depth
│   ├── Close Corner
│   │   ├── Butt
│   │   ├── Overlap
│   │   ├── Underlap
│   │   └── Gap
│   ├── Miter Corner
│   ├── Normal Cut
│   │   └── Project cut through thickness
│   └── Flatten Formed Feature (where supported)
├── FLAT PATTERN
│   ├── Create Flat Pattern
│   │   ├── Select fixed face
│   │   ├── Unfold complete body
│   │   └── Bend direction
│   ├── Edit Flat Pattern
│   │   ├── Fixed face
│   │   ├── Add / suppress flat-only features
│   │   ├── Align grain direction
│   │   └── Bend line display
│   ├── Export Flat Pattern
│   │   ├── DXF
│   │   ├── DWG (licensed reader/writer if available)
│   │   ├── SVG (outline)
│   │   ├── Export layers
│   │   │   ├── Outer profile
│   │   │   ├── Internal cuts
│   │   │   ├── Bend up
│   │   │   ├── Bend down
│   │   │   ├── Centre marks
│   │   │   └── Construction / reference
│   │   ├── Units / scale
│   │   └── Simplify splines / polylines
│   ├── Flat Pattern Properties
│   │   ├── Length / width / area
│   │   ├── Mass
│   │   ├── Bend table
│   │   ├── Bend allowance / deduction
│   │   └── Grain direction
│   ├── Validate Flat Pattern
│   │   ├── Overlapping regions
│   │   ├── Intersecting bends
│   │   ├── Invalid corner relief
│   │   └── Minimum flange length
│   └── Finish Flat Pattern
│       ├── Commit
│       └── Cancel
├── RULES
│   ├── Sheet Metal Rules
│   │   ├── New rule
│   │   ├── Duplicate rule
│   │   ├── Edit rule
│   │   ├── Import / export rule
│   │   ├── Delete rule
│   │   └── Assign rule
│   ├── Material Thickness
│   ├── Bend Radius
│   ├── K-Factor
│   ├── Bend allowance
│   ├── Bend deduction
│   ├── Bend table
│   │   ├── Import / export
│   │   └── Material / thickness / angle / radius
│   ├── Bend Relief
│   │   └── Shape / width / depth
│   ├── Corner Relief
│   │   └── Shape / clearance
│   ├── Minimum bend / flange limits
│   └── Grain direction
├── CONSTRUCT (shared: §3.13)
├── INSPECT (shared: §3.13)
│   └── Sheet-specific
│       ├── Thickness check
│       ├── Bend angle / radius
│       ├── Bend clearance
│       ├── Flat pattern dimensions
│       └── Sheet metal rule compliance
├── INSERT (shared: §3.13)
└── SELECT (shared: §3.13)
```

## 3.8 Plastic

```text
PLASTIC
├── CREATE
│   ├── Create Sketch
│   ├── Boss
│   │   ├── Screw boss
│   │   ├── Mounting boss
│   │   ├── Blind / through
│   │   ├── Outer diameter / inner diameter
│   │   ├── Height / wall thickness
│   │   ├── Draft / fillet
│   │   └── Supporting ribs
│   ├── Snap Fit
│   │   ├── Cantilever
│   │   ├── Annular
│   │   ├── Torsional (optional)
│   │   ├── Hook length / depth
│   │   ├── Beam dimensions
│   │   ├── Clearance / draft
│   │   └── Root fillet
│   ├── Rest
│   │   ├── Rest face / support position
│   │   ├── Height / diameter
│   │   └── Draft
│   ├── Rib
│   │   └── Curve / thickness / depth / draft
│   ├── Web
│   │   └── Curves / thickness / draft
│   ├── Extrude
│   ├── Hole
│   ├── Pattern
│   │   ├── Rectangular Pattern
│   │   ├── Circular Pattern
│   │   └── Pattern on Path
│   ├── Mirror
│   ├── Lip and Groove
│   │   ├── Lip
│   │   ├── Groove
│   │   ├── Width / depth / clearance
│   │   └── Draft / fillet
│   ├── Mounting feature
│   │   ├── Standoff
│   │   ├── Locator pin
│   │   └── Alignment hole
│   ├── Vent / opening pattern
│   ├── Reinforcement
│   │   ├── Gusset
│   │   └── Rib network
│   ├── Parting line
│   │   ├── Pull direction
│   │   └── Silhouette / selected edges
│   └── Parting surface (optional)
│       ├── Parting line / extension
│       └── Core / cavity reference
├── MODIFY
│   ├── Shell
│   │   ├── Uniform / variable thickness
│   │   └── Inside / outside
│   ├── Draft
│   │   ├── Neutral plane / parting line
│   │   ├── Pull direction
│   │   └── Angle
│   ├── Fillet
│   ├── Chamfer
│   ├── Scale
│   ├── Combine
│   ├── Change Wall Thickness
│   ├── Edit Boss
│   ├── Edit Snap Fit
│   ├── Modify Rib
│   ├── Offset Face
│   ├── Remove Undercut (direct edit)
│   ├── Shrinkage compensation
│   │   ├── Uniform / directional
│   │   ├── Factor
│   │   └── Reference dimensions
│   └── Split Body
├── RULES
│   ├── Plastic Rules
│   │   └── New / duplicate / edit / assign / delete
│   ├── Material Selection
│   │   ├── Material library
│   │   ├── Polymer class
│   │   ├── Density
│   │   └── Shrinkage reference
│   ├── Wall Thickness
│   │   └── Nominal / minimum / maximum
│   ├── Draft Requirements
│   │   ├── External / internal / textured face
│   │   └── Minimum angle
│   ├── Rib guidelines
│   │   ├── Thickness ratio
│   │   └── Height / spacing
│   ├── Boss guidelines
│   │   └── Diameter ratio / wall thickness
│   ├── Minimum fillet / corner radius
│   ├── Snap-fit geometric clearance
│   └── Rule import / export
├── INSPECT
│   ├── Design Advice
│   │   ├── Rule-based geometric warnings
│   │   ├── Wall thickness
│   │   ├── Draft
│   │   ├── Ribs / bosses
│   │   └── Sharp internal corners
│   ├── Draft Analysis
│   │   └── Pull direction / positive / negative / inadequate draft
│   ├── Thickness Analysis
│   │   └── Min / max / deviation map
│   ├── Measure
│   ├── Undercut Analysis
│   ├── Parting line check
│   ├── Clearance analysis
│   └── Other shared inspection commands (§3.13)
├── CONSTRUCT (shared: §3.13)
├── INSERT (shared: §3.13)
└── SELECT (shared: §3.13)
```

## 3.9 Assembly — also supplies shared ASSEMBLE group

```text
ASSEMBLY
├── COMPONENTS
│   ├── New Component
│   │   ├── Internal / external reference
│   │   ├── Empty / from bodies
│   │   ├── Name / parent / part number
│   │   └── Activate component
│   ├── Insert Component
│   │   ├── Native project
│   │   ├── Linked external CAD file
│   │   ├── Library / standard component
│   │   ├── Independent copy
│   │   └── Initial placement
│   ├── Create Components from Bodies
│   │   ├── One component per body
│   │   └── Group selected bodies
│   ├── Duplicate Component
│   │   ├── Linked instance
│   │   └── Independent copy
│   ├── Edit in Place
│   │   ├── Activate component
│   │   ├── In-context references
│   │   └── Finish edit
│   ├── Replace Component
│   │   ├── Compatible part / revision
│   │   └── Retain joint references where resolvable
│   ├── Make Independent
│   ├── Promote / Demote component
│   ├── Reparent component
│   ├── Rename / remove component
│   ├── Suppress / Unsuppress component
│   ├── Standard parts
│   │   ├── Fasteners
│   │   │   ├── Bolt
│   │   │   ├── Screw
│   │   │   ├── Nut
│   │   │   ├── Washer
│   │   │   ├── Pin
│   │   │   └── Retaining ring
│   │   ├── Bearings
│   │   │   ├── Ball bearing
│   │   │   ├── Roller bearing
│   │   │   └── Plain bearing
│   │   ├── Mechanical components
│   │   │   ├── Shaft
│   │   │   ├── Spacer
│   │   │   ├── Gear (geometric generator)
│   │   │   ├── Pulley
│   │   │   └── Spring (geometric generator)
│   │   └── Standards / dimensions / material / part metadata
│   └── Component pattern
│       ├── Rectangular Pattern
│       ├── Circular Pattern
│       ├── Pattern on Path
│       └── Mirror Component
├── ASSEMBLE
│   ├── Joint
│   │   ├── Component 1 / Component 2
│   │   ├── Origin selection
│   │   │   ├── Inferred origin
│   │   │   └── Explicit Joint Origin
│   │   ├── Joint type
│   │   │   ├── Rigid (no free motion)
│   │   │   ├── Revolute (rotation)
│   │   │   ├── Slider (translation)
│   │   │   ├── Cylindrical (rotation and translation along axis)
│   │   │   ├── Pin-Slot (rotation plus guided translation)
│   │   │   ├── Planar (in-plane translations and normal-axis rotation)
│   │   │   └── Ball (three rotations)
│   │   ├── Alignment / flip
│   │   ├── Angle offset / linear offset
│   │   ├── Motion axis
│   │   ├── Joint limits
│   │   └── Preview motion
│   ├── As-Built Joint
│   │   ├── Components at current position
│   │   └── Joint type / axis / limits
│   ├── Joint Origin
│   │   ├── Point / centre / midpoint
│   │   ├── Between two references
│   │   ├── Axis / reference orientation
│   │   ├── Offset / angle
│   │   └── Flip orientation
│   ├── Constraint / Mate (alternate explicit assembly solver)
│   │   ├── Coincident
│   │   ├── Concentric
│   │   ├── Parallel
│   │   ├── Perpendicular
│   │   ├── Tangent
│   │   ├── Distance
│   │   ├── Angle
│   │   ├── Symmetric
│   │   ├── Lock
│   │   ├── Gear relation
│   │   ├── Screw relation
│   │   └── Rack and pinion relation
│   ├── Rigid Group
│   │   ├── Components / include child components
│   │   └── Preserve relative transforms
│   ├── Motion Link
│   │   ├── Link joint A and joint B
│   │   ├── Rotation-to-rotation
│   │   ├── Rotation-to-translation
│   │   ├── Translation-to-translation
│   │   └── Ratio / direction / offset
│   ├── Contact Sets
│   │   ├── Create / edit / delete contact set
│   │   ├── Components / bodies
│   │   └── Include all / selected pairs
│   ├── Enable Contact
│   │   ├── Selected sets
│   │   ├── All sets
│   │   └── Disable contact
│   └── Joint diagnostics
│       ├── Under-constrained
│       ├── Over-constrained
│       ├── Conflicting motion
│       ├── Missing references
│       ├── Degrees of freedom
│       └── Resolve / recompute
├── POSITION
│   ├── Move / Copy
│   │   ├── Free transform / translate / rotate
│   │   └── Coordinate system / copy
│   ├── Align
│   │   └── Source / target / flip / offset
│   ├── Ground
│   ├── Unground
│   ├── Ground to parent (fixed relative transform)
│   ├── Capture Position
│   ├── Revert Position
│   ├── Reset Component Transform
│   └── Set component origin
├── MOTION
│   ├── Drive Joint
│   │   ├── Select joint
│   │   ├── Target displacement / angle
│   │   ├── Step / direction
│   │   └── Play / pause / reset
│   ├── Edit Joint Limits
│   │   ├── Minimum / maximum
│   │   ├── Rest position
│   │   └── Enable / disable
│   ├── Animate Joint
│   │   └── Playback range / speed
│   ├── Motion Analysis
│   │   ├── Kinematic cycle
│   │   ├── Motion envelope / swept volume
│   │   ├── Clearance across motion
│   │   ├── Contact collision check
│   │   └── Plot joint position / angle
│   └── Mechanism configurations
│       ├── Save pose
│       └── Restore pose
├── INSPECT
│   ├── Interference
│   │   ├── All components
│   │   ├── Selected pair / group
│   │   ├── Report overlap volume
│   │   └── Ignore touching faces
│   ├── Measure
│   ├── Centre of Mass
│   │   └── Component / assembly
│   ├── Component Properties
│   │   ├── Part number / revision
│   │   ├── Material / mass
│   │   └── Bounding dimensions
│   ├── Clearance
│   ├── Degrees of freedom
│   ├── Assembly hierarchy
│   ├── Joint connectivity
│   ├── Unresolved links
│   ├── Assembly report / BOM
│   └── Other shared inspection commands (§3.13)
├── CONSTRUCT (shared: §3.13)
├── INSERT (shared: §3.13)
└── SELECT (shared: §3.13)
```

## 3.10 Manage — also supplies shared CONFIGURE group

```text
MANAGE
├── PARAMETERS
│   ├── Change Parameters
│   │   ├── Search / filter / sort
│   │   ├── Name / value / expression / units / comment
│   │   ├── Linked references
│   │   └── Recompute
│   ├── User Parameters
│   │   ├── New / edit / rename / duplicate / delete
│   │   ├── Numeric
│   │   ├── Boolean (where supported)
│   │   ├── String (metadata only or supported expression contexts)
│   │   └── Length / angle / unitless / other dimensional quantities
│   ├── Model Parameters
│   │   ├── Feature dimensions
│   │   ├── Sketch dimensions
│   │   ├── Read-only / editable
│   │   └── Feature dependency
│   ├── Import Parameters
│   │   ├── CSV / JSON
│   │   ├── Merge / replace
│   │   ├── Unit mapping
│   │   └── Conflict review
│   ├── Export Parameters
│   │   ├── Selected / all
│   │   └── CSV / JSON
│   ├── Parameter groups
│   │   └── New / edit / remove
│   ├── Equation manager
│   │   ├── Functions / operators
│   │   ├── Validate units
│   │   └── Detect cyclic dependencies
│   └── Parameter study
│       ├── Input list / range
│       └── Rebuild and compare
├── CONFIGURE
│   ├── Create Configuration
│   │   ├── Name / base configuration
│   │   ├── Parameter values
│   │   ├── Feature suppression
│   │   ├── Component suppression / replacement
│   │   └── Material / appearance overrides
│   ├── Edit Configuration
│   │   ├── Activate configuration
│   │   ├── Edit values
│   │   └── Edit relationships
│   ├── Configuration Table
│   │   ├── Rows (configuration variants)
│   │   ├── Columns (parameters / features / components / metadata)
│   │   ├── Add / remove rows
│   │   ├── Add / remove columns
│   │   ├── Import / export CSV
│   │   └── Validate configurations
│   ├── Duplicate Configuration
│   ├── Delete Configuration
│   ├── Rename Configuration
│   ├── Set Default Configuration
│   ├── Switch Configuration
│   └── Publish / export selected configurations
├── MATERIALS
│   ├── Physical Material
│   │   ├── Assign to body / component
│   │   ├── Replace / remove
│   │   └── Material source
│   ├── Appearance
│   │   ├── Assign to face / body / component
│   │   ├── Colour
│   │   ├── Transparency
│   │   ├── Surface finish
│   │   ├── Texture reference
│   │   └── Restore default
│   ├── Material Library
│   │   ├── Search / category filter
│   │   ├── Add / import
│   │   ├── Export
│   │   └── Library versions
│   ├── Custom Materials
│   │   ├── Name / category
│   │   ├── Density
│   │   ├── Elastic properties (metadata)
│   │   ├── Thermal properties (metadata)
│   │   ├── Optical / radiative properties (metadata)
│   │   ├── Units / references
│   │   └── Save / duplicate / delete
│   └── NEE Materials link
│       ├── Map material ID
│       ├── Refresh properties
│       └── Report unmapped materials
├── DOCUMENT
│   ├── Document Properties
│   │   ├── Title / author / revision / description
│   │   ├── Project identifier
│   │   └── Custom properties
│   ├── Units
│   │   ├── Length
│   │   ├── Angle
│   │   ├── Mass
│   │   ├── Display precision
│   │   └── Unit conversion
│   ├── Design History
│   │   ├── Parametric history
│   │   ├── Direct edit mode (conversion confirmation)
│   │   ├── Recompute all
│   │   ├── Feature dependencies
│   │   └── Rollback / restore
│   ├── Version History
│   │   ├── Save version
│   │   ├── View / compare
│   │   ├── Restore copy
│   │   └── Version notes
│   ├── External References
│   │   ├── List references
│   │   ├── Update
│   │   ├── Locate missing file
│   │   ├── Relink
│   │   ├── Replace
│   │   ├── Break link
│   │   └── Freeze revision
│   ├── Named views
│   │   └── Create / edit / rename / delete
│   ├── Coordinate systems
│   │   └── Document / component / export coordinates
│   └── Document cleanup
│       ├── Unused bodies / sketches / materials
│       └── Preview removals
├── COMPONENTS
│   ├── Component Management
│   │   └── Create / rename / replace / suppress / remove
│   ├── Component Properties
│   │   ├── Part number / revision / description
│   │   └── Supplier / custom metadata
│   ├── Component Hierarchy
│   │   ├── Parent / children / instances
│   │   └── Reparent / group
│   ├── Bill of Materials
│   │   ├── Structured
│   │   ├── Parts only
│   │   ├── Indented
│   │   ├── Quantity / part number / material / mass
│   │   ├── Custom columns
│   │   └── Export CSV / XLSX
│   └── Instance management
│       ├── Linked / independent
│       └── Find all instances
├── TEMPLATES
│   ├── Create Template
│   │   ├── Units / default rules
│   │   ├── Default parameters / materials
│   │   └── Document settings
│   ├── Load Template
│   └── Manage Templates
│       ├── Edit / copy / rename / delete
│       ├── Import / export
│       └── Set default
└── PROJECT DATA
    ├── Named selection sets
    │   └── Create / edit / rename / delete
    ├── Attribute sets
    │   ├── Create / edit / delete
    │   └── Assign to geometry
    ├── Revision and change notes
    └── Design comparison
        ├── Geometry
        ├── Parameters
        └── Component structure
```

## 3.11 Utilities

```text
UTILITIES
├── VALIDATION
│   ├── Check Geometry
│   │   ├── Geometry and topology
│   │   └── Tolerance / precision
│   ├── Check Solid Bodies
│   │   ├── Closed shells / valid volume
│   │   └── Non-manifold topology
│   ├── Check Surface Bodies
│   │   └── Free edges / orientation / continuity
│   ├── Check Watertightness
│   │   └── Open boundaries / leak paths
│   ├── Detect Duplicate Entities
│   │   └── Faces / edges / vertices / bodies
│   ├── Detect Invalid Geometry
│   │   ├── Self-intersections
│   │   ├── Degenerate edges
│   │   ├── Invalid wires
│   │   ├── Inconsistent face normals
│   │   └── Sliver faces
│   ├── Validate assembly
│   │   ├── Broken references
│   │   ├── Unresolved constraints
│   │   └── Interference
│   ├── Validate feature graph
│   │   └── Cycles / missing parents / failed rebuild
│   └── Validate for meshing
│       ├── Small features
│       ├── Gaps / overlaps
│       ├── Closed-domain check
│       └── Named boundary completeness
├── REPAIR
│   ├── Heal Geometry
│   │   ├── Automatic / selectable fixes
│   │   ├── Healing tolerance
│   │   └── Preview changes
│   ├── Repair Faces
│   │   └── Rebuild / replace / trim
│   ├── Repair Edges
│   │   └── Reconnect / rebuild / merge
│   ├── Close Gaps
│   │   └── Sewing tolerance
│   ├── Remove Duplicates
│   ├── Fix Surface Orientation
│   │   └── Reverse face / shell normals
│   ├── Sew Shells
│   ├── Repair Wires
│   ├── Fix Missing P-curves / curve representations
│   ├── Fix Self-Intersections (where solvable)
│   └── Rebuild Solid
│       ├── From closed shell
│       └── Validate result
├── SIMPLIFICATION
│   ├── Remove Features
│   │   ├── Holes / fillets / chamfers / pockets
│   │   └── Feature size threshold
│   ├── Remove Small Faces
│   │   └── Area threshold
│   ├── Remove Small Edges
│   │   └── Length threshold
│   ├── Remove Holes
│   │   ├── Diameter threshold
│   │   ├── Through / blind
│   │   └── Fill and heal
│   ├── Simplify Geometry
│   │   ├── Merge same-domain faces
│   │   ├── Remove unnecessary edges
│   │   ├── Analytic surface recognition
│   │   └── Tolerance / deviation
│   ├── Defeature for analysis
│   │   ├── Exclude internal details
│   │   ├── Remove fasteners
│   │   ├── Replace parts by envelopes
│   │   └── Suppress cosmetic features
│   ├── Generate mid-surfaces (optional)
│   │   ├── Select thin wall bodies
│   │   └── Thickness metadata
│   └── Geometry comparison
│       ├── Original vs simplified
│       ├── Volume / area difference
│       └── Maximum deviation
├── CONVERSION
│   ├── Solid to Surface
│   │   └── Extract all / selected faces
│   ├── Surface to Solid
│   │   └── Stitch / validate closed shell
│   ├── Solid to Mesh
│   │   └── Tessellation settings
│   ├── Mesh to BREP
│   │   ├── Faceted conversion
│   │   └── Reconstructed surface conversion
│   ├── Unit Conversion
│   │   ├── Input / output units
│   │   └── Scale factor / validation
│   ├── Analytic to NURBS
│   │   └── Degree / tolerance
│   ├── NURBS to Analytic (where fitted)
│   │   ├── Plane / cylinder / cone / sphere
│   │   └── Fit tolerance
│   └── BREP format conversion
│       └── STEP / IGES / native BREP (supported readers/writers)
├── DIAGNOSTICS
│   ├── Import Diagnostics
│   │   ├── Missing geometry
│   │   ├── Failed entities
│   │   ├── Units / orientation
│   │   └── Source metadata
│   ├── Export Diagnostics
│   │   ├── Unsupported entities
│   │   ├── Validation report
│   │   └── Export warnings
│   ├── Feature Diagnostics
│   │   ├── Failed feature
│   │   ├── Missing references
│   │   ├── Dependency graph
│   │   └── Recompute
│   ├── Geometry Statistics
│   │   ├── Body / shell / face / edge / vertex count
│   │   ├── Area / volume / bounding box
│   │   └── Tolerance distribution
│   ├── Application Logs
│   │   ├── Error / warning / information
│   │   └── Filter / export / clear
│   ├── Performance diagnostics
│   │   ├── Recompute time
│   │   ├── Geometry operation duration
│   │   ├── Tessellation / rendering statistics
│   │   └── Memory usage
│   └── Solver diagnostics
│       ├── Sketch solve time / residual
│       ├── Assembly constraints
│       └── Invalid dependencies
├── RECOVERY
│   ├── Backup
│   │   ├── Current project
│   │   ├── Incremental / full snapshot
│   │   └── Destination
│   ├── Restore
│   │   ├── Choose backup
│   │   ├── Preview version
│   │   └── Restore as new copy
│   ├── Recover Document
│   │   ├── Autosave
│   │   ├── Crash recovery
│   │   └── Recover last valid feature state
│   └── Emergency export
│       ├── Valid bodies only
│       └── Report skipped objects
└── ENGINEERING PREPARATION
    ├── Generate enclosure
    │   ├── Box / cylinder / custom boundary
    │   └── Clearance
    ├── Extract internal cavity
    │   ├── Cap openings
    │   └── Extract fluid regions
    ├── Imprint / partition interfaces
    │   └── Body pairs / imprint edges
    ├── Identify shared faces
    │   └── Coincident interface detection
    ├── Named regions
    │   ├── Inlet / outlet / wall / symmetry / interface / generic
    │   └── Assign custom region names
    ├── Named boundary sets
    │   └── Create / edit / delete / map faces
    ├── Extract reference geometry
    │   └── Axis / point / plane / surface
    └── Validate handoff
        ├── Geometry units
        ├── Coordinate system
        ├── Watertightness
        └── Named regions / material mapping
```

## 3.12 Automation

```text
AUTOMATION
├── SCRIPTS
│   ├── New Script
│   │   ├── Language / template
│   │   └── Name / folder
│   ├── Open Script
│   ├── Edit Script
│   ├── Run Script
│   │   ├── Current document
│   │   ├── Selected objects
│   │   ├── Batch input
│   │   └── Arguments
│   ├── Stop Script
│   ├── Manage Scripts
│   │   ├── Add / rename / duplicate / remove
│   │   └── Permissions / trusted scripts
│   └── Debug Script
│       ├── Breakpoints
│       ├── Step / continue
│       ├── Variables / stack
│       └── Console
├── ADD-INS
│   ├── Create Add-in
│   │   └── Template / manifest / command registration
│   ├── Install Add-in
│   │   ├── Local package
│   │   ├── Verify compatibility
│   │   └── Review permissions
│   ├── Enable Add-in
│   ├── Disable Add-in
│   ├── Remove Add-in
│   ├── Update Add-in
│   ├── Add-in settings
│   └── Manage dependencies / API compatibility
├── BATCH OPERATIONS
│   ├── Batch Import
│   │   ├── Files / directory
│   │   └── Format settings / units
│   ├── Batch Export
│   │   ├── Selected documents / bodies / configurations
│   │   └── File format / naming / destination
│   ├── Batch Conversion
│   │   ├── Source / destination formats
│   │   └── Conversion options
│   ├── Batch Validation
│   │   ├── Geometry check profile
│   │   └── Report failures
│   ├── Batch Repair
│   │   ├── Repair rule set
│   │   └── Preview / output folder
│   ├── Batch Parameter Update
│   │   ├── CSV / JSON inputs
│   │   └── Recompute each variant
│   ├── Batch NEE Handoff
│   │   ├── Region / material mapping preset
│   │   └── Export manifest
│   └── Batch queue
│       ├── Start / pause / resume / cancel
│       ├── Retry failed jobs
│       └── Progress / report
├── MACROS
│   ├── Record Macro
│   │   └── Record commands / parameters
│   ├── Stop Recording
│   ├── Run Macro
│   │   └── Active document / selection
│   ├── Manage Macros
│   │   ├── Edit / rename / duplicate / delete
│   │   ├── Import / export
│   │   └── Assign shortcut
│   └── Validate macro references
├── API
│   ├── API Documentation
│   ├── API Console
│   ├── API Settings
│   │   ├── Enable local scripting interface
│   │   ├── Permissions
│   │   └── Sandbox policy / plugin trust
│   ├── Command registry
│   │   ├── List commands / metadata
│   │   └── Register custom command
│   ├── Event subscriptions
│   │   ├── Document opened / saved
│   │   ├── Selection changed
│   │   └── Feature recomputed
│   └── Automation logs
├── OUTPUT CONSOLE
│   ├── Standard output
│   ├── Errors / warnings
│   ├── Clear / copy / export output
│   └── Execution status
└── TASKS
    ├── Task queue
    ├── Background progress
    ├── Cancel task
    └── Export execution report
```

## 3.13 Shared toolbar dropdowns — complete definitions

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

## 3.14 NEE Spectrum Integration — optional design toolbar

```text
NEE SPECTRUM INTEGRATION
├── PREPARE
│   ├── Validate CAD geometry (shared Utilities)
│   ├── Create engineering regions
│   ├── Named face groups
│   ├── Named body groups
│   ├── Extract fluid volume (shared Solid)
│   ├── Simplify for analysis (shared Utilities)
│   ├── Interface identification
│   ├── Assign coordinate system
│   └── Check geometry units
├── MATERIAL MAPPING
│   ├── Assign existing material IDs
│   ├── Create missing material record
│   ├── Refresh from NEE Materials
│   ├── Map face-level surface properties
│   └── Validate missing / mismatched properties
├── HANDOFF
│   ├── Send to NEE Mesh
│   │   ├── Selected bodies / components
│   │   ├── BREP geometry / tessellated preview
│   │   ├── Region names / boundary IDs
│   │   ├── Geometry tolerance / units
│   │   └── Coordinate transform
│   ├── Send to NEE Materials
│   │   ├── Material IDs
│   │   └── Body / face associations
│   ├── Send to NEE Data
│   │   ├── Project version
│   │   ├── Native document / metadata
│   │   └── Geometry revision
│   ├── Send to analysis modules
│   │   ├── NEE CFD (fluid and solid geometric regions)
│   │   ├── NEE BRDF (surface regions / material identifiers)
│   │   ├── NEE Atmosphere (reference geometry / coordinate metadata if needed)
│   │   ├── NEE Environment (geometric scene references)
│   │   ├── NEE IR (geometry / material identifiers)
│   │   ├── NEE Sensor (geometric references)
│   │   └── NEE LOR (geometric references)
│   ├── Send to NEE Visualizer
│   │   ├── Tessellated display geometry
│   │   └── Named components / appearance references
│   └── Export integration package
│       ├── Geometry payload
│       ├── Units / coordinate frame
│       ├── Material and boundary mapping
│       ├── Manifest / revision ID
│       └── Validation report
├── SYNCHRONIZATION
│   ├── Refresh linked geometry
│   ├── Compare revisions
│   ├── Check missing references
│   ├── Resolve material / boundary mapping conflicts
│   ├── Re-export changed bodies
│   └── View module handoff history
└── STATUS
    ├── Validation failed / warning / passed
    ├── Pending / transferring / completed / failed
    ├── Retry / cancel
    └── View export log
```

## 3.15 Design-specific contextual and auxiliary toolbars

```text
CONTEXTUAL COMMANDS
├── Sketch edit
│   ├── Create / Modify / Constraints / Inspect / Insert / Select (§3.3)
│   ├── Sketch Palette (§3.3)
│   ├── Finish Sketch
│   └── Cancel Sketch
├── Form edit
│   ├── Create / Modify / Symmetry / Utilities / Construct / Inspect / Insert / Select (§3.6)
│   ├── Finish Form
│   └── Cancel Form
├── Flat Pattern edit
│   ├── Add flat-only features
│   ├── Delete / suppress flat-only features
│   ├── Edit bend lines and display
│   ├── Validate
│   ├── Export Flat Pattern
│   ├── Finish Flat Pattern
│   └── Cancel edit
├── Component edit
│   ├── Activate
│   ├── Edit in Place
│   ├── Isolate
│   ├── Return to parent
│   └── Finish edit
├── Direct edit
│   ├── Move Face
│   ├── Offset Face
│   ├── Replace Face
│   ├── Delete Face
│   ├── Edit primitive dimensions
│   ├── Combine / split
│   └── Commit / cancel edit
├── Active feature edit
│   ├── Edit feature inputs
│   ├── Edit sketch
│   ├── Change selection
│   ├── Recompute preview
│   ├── Suppress / unsuppress
│   ├── Rollback to feature
│   └── Commit / cancel edit
├── Configuration edit
│   ├── Active configuration
│   ├── Filter configurable objects
│   ├── Configuration table
│   ├── Activate / validate / apply
│   └── Finish edit
├── Mesh edit
│   ├── Select mesh faces / edges / vertices
│   ├── Repair / reduce / remesh / smooth
│   ├── Convert / validate mesh
│   └── Commit / cancel
├── Viewport tool strip
│   ├── Home view
│   ├── Standard views (front / rear / left / right / top / bottom / isometric)
│   ├── Orbit / free orbit / constrained orbit
│   ├── Pan
│   ├── Zoom / zoom window / fit selected / fit all
│   ├── Orthographic / perspective
│   ├── Display style
│   │   ├── Shaded
│   │   ├── Shaded with edges
│   │   ├── Wireframe
│   │   ├── Hidden line
│   │   └── Transparent
│   ├── Work grid / plane
│   │   ├── Grid spacing
│   │   └── Snap settings
│   ├── Visibility
│   │   ├── Show all
│   │   ├── Hide selected
│   │   ├── Isolate / unisolate
│   │   └── Ghost other components
│   ├── Section clipping
│   ├── Named views
│   └── Screenshot
├── Browser context actions (entry points, not a replacement for §5 / §8)
│   ├── Activate component
│   ├── Rename
│   ├── Show / hide
│   ├── Isolate
│   ├── Select all children
│   ├── Properties
│   ├── Edit feature / sketch
│   ├── Suppress / unsuppress
│   ├── Delete / remove
│   └── Create selection set
└── Timeline action strip
    ├── Play history
    ├── Step backward / forward
    ├── Move to start / end
    ├── Rollback
    ├── Edit feature
    ├── Suppress / unsuppress
    ├── Reorder
    ├── Group / ungroup
    ├── Find upstream / downstream dependencies
    └── Recompute
```

## 3.16 Standard command dialog hierarchy — applies to every executable modelling command

```text
COMMAND DIALOG
├── Header
│   ├── Command name
│   ├── Help
│   ├── Close / cancel
│   └── Pin dialog (optional)
├── Inputs
│   ├── Active document / component
│   ├── Geometry selection
│   │   ├── Selection slot
│   │   ├── Allowed entity types
│   │   ├── Single / multiple
│   │   ├── Clear / replace
│   │   ├── Highlight
│   │   └── Selection filters
│   ├── Parameter entries
│   │   ├── Numeric value
│   │   ├── Unit
│   │   ├── Expression
│   │   ├── Parameter reference
│   │   ├── Dropdown / radio / check
│   │   ├── Reference object
│   │   └── Coordinate system
│   └── Advanced settings
│       ├── Tolerance (when exposed)
│       ├── Continuity (where relevant)
│       ├── Target scope
│       └── Name resulting entity
├── In-canvas interaction
│   ├── Drag handle
│   ├── Direction arrow
│   ├── Rotation handle
│   ├── Distance / angle annotation
│   ├── Flip direction
│   └── Live selection highlight
├── Result
│   ├── Output target
│   │   ├── New Body
│   │   ├── New Component
│   │   ├── Join
│   │   ├── Cut
│   │   ├── Intersect
│   │   ├── Surface body
│   │   ├── Mesh body
│   │   ├── Reference object
│   │   ├── Modify existing object
│   │   ├── Analysis object
│   │   └── File / report
│   ├── Keep inputs / tools (where relevant)
│   ├── Dependency tracking
│   ├── Preview
│   │   ├── On / off
│   │   ├── Recompute preview
│   │   ├── Cancel preview
│   │   ├── Temporary geometry
│   │   └── Warning / invalid state
│   ├── Validation
│   │   ├── Missing inputs
│   │   ├── Wrong entity type
│   │   ├── Invalid value / units
│   │   ├── Conflicting options
│   │   ├── Reference lost
│   │   ├── Invalid resulting geometry
│   │   ├── Operation unavailable
│   │   └── Kernel failure
│   └── Action buttons
│       ├── OK / commit
│       ├── Apply (where repeatable)
│       ├── Reset
│       └── Cancel
├── Commit behaviour
│   ├── Start undoable transaction
│   ├── Create / edit feature or non-geometric object
│   ├── Update dependencies
│   ├── Validate final result
│   ├── Update viewport / browser / timeline
│   ├── Roll back transaction on failure
│   └── Mark document dirty only after successful change
└── Command availability
    ├── Empty document / active document
    ├── Active component
    ├── Parametric / direct history
    ├── Sketch edit / solid edit / form edit / flat pattern edit
    ├── Selected entity type
    ├── Read-only / editable
    ├── Required engine or translator availability
    └── Optional or unsupported capability
```

Implementation guidance: register each executable command once with a stable ID; shared placements are aliases, not duplicate implementations. Store submenu hierarchy separately from conditional dialog schema. The toolbar can show only commands valid in the active context, and disable unavailable commands with a reason. Treat every optional capability as a requirement to evaluate, not an already supported function. In particular, freeform subdivision, mesh reconstruction, sheet-metal unfolding, plastic feature generation, assembly constraints, feature recognition, advanced healing and proprietary-file translators require separate engineering and validation beyond basic solid modelling.

