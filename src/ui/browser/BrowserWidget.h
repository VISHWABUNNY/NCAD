#pragma once

#include "core/Types.h"

#include <QSet>
#include <QStringList>
#include <QWidget>
#include <QHash>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class BrowserWidget;
}
QT_END_NAMESPACE

namespace ncad {

// Floating Fusion-style Browser overlay backed by BrowserWidget.ui.
// Each tree node renders as a snug dark pill directly over the viewport grid,
// with expand chevrons, eye visibility toggles, and an active component radio.
class BrowserWidget final : public QWidget {
    Q_OBJECT
public:
    explicit BrowserWidget(QWidget *parent = nullptr);
    ~BrowserWidget() override;

    void setAvailableHeight(int height);
    void setDocumentName(const QString &name, const QString &units);
    void setBodies(const QStringList &bodyNames, const QString &selectedBody);
    void setBodyVisibilities(const QHash<QString, bool> &visibilities);
    void setSelectedBody(const QString &bodyName);
    void setPlaneVisibility(const PlaneVisibility &planes);

signals:
    void hideRequested();
    void bodySelected(const QString &bodyName);
    void bodyVisibilityToggled(const QString &bodyName, bool visible);
    void allBodiesVisibilityToggled(bool visible);
    void viewPresetRequested(ncad::ViewPreset preset);
    void planeVisibilityToggled(const QString &planeName);
    void originFolderVisibilityToggled(bool visible);
    void contextMenuRequested(ncad::ContextTarget target, const QString &entityName, const QPoint &globalPos);
    void statusHint(const QString &message);

private:
    void toggleMinimized();
    void toggleExpanded(const QString &nodeId);
    void rebuildRows();
    void refreshPreferredSize();

    std::unique_ptr<Ui::BrowserWidget> ui;
    QString m_documentName = QStringLiteral("Drive Assembly v3");
    QString m_units = QStringLiteral("mm");
    QStringList m_bodyNames;
    QHash<QString, bool> m_bodyVisibilities;
    QString m_selectedBody;
    PlaneVisibility m_planes;

    bool m_minimized = false;
    bool m_rootVisible = true;
    bool m_canvasesVisible = false;
    bool m_sketchesVisible = false;
    bool m_componentVisible = true;
    QSet<QString> m_expandedNodes;
};

} // namespace ncad
