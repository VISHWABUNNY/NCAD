#pragma once

#include <QIcon>
#include <QString>

namespace ncad::menu_icons {

// Icon resources and action names are authored in MenuIconCatalog.ui.
QIcon iconFor(const QString &key);
QString keyForLabel(const QString &label, const QString &fallback = QStringLiteral("generic_tool"));

} // namespace ncad::menu_icons
