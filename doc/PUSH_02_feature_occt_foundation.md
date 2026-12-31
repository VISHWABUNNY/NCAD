# Push 2 — Viewport Context Menus & OpenCascade (OCCT) Backend Foundation

- **Remote Branch / Ref**: `origin/feature/occt-foundation` (plus baseline stabilization commits `52004d0` and `7cf42d1` on `main` / `refactor/monochrome-theme`)
- **Commit Range**: `8af928d` → `7cf42d1` (`8af928d`, `fd4be51`, `52004d0`, `7cf42d1`)
- **Dates**: 2026-12-20 → 2026-12-21

---

## 1. What Was Done

1. **Viewport Context Menu & Quick Actions (`8af928d`)**:
   - Added [ViewportContextMenu.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/contextmenu/ViewportContextMenu.ui) and [ViewportQuickActions.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/contextmenu/ViewportQuickActions.ui) for rich right-click viewport menus with an embedded quick-action button bar (`Repeat`, `Undo`, `Redo`, `Delete`, `Move / Copy`, `Press Pull`, `Hole`).
   - Updated [ContextMenuFactory](file:///c:/Users/HP/Desktop/NCAD/src/ui/contextmenu/ContextMenuFactory.cpp) and [CommandPalettePopup](file:///c:/Users/HP/Desktop/NCAD/src/ui/palette/CommandPalettePopup.cpp) with `acceptFromContext()` / `cancelFromContext()`.
2. **Real OpenCascade (OCCT) Backend & CAD Exchange (`fd4be51`)**:
   - Added OpenCascade (`>= 7.8`) linkage in [CMakeLists.txt](file:///c:/Users/HP/Desktop/NCAD/CMakeLists.txt) (`FoundationClasses`, `ModelingData`, `ModelingAlgorithms`, `Visualization`, `ApplicationFramework`, `DataExchange`).
   - Implemented [CadExchange.h](file:///c:/Users/HP/Desktop/NCAD/src/backend/occt/CadExchange.h) and [CadExchange.cpp](file:///c:/Users/HP/Desktop/NCAD/src/backend/occt/CadExchange.cpp) for real CAD file import/export.
   - Implemented [OcctBackend.h](file:///c:/Users/HP/Desktop/NCAD/src/backend/occt/OcctBackend.h) and [OcctBackend.cpp](file:///c:/Users/HP/Desktop/NCAD/src/backend/occt/OcctBackend.cpp) (`OcctDocumentService`, `OcctSceneService`, `OcctViewportService`, `OcctHistoryService`, `OcctBackendHost`) and wired `OcctBackendHost` into [main.cpp](file:///c:/Users/HP/Desktop/NCAD/main.cpp).
   - Replaced the custom QPainter `ViewCubeWidget` with a real OCCT `AIS_ViewCube` inside [ViewportCanvasWidget](file:///c:/Users/HP/Desktop/NCAD/src/ui/ViewportCanvasWidget.cpp) (`V3d_Viewer`, `V3d_View`, `AIS_InteractiveContext`, `AIS_Shape`, `AIS_ViewController`).
3. **Viewport Layout Sync & Build Cleanup (`52004d0`, `7cf42d1`)**:
   - Adjusted CMake test configuration (`52004d0`) and added `ViewportCanvasWidget::synchronizeWindowSize()` plus deferred layout updates in [ViewportController.cpp](file:///c:/Users/HP/Desktop/NCAD/src/controllers/ViewportController.cpp) (`7cf42d1`).

---

## 2. How It Was Done

- **Native `.ncad` Persistence**: `OcctDocumentService` serializes each `CadBody` (`id`, `name`, `material`, `transform`, `visible`, and Base64-encoded `BRepTools::Write` geometry) into compact JSON via `QSaveFile` (`format: "NCAD"`, `version: 1`) and restores `TopoDS_Shape` + transforms on `openFile`.
- **Interchange Translators (`CadExchange`)**:
  - Uses `STEPControl_Reader`/`Writer`, `IGESControl_Reader`/`Writer`, `RWStl`/`StlAPI_Writer`, `RWObj_CafReader` + `Poly_Triangulation` OBJ writer, `BRepTools`, and a custom ASCII `DXF` reader/writer (`LINE`, `POINT`, `CIRCLE`, `ARC`, `LWPOLYLINE` with `$INSUNITS` scaling to mm).
  - Stages exports in a `QTemporaryDir` and commits via `QSaveFile` (`atomicCopy`) so failed exports never corrupt existing files.
- **Snapshot Undo/Redo & Transform Pipeline**:
  - `OcctDocumentService::checkpoint()` captures `CadState` snapshots (up to 50 undo levels); `OcctHistoryService` maps timeline scrubbing directly to undo/redo steps.
  - `OcctSceneService::setBodyTransform()` validates finite coordinates and positive uniform scale, computing `transformed(original, t)` via `TopLoc_Location` or `BRepBuilderAPI_Transform`.
- **3D Scene Presentation**: `ViewportCanvasWidget` displays `AIS_Shape` objects with face selection activation (`AIS_Shape::SelectionMode(TopAbs_FACE)`), rectangular grid, origin planes (`XY`, `YZ`, `XZ`), `AIS_ViewCube`, and display styles (`Shaded`, `ShadedWithEdges`, `Wireframe`, `Transparent`).

---

## 3. Working Functionality

- **Open / Import / Save / Export**: Opens `.ncad` projects and imports/exports `.step`/`.stp`, `.iges`/`.igs`, `.stl`, `.obj`, `.brep`, and ASCII `.dxf` (returning explicit errors for unsupported `.f3d` or mesh-to-STEP reconstruction).
- **Real 3D Viewport**: Renders imported/opened OCCT B-Rep and mesh bodies with `Orbit`, `Pan`, `Zoom`, `Fit All`, `ViewPreset` (`Front`, `Rear`, `Left`, `Right`, `Top`, `Bottom`, `Iso`), `Orthographic`/`Perspective` projection, body picking, and origin-plane visibility toggles.
- **Body Management & Undo/Redo**: Browser & Properties sync body selection, per-body visibility, isolation, removal, material (`Steel`, `Aluminum`, `Titanium`), and position/rotation/scale transforms with working `Ctrl+Z` / `Ctrl+Y` and timeline scrubbing.
