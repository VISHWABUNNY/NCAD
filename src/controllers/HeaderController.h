#pragma once

#include "core/Types.h"

#include <QObject>
#include <QVector>

class QMainWindow;

namespace ncad {

class IDocumentService;
class TopBarWidget;

class HeaderController final : public QObject {
    Q_OBJECT
public:
    HeaderController(QMainWindow *window,
                     TopBarWidget *topBar,
                     IDocumentService *documents,
                     QObject *parent = nullptr);

    void setHomeActive(bool active);
    void openDesign();
    void importDesign();
    bool confirmCloseAll();

signals:
    void statusMessage(const QString &message);
    void homeRequested();
    void newDesignRequested();
    void documentRequested(const QString &documentId);
    void dataPanelVisibilityChanged(bool visible);
    void preferencesRequested();
    void fileDocumentReady();

private:
    void showAboutDialog();
    bool saveActive(bool choosePath);
    void exportActive();
    bool confirmCloseDocument(const QString &id);
    void showFileError(const QString &message);
    void syncDocuments();
    void syncWindowTitle(const DocumentInfo &doc);

    QMainWindow *m_window = nullptr;
    TopBarWidget *m_topBar = nullptr;
    IDocumentService *m_documents = nullptr;
    bool m_homeActive = true;
};

} // namespace ncad
