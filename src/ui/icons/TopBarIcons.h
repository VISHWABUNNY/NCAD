#pragma once
#include <QIcon>

namespace ncad::icons {

// Resource-backed accessors; static artwork and modes are declared in UiIconCatalog.ui.
QIcon home();
QIcon dataPanel();
QIcon fileMenu();
QIcon save();
QIcon undo();
QIcon redo();
QIcon plus();
QIcon close(bool active);
QIcon lock(bool active);
QIcon chevronDown();
QIcon syncStatus();
QIcon extensions();
QIcon plugins();
QIcon jobClock();
QIcon bell();
QIcon helpCircle();

} // namespace ncad::icons
