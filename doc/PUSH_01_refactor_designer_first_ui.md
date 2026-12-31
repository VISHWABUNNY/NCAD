# Push 1 — Designer-First UI & Icon Catalog Foundation

- **Remote Branch / Ref**: `origin/refactor/designer-first-ui`
- **Commit Range**: `f2ae4ab` → `1d0663a` (6 commits: `f2ae4ab`, `fd406b7`, `131076f`, `ebaf6aa`, `1416719`, `1d0663a`)
- **Date**: 2026-12-20

---

## 1. What Was Done

1. **Initial NCAD Application Shell (`f2ae4ab`, `fd406b7`)**:
   - Set up the C++20 / Qt 6 (`Core`, `Widgets`) CMake build in [CMakeLists.txt](file:///c:/Users/HP/Desktop/NCAD/CMakeLists.txt), [main.cpp](file:///c:/Users/HP/Desktop/NCAD/main.cpp), and [mainwindow.ui](file:///c:/Users/HP/Desktop/NCAD/mainwindow.ui).
   - Introduced shared core types ([Types.h](file:///c:/Users/HP/Desktop/NCAD/src/core/Types.h)), service interfaces ([IBackendServices.h](file:///c:/Users/HP/Desktop/NCAD/src/interfaces/IBackendServices.h)), and initial in-memory stubs ([StubBackendServices.h](file:///c:/Users/HP/Desktop/NCAD/src/services/StubBackendServices.h), [StubBackendServices.cpp](file:///c:/Users/HP/Desktop/NCAD/src/services/StubBackendServices.cpp)).
   - Established the MVC-style controller layer (`HeaderController`, `RibbonController`, `BrowserController`, `PropertiesController`, `ViewportController`, `TimelineController`) and floating HUD widgets (`SplashScreen`, `TopBarWidget`, `DocumentTabBar`, `RibbonWidget`, `BrowserWidget`, `PropertiesWidget`, `FloatingPalette`, `CommandPalettePopup`, `TimelineWidget`, `ViewportNavBar`, `CommentsBarWidget`).
2. **Home Dashboard & New Design Dialog (`131076f`, `ebaf6aa`)**:
   - Added [HomeDashboardWidget](file:///c:/Users/HP/Desktop/NCAD/src/ui/home/HomeDashboardWidget.h) and [NewDesignDialog](file:///c:/Users/HP/Desktop/NCAD/src/ui/home/NewDesignDialog.h) for creating and resuming designs.
   - Refactored `mainwindow.ui` to use a `QStackedWidget` (`contentPages`) separating the Home dashboard from the 3D Workspace, while keeping `TopBarWidget` persistent across both views.
3. **Menu Icons, UI Art & Designer-First Forms (`1416719`, `1d0663a`)**:
   - Added [resources/menu_icons.qrc](file:///c:/Users/HP/Desktop/NCAD/resources/menu_icons.qrc) and [resources/ui_art.qrc](file:///c:/Users/HP/Desktop/NCAD/resources/ui_art.qrc) containing PNG artwork for top bar, ribbon, browser, bottom bar, and design cards.
   - Replaced imperative/QPainter UI definitions with Qt Designer `.ui` catalogs: [MenuIconCatalog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/icons/MenuIconCatalog.ui), [UiIconCatalog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/icons/UiIconCatalog.ui), [RibbonCustomizeMenu.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/ribbon/RibbonCustomizeMenu.ui), [HomeDashboardWidget.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/home/HomeDashboardWidget.ui), and [NewDesignDialog.ui](file:///c:/Users/HP/Desktop/NCAD/src/ui/home/NewDesignDialog.ui).
   - Wired [MenuIcons](file:///c:/Users/HP/Desktop/NCAD/src/ui/icons/MenuIcons.h) and [UiIcons](file:///c:/Users/HP/Desktop/NCAD/src/ui/icons/UiIcons.h) to resolve icons directly from the Designer catalog forms.

---

## 2. How It Was Done

- **Decoupled Shell Architecture**: [MainWindow](file:///c:/Users/HP/Desktop/NCAD/mainwindow.h) holds no geometry or file-management logic; it wires Qt signals between Designer widgets and single-responsibility controllers backed by `BackendServices`.
- **Designer-First UI & Resource Resolution**:
  - Icons and menu actions are declared in `.ui` files (`UiIconCatalog.ui`, `MenuIconCatalog.ui`) rather than hardcoded pixel drawing, so `uic` generates typed C++ structs and QRC embeds assets cleanly via `CMAKE_AUTORCC`.
  - [Section3Catalog](file:///c:/Users/HP/Desktop/NCAD/src/ui/ribbon/Section3Catalog.h) and [RibbonCatalog](file:///c:/Users/HP/Desktop/NCAD/src/ui/ribbon/RibbonCatalog.h) build the Design Workspace ribbon tabs, groups, and nested submenus from the Section 3 command hierarchy ([NEE_CAD_Section_3_Complete_Toolbar_Mind_Map.md](file:///c:/Users/HP/Desktop/NCAD/doc/NEE_CAD_Section_3_Complete_Toolbar_Mind_Map.md)).
- **Home vs. Workspace Routing**: `HeaderController::setHomeActive(bool)` tracks whether `contentPages` displays `homeDashboard` or `workspacePage`, synchronizing the window title and top-bar state independently of open document tabs.

---

## 3. Working Functionality

- **Splash & Startup**: Displays `SplashScreen` with progress steps before maximizing `MainWindow` onto the Home dashboard.
- **Home Dashboard**: Searchable/filterable recent-documents list and grid (`All`, `Current`, `Unsaved`), quick-launch cards, and double-click navigation into the active design workspace.
- **New Design Creation**: Modal `NewDesignDialog` letting users choose design type and unit system (`mm`, `cm`, `m`, `in`), opening a new document tab and switching into the workspace.
- **Interactive UI Shell**: Persistent top bar with document tabs, collapsible left `BrowserWidget`, right-side floating `PropertiesWidget` & `CommandPalettePopup` (with dynamic schema fields from `Section3Catalog`), auto-hiding bottom `TimelineWidget`, and floating `ViewportNavBar` backed by stub services.
