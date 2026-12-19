#pragma once

#include "ui/palette/FloatingPalette.h"

#include <QStringList>

namespace ncad {

// Floating Fusion-style command popups backed by FloatingPalette.ui and
// Qt Designer body forms (SketchPaletteWidget.ui, CommandPopupWidget.ui,
// PreferencesPopupWidget.ui, CommandSearchPopupWidget.ui) implementing the
// standard Section 3.16 command dialog hierarchy.
class CommandPalettePopup final : public FloatingPalette {
    Q_OBJECT
public:
    static CommandPalettePopup *createSketchPalette(QWidget *parent = nullptr);
    static CommandPalettePopup *createCommandPopup(const QString &commandIdOrLabel, QWidget *parent = nullptr);
    static CommandPalettePopup *createPreferencesPalette(QWidget *parent = nullptr);
    static CommandPalettePopup *createCommandSearchPalette(const QStringList &commands, QWidget *parent = nullptr);

signals:
    void actionAccepted(const QString &summary);
    void actionCancelled();
    void commandSelected(const QString &commandName);

private:
    explicit CommandPalettePopup(const QString &title, int fixedWidth, QWidget *parent = nullptr);
};

} // namespace ncad
