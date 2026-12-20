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

signals:
    void statusMessage(const QString &message);
    void homeRequested();
    void dataPanelVisibilityChanged(bool visible);
    void preferencesRequested();

private:
    void showAboutDialog();
    void syncDocuments();
    void syncWindowTitle(const DocumentInfo &doc);

    QMainWindow *m_window = nullptr;
    TopBarWidget *m_topBar = nullptr;
    IDocumentService *m_documents = nullptr;
};

} // namespace ncad
