#include "ui/icons/RibbonIcons.h"
#include "ui/icons/UiIcons.h"

namespace ncad::ribbon_icons {
QIcon iconFor(const QString &key)
{
    const QIcon icon = ui_icons::iconFor(QStringLiteral("ribbon_") + key);
    return icon.isNull() ? ui_icons::iconFor(QStringLiteral("ribbon_generic_tool")) : icon;
}
} // namespace ncad::ribbon_icons
