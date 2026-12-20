#include "ui/icons/BottomBarIcons.h"
#include "ui/icons/UiIcons.h"

namespace ncad::bottom_icons {
QIcon stepFirst() { return ui_icons::iconFor(QStringLiteral("bottom_stepFirst")); }
QIcon stepPrev() { return ui_icons::iconFor(QStringLiteral("bottom_stepPrev")); }
QIcon play() { return ui_icons::iconFor(QStringLiteral("bottom_play")); }
QIcon pause() { return ui_icons::iconFor(QStringLiteral("bottom_pause")); }
QIcon stepNext() { return ui_icons::iconFor(QStringLiteral("bottom_stepNext")); }
QIcon stepLast() { return ui_icons::iconFor(QStringLiteral("bottom_stepLast")); }
QIcon gear() { return ui_icons::iconFor(QStringLiteral("bottom_gear")); }
QIcon plus() { return ui_icons::iconFor(QStringLiteral("bottom_plus")); }
QIcon orbit() { return ui_icons::iconFor(QStringLiteral("bottom_orbit")); }
QIcon lookAt() { return ui_icons::iconFor(QStringLiteral("bottom_lookAt")); }
QIcon pan() { return ui_icons::iconFor(QStringLiteral("bottom_pan")); }
QIcon zoom() { return ui_icons::iconFor(QStringLiteral("bottom_zoom")); }
QIcon zoomWindow() { return ui_icons::iconFor(QStringLiteral("bottom_zoomWindow")); }
QIcon displaySettings() { return ui_icons::iconFor(QStringLiteral("bottom_displaySettings")); }
QIcon gridSnaps() { return ui_icons::iconFor(QStringLiteral("bottom_gridSnaps")); }
QIcon viewports() { return ui_icons::iconFor(QStringLiteral("bottom_viewports")); }
} // namespace ncad::bottom_icons
