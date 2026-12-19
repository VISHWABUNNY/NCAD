#pragma once

#include <QColor>
#include <QIcon>

namespace ncad::icons {

// Lightweight HiDPI monochrome vector icons drawn via QPainter so the top bar
// stays razor-sharp at any display scaling with zero external icon dependencies.
QIcon home(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon dataPanel(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon fileMenu(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon save(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon undo(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon redo(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon plus(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon close(const QColor &color = QColor(0x9a, 0x9a, 0xa2));
QIcon lock(const QColor &color = QColor(0x8e, 0x8e, 0x96));
QIcon chevronDown(const QColor &color = QColor(0x96, 0x96, 0xa0));
QIcon syncStatus();
QIcon extensions(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon plugins(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon jobClock(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon bell(const QColor &color = QColor(0xc8, 0xc8, 0xd0));
QIcon helpCircle(const QColor &color = QColor(0xc8, 0xc8, 0xd0));

} // namespace ncad::icons
