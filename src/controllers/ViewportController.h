#pragma once

#include "core/Types.h"
#include "ui/contextmenu/ContextMenuCatalog.h"

#include <QObject>

class QLabel;
class QPushButton;
class QTimer;

namespace Ui {
class NCAD;
}

namespace ncad {

class CommandPalettePopup;
class CommentsBarWidget;
class ICommandService;
class IDocumentService;
class ISceneService;
class IViewportService;
class PropertiesWidget;
class ViewportCanvasWidget;
class ViewportNavBar;

class ViewportController final : public QObject {
    Q_OBJECT
public:
    ViewportController(Ui::NCAD *ui,
                       IViewportService *viewport,
                       IDocumentService *documents,
                       ISceneService *scene,
                       ICommandService *commands,
                       PropertiesWidget *properties,
                       QObject *parent = nullptr);

    void showStatusHint(const QString &message);
    void showCommandPopup(const QString &commandIdOrLabel);
    void showCommandSearchPopup();
    void showPreferencesPopup();
    void showContextMenu(const ContextMenuRequest &request);
    bool canCancelActiveCommand() const;
    void cancelActiveCommand();

signals:
    void commandCancellationAvailable(bool available);
    void rollTimelineRequested(int step);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void setupCanvasAndStatusRow();
    void setupViewCube();
    void refreshScene();
    void setupPropertiesOverlay();
    void setupBottomOverlays();
    void layoutRightOverlays();
    void layoutBottomOverlays();
    void mountActivePopup(CommandPalettePopup *popup);
    void syncDocumentMode(bool isDrawing);
    void syncViewPreset(ViewPreset preset);
    void updateCoordsReadout(const Vec3 &coords);

    Ui::NCAD *m_ui = nullptr;
    IViewportService *m_viewport = nullptr;
    IDocumentService *m_documents = nullptr;
    ISceneService *m_scene = nullptr;
    ICommandService *m_commands = nullptr;
    QString m_sceneDocumentId;
    qsizetype m_sceneBodyCount = 0;
    PropertiesWidget *m_properties = nullptr;
    QPushButton *m_propertiesRestoreBtn = nullptr;
    CommandPalettePopup *m_activePopup = nullptr;
    CommentsBarWidget *m_commentsBar = nullptr;
    ViewportNavBar *m_navBar = nullptr;
    ViewportCanvasWidget *m_canvas = nullptr;
    QLabel *m_statusHint = nullptr;
    QTimer *m_statusTimer = nullptr;
    QTimer *m_viewportLayoutTimer = nullptr;
    QString m_lastCommandLabel;
};

} // namespace ncad
