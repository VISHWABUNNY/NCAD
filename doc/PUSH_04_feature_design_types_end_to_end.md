# Push 4 — Design-Type-Aware Architecture, Ribbon/Browser Differentiation & OCCT Command Flow

- **Remote Branch / Ref**: `origin/feature/design-types-end-to-end` (merged fast-forward into `origin/main`)
- **Commit**: `e443ed4` (`Implement design-type-aware ribbon, browser, viewport, and OCCT backend flow`)
- **Date**: 2026-12-30

---

## 1. What Was Done

1. **Removed Deprecated Electronics Cards**:
   - Removed `Electronics Design` (`electronicsCard`) and `Electronics Library` (`libraryCard`) from [NewDesignDialog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/home/NewDesignDialog.ui), updated `cardGrid` to a 2×2 layout (`Part Design`, `Assembly Design`, `Hybrid Design`, `Drawing`), and removed unused entries from [ui_art.qrc](file:///c:/Users/HP/Desktop/NCAD/resources/ui_art.qrc).
   - Updated [HomeDashboardWidget.cpp](file:///c:/Users/HP/Desktop/NCAD/src/ui/home/HomeDashboardWidget.cpp) to display design-type-specific icons on recent-design grid tiles.
2. **Centralized Design-Type Policy & Controlled Conversions**:
   - Created [DesignTypePolicy.h](file:///c:/Users/HP/Desktop/NCAD/src/core/DesignTypePolicy.h) and [DesignTypePolicy.cpp](file:///c:/Users/HP/Desktop/NCAD/src/core/DesignTypePolicy.cpp) (registered in [CMakeLists.txt](file:///c:/Users/HP/Desktop/NCAD/CMakeLists.txt)).
   - Extended [Types.h](file:///c:/Users/HP/Desktop/NCAD/src/core/Types.h) with `DesignType` (`Part`, `Assembly`, `Hybrid`, `Drawing`), `BodyState::componentId`, `ComponentOccurrence`, `JointInfo`, `SketchInfo`, `DrawingSheetInfo`, and `DocumentInfo::referencedDesignId` / `referencedDesignName`.
   - Extended [IBackendServices.h](file:///c:/Users/HP/Desktop/NCAD/src/interfaces/IBackendServices.h) and [OcctBackend](file:///c:/Users/HP/Desktop/NCAD/src/backend/occt/OcctBackend.cpp) with `convertDesignType()`, `createLinkedDrawing()`, component/joint/sketch/drawing-sheet/contact-set/motion-study/analysis state in `.ncad` JSON v1, and real `OcctCommandService` replacing `StubCommandService`.
3. **Design-Type-Specific Ribbon, Browser, NavBar, Viewport & Context Menus**:
   - **Ribbon**: Updated [RibbonCatalog](file:///c:/Users/HP/Desktop/NCAD/src/ui/ribbon/RibbonCatalog.cpp), [RibbonWidget](file:///c:/Users/HP/Desktop/NCAD/src/ui/ribbon/RibbonWidget.cpp), and [RibbonController](file:///c:/Users/HP/Desktop/NCAD/src/controllers/RibbonController.cpp) to enforce the toolbar availability matrix per `DesignType` and add 5 Drawing tabs (`DRAWING VIEWS`, `DIMENSIONS`, `ANNOTATIONS`, `TABLES`, `DRAWING OUTPUT`).
   - **Browser**: Updated [BrowserWidget](file:///c:/Users/HP/Desktop/NCAD/src/ui/browser/BrowserWidget.cpp) and [BrowserController](file:///c:/Users/HP/Desktop/NCAD/src/controllers/BrowserController.cpp) to share core nodes (`Document Settings`, `Named Views`, `Origin`) while rendering distinct node trees and conversion/linked-drawing actions for `Part`, `Assembly`, `Hybrid`, and `Drawing`.
   - **NavBar, Viewport & Context Menus**: Updated [ViewportNavBar](file:///c:/Users/HP/Desktop/NCAD/src/ui/bottombar/ViewportNavBar.cpp), [ViewportCanvasWidget](file:///c:/Users/HP/Desktop/NCAD/src/ui/ViewportCanvasWidget.cpp), [ViewportController](file:///c:/Users/HP/Desktop/NCAD/src/controllers/ViewportController.cpp), [ContextMenuCatalog](file:///c:/Users/HP/Desktop/NCAD/src/ui/contextmenu/ContextMenuCatalog.cpp), and [ContextMenuFactory](file:///c:/Users/HP/Desktop/NCAD/src/ui/contextmenu/ContextMenuFactory.cpp) for 2D Drawing mode vs. 3D Design mode and design-type-filtered right-click menus.
4. **Expanded Native Tests**:
   - Updated [tests/topbar_foundation.cpp](file:///c:/Users/HP/Desktop/NCAD/tests/topbar_foundation.cpp) to cover `DesignTypePolicy` tab/command checks, controlled conversions, linked Drawing creation, OCCT modeling commands, `.ncad` round-trips, and rejection of `"Electronics Design"`.

---

## 2. How It Was Done

- **Policy-Driven UI & Backend**:
  - `policy::isDesignTabVisible()` controls which tabs appear in `RibbonWidget` (`Part` hides `ASSEMBLY`; `Assembly` hides `SOLID`/`SURFACE`/`MESH`/`SHEET METAL`/`PLASTIC`/`SKETCH`/`FORM`; `Hybrid` shows all Design tabs; `SKETCH`/`FORM` are contextual during `SketchEdit`/`FormEdit`; `Drawing` switches to `WorkspaceMode::Drawing` and shows the 5 Drawing tabs).
  - `policy::checkCommandAvailability()` gates `OcctCommandService::executeCommand()` and context-menu actions so part modeling and internal component creation are blocked in default `Assembly Design`, `Insert Component` / `Joint` / `Contact Set` / `Motion Study` require `Assembly` or `Hybrid`, and 2D view/sheet/table commands require `Drawing`.
  - `policy::checkDesignConversion()` enforces controlled transitions (`Part ↔ Assembly/Hybrid` when no child components/external refs/joints block downgrades; `Hybrid → Assembly`; 3D → `Drawing` via `createLinkedDrawing()` creating a separate linked document).
- **Real OCCT Command Execution (`OcctCommandService`)**:
  - Executes `Box`, `Cylinder`, `Sphere`, `Torus`, `Extrude`, `Revolve`, `Fillet` (`BRepFilletAPI_MakeFillet`), `Chamfer` (`BRepFilletAPI_MakeChamfer`), `Combine` (`BRepAlgoAPI_Fuse`), `Move / Copy`, 2D sketch entities (`Line`, `2-Point Rectangle`, `Center Diameter Circle`), `New Component` / `Insert Component`, `Joint`, `Contact Set`, `Motion Study`, `Base View` / `Projected View` / `New Sheet`, and `Measure` / `Bounding Box` (`BRepBndLib` + `BRepGProp`) with undo checkpoints.
- **2D Drawing Mode Adaptation**:
  - `ViewportNavBar::setDrawingMode(true)` hides `Orbit`, `Look At`, and `Viewports`, keeping `Pan`, `Zoom`, `Fit`, `Display Settings`, and `Grid & Snaps`.
  - `ViewportCanvasWidget::setDrawingMode(true)` locks the camera to top-down orthographic (`V3d_Zpos`), hides the 3D `AIS_ViewCube` and `viewHomeButton`, and maps orbit/middle-drag to 2D pan.

---

## 3. Working Functionality

- **Distinct End-to-End Workflows**:
  - **Part Design**: Single-part ribbon, Browser (`Document Settings`, `Named Views`, `Origin`, `Bodies`, `Sketches`, `Construction`, `Analysis`), and real OCCT solid/sketch/fillet/chamfer/measure commands.
  - **Assembly Design**: Assembly-focused ribbon (`ASSEMBLY`, `MANAGE`, `UTILITIES`, `AUTOMATION`, `SPECTRUM`), Browser (`Document Settings`, `Named Views`, `Origin`, `Joints`, `Contact Sets`, `Motion Studies`, component occurrences), external component insertion, and joints.
  - **Hybrid Design**: Full ribbon + combined Browser (`Bodies`, `Sketches`, `Construction`, `Joints`, `Contact Sets`, `Motion Studies`, internal/external components, `Analysis`).
  - **Drawing**: Separate linked document (`Create Linked Drawing…` or new `Drawing`) with 5 Drawing tabs, sheet-based Browser (`Sheet Settings`, `Border`, `Title Block`, `Drawing Sketches`, `Design References`, views, `Parts List`), and locked 2D orthographic pan/zoom viewport.
- **Verified Checks**: `validate_theme.py`, `validate_topbar_foundation.py`, `validate_viewport_composition.py`, and `NCAD_HeaderFoundation` CTest (`Passed`, 2.16 s) all verified on commit `e443ed4`.
