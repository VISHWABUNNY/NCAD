#pragma once

#include <QIcon>
#include <QString>

namespace ncad::ribbon_icons {

// Resource-backed pinned ribbon artwork from UiIconCatalog.ui.
QIcon iconFor(const QString &key);

} // namespace ncad::ribbon_icons
