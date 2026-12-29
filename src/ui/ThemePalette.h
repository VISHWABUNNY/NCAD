#pragma once

#include <QColor>
#include <QPalette>
#include <QtGlobal>
#include <initializer_list>

namespace ncad::theme {

// The only base colors. All muted tones are derived from these two endpoints.
inline QColor background() { return QColor(2, 3, 0); }
inline QColor foreground(int alpha = 255) { return QColor(210, 208, 209, alpha); }

inline QColor tone(double amount)
{
    const QColor dark = background();
    const QColor light = foreground();
    return QColor::fromRgbF(dark.redF() + (light.redF() - dark.redF()) * amount,
                            dark.greenF() + (light.greenF() - dark.greenF()) * amount,
                            dark.blueF() + (light.blueF() - dark.blueF()) * amount);
}

// Fallback for Qt controls and dialogs without an explicit Designer stylesheet.
inline QPalette applicationPalette()
{
    QPalette palette;
    for (const auto role : {QPalette::Window, QPalette::Base, QPalette::Button,
                            QPalette::ToolTipBase, QPalette::Shadow})
        palette.setColor(role, background());
    for (const auto role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText,
                            QPalette::ToolTipText, QPalette::BrightText, QPalette::Link,
                            QPalette::LinkVisited})
        palette.setColor(role, foreground());
    palette.setColor(QPalette::AlternateBase, tone(0.05));
    palette.setColor(QPalette::Light, tone(0.50));
    palette.setColor(QPalette::Midlight, tone(0.35));
    palette.setColor(QPalette::Mid, tone(0.20));
    palette.setColor(QPalette::Dark, tone(0.10));
    palette.setColor(QPalette::Highlight, tone(0.28));
    palette.setColor(QPalette::HighlightedText, foreground());
    palette.setColor(QPalette::PlaceholderText, tone(0.65));
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
    palette.setColor(QPalette::Accent, foreground());
#endif
    for (const auto role : {QPalette::WindowText, QPalette::Text, QPalette::ButtonText,
                            QPalette::ToolTipText, QPalette::PlaceholderText})
        palette.setColor(QPalette::Disabled, role, tone(0.42));
    return palette;
}

} // namespace ncad::theme
