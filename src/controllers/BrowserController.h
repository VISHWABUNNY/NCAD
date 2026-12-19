#pragma once

#include <QObject>

namespace ncad {

class BrowserWidget;
class IDocumentService;
class ISceneService;
class IViewportService;

class BrowserController final : public QObject {
    Q_OBJECT
public:
    BrowserController(BrowserWidget *browser,
                      IDocumentService *documents,
                      ISceneService *scene,
                      IViewportService *viewport,
                      QObject *parent = nullptr);

signals:
    void statusMessage(const QString &message);

private:
    void togglePlaneByName(const QString &planeName);
    void setAllOriginPlanes(bool visible);

    BrowserWidget *m_browser = nullptr;
    IDocumentService *m_documents = nullptr;
    ISceneService *m_scene = nullptr;
    IViewportService *m_viewport = nullptr;
};

} // namespace ncad
