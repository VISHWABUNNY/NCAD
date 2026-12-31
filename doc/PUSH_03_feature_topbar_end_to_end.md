# Push 3 — Monochrome Theme, End-to-End Top Bar & Composited Viewport Rendering

- **Remote Branch / Ref**: `origin/feature/topbar-end-to-end`
- **Commit**: `f97a41c` (`Implement monochrome theme, end-to-end top bar, and composited viewport rendering`)
- **Date**: 2026-12-29

---

## 1. What Was Done

1. **Strict Two-Color Monochrome Theme (`ThemePalette.h` + 36 Designer `.ui` Forms)**:
   - Added [ThemePalette.h](file:///c:/Users/HP/Desktop/NCAD/src/ui/ThemePalette.h) defining `#020300` (`RGB 2, 3, 0`) background, `#D2D0D1` (`RGB 210, 208, 209`) foreground, interpolated `tone(amount)` helpers, and `applicationPalette()`.
   - Updated [main.cpp](file:///c:/Users/HP/Desktop/NCAD/main.cpp) to enforce `Qt::AA_DontUseNativeDialogs`, `Fusion` style, and `applicationPalette()`, and updated all 36 `.ui` forms, [SplashScreen.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/SplashScreen.ui), brand assets, and OCCT viewer colors (`viewportTone(...)`) to use the same monochrome palette.
   - Documented in [docs/monochrome-theme.md](file:///c:/Users/HP/Desktop/NCAD/docs/monochrome-theme.md) and verified by [tests/validate_theme.py](file:///c:/Users/HP/Desktop/NCAD/tests/validate_theme.py).
2. **End-to-End Local Top Bar Foundation**:
   - Added [LocalHeaderService.h](file:///c:/Users/HP/Desktop/NCAD/src/services/LocalHeaderService.h) and [LocalHeaderService.cpp](file:///c:/Users/HP/Desktop/NCAD/src/services/LocalHeaderService.cpp) (`QSettings`-backed preferences, recent files, operation activity log, notifications, and immutable local `.ncad` batch backups with `manifest.json`).
   - Added Designer dialogs: [HeaderSettingsDialog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/dialogs/HeaderSettingsDialog.ui), [HeaderCommandDialog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/dialogs/HeaderCommandDialog.ui), [HeaderTextDialog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/dialogs/HeaderTextDialog.ui), and [LocalBackupDialog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/dialogs/LocalBackupDialog.ui).
   - Upgraded [HeaderController](file:///c:/Users/HP/Desktop/NCAD/src/controllers/HeaderController.cpp), [TopBarWidget](file:///c:/Users/HP/Desktop/NCAD/src/ui/topbar/TopBarWidget.cpp), [DocumentTabBar](file:///c:/Users/HP/Desktop/NCAD/src/ui/topbar/DocumentTabBar.cpp), and [OcctBackend](file:///c:/Users/HP/Desktop/NCAD/src/backend/occt/OcctBackend.cpp) with dirty-revision tracking (`savedRevision`), unsaved-changes close prompts (`Save` / `Discard` / `Cancel`), multi-step Undo/Redo dropdown history, `Recompute`, `Command Search` (`Ctrl+K`), `Keyboard Shortcuts`, and `Cancel Active Command`.
   - Documented in [docs/TOPBAR_FOUNDATION.md](file:///c:/Users/HP/Desktop/NCAD/docs/TOPBAR_FOUNDATION.md) and tested via [tests/topbar_foundation.cpp](file:///c:/Users/HP/Desktop/NCAD/tests/topbar_foundation.cpp) (`NCAD_BUILD_HEADER_TESTS=ON`) and [tests/validate_topbar_foundation.py](file:///c:/Users/HP/Desktop/NCAD/tests/validate_topbar_foundation.py).
3. **Composited OCCT Viewport Rendering Fix**:
   - Converted [ViewportCanvasWidget](file:///c:/Users/HP/Desktop/NCAD/src/ui/ViewportCanvasWidget.h) from a native child window (`WA_NativeWindow` / `WA_PaintOnScreen`) to a composited `QOpenGLWidget` (`Qt::OpenGLWidgets`).
   - Added [ViewportGlState.h](file:///c:/Users/HP/Desktop/NCAD/src/ui/ViewportGlState.h) and [ViewportGlState.cpp](file:///c:/Users/HP/Desktop/NCAD/src/ui/ViewportGlState.cpp) plus `QtViewportTarget` (`OpenGl_FrameBuffer` wrapper) to share the OpenGL context safely between Qt and OCCT.
   - Verified by [tests/validate_viewport_composition.py](file:///c:/Users/HP/Desktop/NCAD/tests/validate_viewport_composition.py).

---

## 2. How It Was Done

- **Composited OpenGL Sharing**:
  - `OpenGl_GraphicDriver` is initialized with `buffersNoSwap = true`, `buffersOpaqueAlpha = true`, and `useSystemBuffer = false`; `v.view->SetImmediateUpdate(false)` prevents OCCT from painting outside Qt's render cycle.
  - Inside `ViewportCanvasWidget::paintGL()`, `viewport_gl::bindTarget()` binds Qt's `defaultFramebufferObject()`, `QtViewportTarget::InitWrapper(v.gl)` wraps it on every frame (adapting to resize/DPI changes), `viewport_gl::prepareState()` resets Qt GL state, OCCT renders via `v.controller.FlushViewEvents(...)`, and `viewport_gl::restoreState()` restores GL pack/unpack alignment before Qt composites sibling overlays (`BrowserWidget`, `PropertiesWidget`, `TimelineWidget`, `ViewportNavBar`, `CommentsBarWidget`).
  - Context menus from viewport right-clicks are queued via `QTimer::singleShot(0, ...)` in `finishPendingInput()` so a nested `QMenu` event loop never runs inside `paintGL()`.
- **Revision-Based Dirty Tracking & Backups**:
  - `OcctDocumentService` increments `scene.revision` on mutations and compares against `savedRevision` so undoing back to the saved state clears the `*` dirty indicator automatically.
  - `LocalHeaderService::backupAll()` writes timestamped batch folders with `.ncad` snapshots and `manifest.json` without mutating open tabs, file paths, or dirty markers.

---

## 3. Working Functionality

- **Top Bar End-to-End**: Full File menu (`New`, `Open`, `Open Recent`, `Import`, `Save`, `Save As`, `Export`, `Recompute`, `Close`), overflowing tab strip with dirty indicators and close confirmation, multi-step Undo/Redo menus, local profile & preferences persistence, job/activity history, notifications drawer, and local backup/restore.
- **Flicker-Free Overlay Composition**: Floating Qt overlays (`Browser`, `Properties`, `CommandPalettePopup`, `Timeline`, `ViewportNavBar`, `CommentsBar`) render cleanly on top of the live OCCT 3D canvas without z-order clipping or stale-pixel artifacts on Windows.
- **Unified Monochrome Visuals**: Every dialog, ribbon, menu, file dialog, ViewCube, grid, and viewport highlight follows the `#020300` / `#D2D0D1` palette.
