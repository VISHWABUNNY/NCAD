#include "ui/icons/UiIcons.h"
#include "ui_UiIconCatalog.h"
#include <QAction>
#include <QHash>
#include <QWidget>

namespace ncad::ui_icons {
QIcon iconFor(const QString &key)
{
    static const QHash<QString, QIcon> icons = [] {
        QWidget form;
        Ui::UiIconCatalog ui;
        ui.setupUi(&form);
        QHash<QString, QIcon> result;
        for (const QAction *action : form.findChildren<QAction *>()) {
            if (action->objectName().startsWith(QStringLiteral("icon_")))
                result.insert(action->objectName().mid(5), action->icon());
        }
        return result;
    }();
    return icons.value(key);
}
} // namespace ncad::ui_icons
