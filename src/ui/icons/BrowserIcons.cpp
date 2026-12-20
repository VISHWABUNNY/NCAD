#include "ui/icons/BrowserIcons.h"
#include "ui/icons/UiIcons.h"

namespace ncad::browser_icons {
QIcon doubleChevronLeft() { return ui_icons::iconFor(QStringLiteral("browser_doubleChevronLeft")); }
QIcon doubleChevronRight() { return ui_icons::iconFor(QStringLiteral("browser_doubleChevronRight")); }
QIcon minus() { return ui_icons::iconFor(QStringLiteral("browser_minus")); }
QIcon plus() { return ui_icons::iconFor(QStringLiteral("browser_plus")); }
QIcon chevronRight() { return ui_icons::iconFor(QStringLiteral("browser_chevronRight")); }
QIcon chevronDown() { return ui_icons::iconFor(QStringLiteral("browser_chevronDown")); }
QIcon eyeOpen() { return ui_icons::iconFor(QStringLiteral("browser_eyeOpen")); }
QIcon eyeClosed() { return ui_icons::iconFor(QStringLiteral("browser_eyeClosed")); }
QIcon component() { return ui_icons::iconFor(QStringLiteral("browser_component")); }
QIcon gear() { return ui_icons::iconFor(QStringLiteral("browser_gear")); }
QIcon folder() { return ui_icons::iconFor(QStringLiteral("browser_folder")); }
QIcon activeRadio() { return ui_icons::iconFor(QStringLiteral("browser_activeRadio")); }
QIcon bodyCube() { return ui_icons::iconFor(QStringLiteral("browser_bodyCube")); }
QIcon plane() { return ui_icons::iconFor(QStringLiteral("browser_plane")); }
QIcon view() { return ui_icons::iconFor(QStringLiteral("browser_view")); }
} // namespace ncad::browser_icons
