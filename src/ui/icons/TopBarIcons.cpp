#include "ui/icons/TopBarIcons.h"
#include "ui/icons/UiIcons.h"

namespace ncad::icons {
QIcon home() { return ui_icons::iconFor(QStringLiteral("top_home")); }
QIcon dataPanel() { return ui_icons::iconFor(QStringLiteral("top_dataPanel")); }
QIcon fileMenu() { return ui_icons::iconFor(QStringLiteral("top_fileMenu")); }
QIcon save() { return ui_icons::iconFor(QStringLiteral("top_save")); }
QIcon undo() { return ui_icons::iconFor(QStringLiteral("top_undo")); }
QIcon redo() { return ui_icons::iconFor(QStringLiteral("top_redo")); }
QIcon plus() { return ui_icons::iconFor(QStringLiteral("top_plus")); }
QIcon close(bool active) { return ui_icons::iconFor(active ? QStringLiteral("top_close_active") : QStringLiteral("top_close_inactive")); }
QIcon lock(bool active) { return ui_icons::iconFor(active ? QStringLiteral("top_lock_active") : QStringLiteral("top_lock_inactive")); }
QIcon chevronDown() { return ui_icons::iconFor(QStringLiteral("top_chevronDown")); }
QIcon syncStatus() { return ui_icons::iconFor(QStringLiteral("top_syncStatus")); }
QIcon extensions() { return ui_icons::iconFor(QStringLiteral("top_extensions")); }
QIcon plugins() { return ui_icons::iconFor(QStringLiteral("top_plugins")); }
QIcon jobClock() { return ui_icons::iconFor(QStringLiteral("top_jobClock")); }
QIcon bell() { return ui_icons::iconFor(QStringLiteral("top_bell")); }
QIcon helpCircle() { return ui_icons::iconFor(QStringLiteral("top_helpCircle")); }
} // namespace ncad::icons
