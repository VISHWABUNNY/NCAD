cmake_minimum_required(VERSION 3.19)
project(NCAD LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets OpenGLWidgets)
# OCCT 7.8/7.9 development SDK, built for the same compiler/architecture as Qt.
find_package(VTK CONFIG QUIET)
find_package(OpenCASCADE REQUIRED CONFIG COMPONENTS
    FoundationClasses ModelingData ModelingAlgorithms Visualization ApplicationFramework DataExchange)
if("${OpenCASCADE_MAJOR_VERSION}.${OpenCASCADE_MINOR_VERSION}" VERSION_LESS "7.8")
    message(FATAL_ERROR "NCAD requires OpenCascade 7.8 or newer.")
endif()

qt_standard_project_setup()

qt_add_executable(NCAD
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    src/core/Types.h
    src/core/DesignTypePolicy.h
    src/core/DesignTypePolicy.cpp
    src/interfaces/IBackendServices.h

    src/services/StubBackendServices.h
    src/services/StubBackendServices.cpp
    src/services/LocalHeaderService.h
    src/services/LocalHeaderService.cpp
    src/backend/occt/CadExchange.h
    src/backend/occt/CadExchange.cpp
    src/backend/occt/OcctBackend.h
    src/backend/occt/OcctBackend.cpp

    src/ui/SplashScreen.h
    src/ui/SplashScreen.cpp
    src/ui/SplashScreen.ui
    src/ui/home/HomeDashboardWidget.h
    src/ui/home/HomeDashboardWidget.cpp
    src/ui/home/HomeDashboardWidget.ui
    src/ui/home/HomeBannerWidget.h
    src/ui/home/NewDesignDialog.h
    src/ui/home/NewDesignDialog.cpp
    src/ui/home/NewDesignDialog.ui
    src/ui/ViewportCanvasWidget.h
    src/ui/ThemePalette.h
    src/ui/ViewportCanvasWidget.cpp
    src/ui/ViewportGlState.h
    src/ui/ViewportGlState.cpp

    src/ui/icons/TopBarIcons.h
    src/ui/icons/TopBarIcons.cpp
    resources/menu_icons.qrc
    resources/ui_art.qrc
    src/ui/icons/UiIconCatalog.ui
    src/ui/icons/UiIcons.h
    src/ui/icons/UiIcons.cpp
    src/ui/icons/MenuIcons.h
    src/ui/icons/MenuIcons.cpp
    src/ui/icons/MenuIconCatalog.ui
    src/ui/icons/RibbonIcons.h
    src/ui/icons/RibbonIcons.cpp
    src/ui/icons/BrowserIcons.h
    src/ui/icons/BrowserIcons.cpp
    src/ui/icons/BottomBarIcons.h
    src/ui/icons/BottomBarIcons.cpp

    src/ui/topbar/DocumentTabBar.h
    src/ui/topbar/DocumentTabBar.cpp
    src/ui/topbar/DocumentTabBar.ui
    src/ui/topbar/DocumentTabItem.ui
    src/ui/topbar/TopBarWidget.h
    src/ui/topbar/TopBarWidget.cpp
    src/ui/topbar/TopBarWidget.ui

    src/ui/ribbon/Section3Catalog.h
    src/ui/ribbon/Section3Catalog.cpp
    src/ui/ribbon/RibbonCatalog.h
    src/ui/ribbon/RibbonCatalog.cpp
    src/ui/ribbon/RibbonWidget.h
    src/ui/ribbon/RibbonWidget.cpp
    src/ui/ribbon/RibbonWidget.ui
    src/ui/ribbon/RibbonCustomizeMenu.ui
    src/ui/ribbon/RibbonGroupWidget.ui
    src/ui/ribbon/RibbonToolButton.ui
    src/ui/ribbon/RibbonSeparator.ui

    src/ui/browser/BrowserWidget.h
    src/ui/browser/BrowserWidget.cpp
    src/ui/browser/BrowserWidget.ui
    src/ui/browser/BrowserRowWidget.ui

    src/ui/palette/FloatingPalette.h
    src/ui/palette/FloatingPalette.cpp
    src/ui/palette/FloatingPalette.ui
    src/ui/palette/PaletteFooterButton.ui
    src/ui/palette/CommandPalettePopup.h
    src/ui/palette/CommandPalettePopup.cpp
    src/ui/palette/SketchPaletteWidget.ui
    src/ui/palette/CommandPopupWidget.ui
    src/ui/palette/CommandFieldChoiceRow.ui
    src/ui/palette/CommandFieldCheckRow.ui
    src/ui/palette/CommandFieldTextRow.ui
    src/ui/palette/PreferencesPopupWidget.ui
    src/ui/palette/CommandSearchPopupWidget.ui

    src/ui/dialogs/AboutDialog.ui
    src/ui/dialogs/HeaderSettingsDialog.ui
    src/ui/dialogs/HeaderCommandDialog.ui
    src/ui/dialogs/HeaderTextDialog.ui
    src/ui/dialogs/LocalBackupDialog.ui

    src/ui/properties/PropertiesWidget.h
    src/ui/properties/PropertiesWidget.cpp
    src/ui/properties/PropertiesWidget.ui

    src/ui/bottombar/TimelineTrackWidget.h
    src/ui/bottombar/TimelineTrackWidget.cpp
    src/ui/bottombar/TimelineWidget.h
    src/ui/bottombar/TimelineWidget.cpp
    src/ui/bottombar/TimelineWidget.ui
    src/ui/bottombar/ViewportNavBar.h
    src/ui/bottombar/ViewportNavBar.cpp
    src/ui/bottombar/ViewportNavBar.ui
    src/ui/bottombar/CommentsBarWidget.h
    src/ui/bottombar/CommentsBarWidget.cpp
    src/ui/bottombar/CommentsBarWidget.ui

    src/ui/contextmenu/ContextMenuCatalog.h
    src/ui/contextmenu/ContextMenuCatalog.cpp
    src/ui/contextmenu/ContextMenuFactory.h
    src/ui/contextmenu/ContextMenuFactory.cpp
    src/ui/contextmenu/ViewportContextMenu.ui
    src/ui/contextmenu/ViewportQuickActions.ui

    src/controllers/HeaderController.h
    src/controllers/HeaderController.cpp
    src/controllers/RibbonController.h
    src/controllers/RibbonController.cpp
    src/controllers/BrowserController.h
    src/controllers/BrowserController.cpp
    src/controllers/PropertiesController.h
    src/controllers/PropertiesController.cpp
    src/controllers/ViewportController.h
    src/controllers/ViewportController.cpp
    src/controllers/TimelineController.h
    src/controllers/TimelineController.cpp
)

qt_add_resources(NCAD "brand_assets"
    PREFIX "/brand"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources"
    FILES
        resources/ncad_logo.png
        resources/ncad_splash.jpg
        resources/ncad_icon.png
        resources/chevron_down.png
        resources/chevron_up.png
        resources/checkbox_check.png
)

set_target_properties(NCAD PROPERTIES
    AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR};${CMAKE_CURRENT_SOURCE_DIR}/src/ui;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/topbar;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/home;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/ribbon;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/icons;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/browser;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/palette;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/properties;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/bottombar;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/dialogs;${CMAKE_CURRENT_SOURCE_DIR}/src/ui/contextmenu"
)

target_include_directories(NCAD
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${OpenCASCADE_INCLUDE_DIR}
)

target_link_libraries(NCAD PRIVATE
    Qt::Core
    Qt::Widgets
    Qt::OpenGLWidgets

    # OCCT Foundation
    ${OpenCASCADE_FoundationClasses_LIBRARIES}

    # OCCT Modeling
    ${OpenCASCADE_ModelingData_LIBRARIES}
    ${OpenCASCADE_ModelingAlgorithms_LIBRARIES}

    # Desktop OpenGL visualization only
    TKService
    TKV3d
    TKOpenGl

    # OCCT Application
    ${OpenCASCADE_ApplicationFramework_LIBRARIES}

    # OCCT Data Exchange
    ${OpenCASCADE_DataExchange_LIBRARIES}
)

if(WIN32)
    target_link_libraries(NCAD PRIVATE opengl32)
endif()

install(TARGETS NCAD
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET NCAD
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

# Native translator and project-format smoke tests; no graphics context required.
# include(CTest)
# if(BUILD_TESTING)
#     qt_add_executable(NCAD_CadTests
#         src/core/Types.h
#         src/interfaces/IBackendServices.h
#         src/services/StubBackendServices.h
#         src/services/StubBackendServices.cpp
#         src/backend/occt/CadExchange.h
#         src/backend/occt/CadExchange.cpp
#         src/backend/occt/OcctBackend.h
#         src/backend/occt/OcctBackend.cpp
#     )
#     target_include_directories(NCAD_CadTests PRIVATE
#         ${CMAKE_CURRENT_SOURCE_DIR}/src ${OpenCASCADE_INCLUDE_DIR})
#     target_link_directories(NCAD_CadTests PRIVATE ${OpenCASCADE_LIBRARY_DIR})
#     target_link_libraries(NCAD_CadTests PRIVATE Qt::Core
#         ${OpenCASCADE_FoundationClasses_LIBRARIES}
#         ${OpenCASCADE_ModelingData_LIBRARIES}
#         ${OpenCASCADE_ModelingAlgorithms_LIBRARIES}
#         ${OpenCASCADE_Visualization_LIBRARIES}
#         ${OpenCASCADE_ApplicationFramework_LIBRARIES}
#         ${OpenCASCADE_DataExchange_LIBRARIES})
#     add_test(NAME NCAD_CadRoundTrip COMMAND NCAD_CadTests)
# endif()

# Optional, real OCCT round-trip and local header service test (no viewport required).
option(NCAD_BUILD_HEADER_TESTS "Build local top-bar and CAD operation tests" OFF)
if(NCAD_BUILD_HEADER_TESTS)
    enable_testing()
    qt_add_executable(NCAD_HeaderTests
        tests/topbar_foundation.cpp
        src/core/Types.h
        src/core/DesignTypePolicy.h
        src/core/DesignTypePolicy.cpp
        src/interfaces/IBackendServices.h
        src/services/StubBackendServices.h
        src/services/StubBackendServices.cpp
        src/services/LocalHeaderService.h
        src/services/LocalHeaderService.cpp
        src/backend/occt/CadExchange.h
        src/backend/occt/CadExchange.cpp
        src/backend/occt/OcctBackend.h
        src/backend/occt/OcctBackend.cpp
    )
    target_include_directories(NCAD_HeaderTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${OpenCASCADE_INCLUDE_DIR})
    target_link_directories(NCAD_HeaderTests PRIVATE ${OpenCASCADE_LIBRARY_DIR})
    target_link_libraries(NCAD_HeaderTests PRIVATE Qt::Core
        ${OpenCASCADE_FoundationClasses_LIBRARIES}
        ${OpenCASCADE_ModelingData_LIBRARIES}
        ${OpenCASCADE_ModelingAlgorithms_LIBRARIES}
        ${OpenCASCADE_ApplicationFramework_LIBRARIES}
        ${OpenCASCADE_DataExchange_LIBRARIES})
    add_test(NAME NCAD_HeaderFoundation COMMAND NCAD_HeaderTests)
endif()
