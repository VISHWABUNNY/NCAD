#pragma once

#include <QColor>
#include <QIcon>

namespace ncad::bottom_icons {

// Transport icons (Timeline bar)
QIcon stepFirst(const QColor &color = QColor(0xb8, 0xbe, 0xca));
QIcon stepPrev(const QColor &color = QColor(0xb8, 0xbe, 0xca));
QIcon play(const QColor &color = QColor(0xc8, 0xce, 0xda));
QIcon pause(const QColor &color = QColor(0xe6, 0xea, 0xf2));
QIcon stepNext(const QColor &color = QColor(0xb8, 0xbe, 0xca));
QIcon stepLast(const QColor &color = QColor(0xb8, 0xbe, 0xca));
QIcon gear(const QColor &color = QColor(0xc4, 0xca, 0xd4));
QIcon plus(const QColor &color = QColor(0xb8, 0xbe, 0xca));

// Floating Viewport Navigation Bar icons
QIcon orbit();
QIcon lookAt();
QIcon pan();
QIcon zoom();
QIcon zoomWindow();
QIcon displaySettings();
QIcon gridSnaps();
QIcon viewports();

} // namespace ncad::bottom_icons
