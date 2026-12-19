#pragma once

#include <QIcon>
#include <QString>

namespace ncad::ribbon_icons {

// Crisp HiDPI CAD ribbon icons (28x28 logical) rendered via QPainter in a
// Fusion-inspired dark palette (cool silver, accent blue, green, amber).
// Zero external asset or Qt::Svg dependencies.
QIcon iconFor(const QString &key);

} // namespace ncad::ribbon_icons
