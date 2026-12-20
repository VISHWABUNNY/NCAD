#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "controllers/BrowserController.h"
#include "controllers/HeaderController.h"
#include "controllers/PropertiesController.h"
#include "controllers/RibbonController.h"
#include "controllers/TimelineController.h"
#include "controllers/ViewportController.h"
#include "ui/home/HomeDashboardWidget.h"
#include "ui/home/NewDesignDialog.h"

#include <QStackedWidget>
#include <type_traits>

MainWindow::MainWindow(const ncad::BackendServices &services, QWidget *parent)
    : QMainWindow(parent)
    , ui(std::make_unique<Ui::NCAD>())
{
    ui->setupUi(this);

    QWidget *workspacePage = takeCentralWidget();
    auto *pages = new QStackedWidget(this);
    pages->addWidget(workspacePage);
    auto *homePage = new ncad::HomeDashboardWidget(pages);
    pages->addWidget(homePage);
    setCentralWidget(pages);
    pages->setCurrentWidget(homePage);

    auto updateHomeDocuments = [homePage, documents = services.document]() {
        homePage->setRecentDocuments(documents->openDocuments(), documents->activeDocument().id);
    };
    updateHomeDocuments();
    homePage->setUndoRedoEnabled(services.document->canUndo(), services.document->canRedo());
    connect(services.document, &ncad::IDocumentService::documentsChanged, this,
            [updateHomeDocuments](const QVector<ncad::DocumentInfo> &) {
                updateHomeDocuments();
            });
    connect(services.document, &ncad::IDocumentService::activeDocumentChanged, this,
            [updateHomeDocuments](const ncad::DocumentInfo &) {
                updateHomeDocuments();
            });
    connect(services.document, &ncad::IDocumentService::undoRedoStateChanged,
            homePage, &ncad::HomeDashboardWidget::setUndoRedoEnabled);

    m_headerController = new ncad::HeaderController(this, ui->topBar, services.document, this);
    connect(m_headerController, &ncad::HeaderController::dataPanelVisibilityChanged,
            ui->browser, &QWidget::setVisible);
    connect(ui->browser, &ncad::BrowserWidget::hideRequested, this, [this]() {
        ui->browser->setVisible(false);
        ui->topBar->setDataPanelChecked(false);
    });
    m_ribbonController = new ncad::RibbonController(ui->ribbon, services.commands, this);
    m_browserController = new ncad::BrowserController(ui->browser, services.document, services.scene, services.viewport, this);
    m_propertiesController = new ncad::PropertiesController(ui->properties, services.scene, this);
    m_viewportController = new ncad::ViewportController(ui.get(), services.viewport, services.scene, services.commands, ui->properties, this);
    m_timelineController = new ncad::TimelineController(ui->timeline, services.timeline, this);
    ui->browser->raise();
    ui->properties->raise();
    setWindowTitle(QStringLiteral("Home - NCAD"));

    connect(m_headerController, &ncad::HeaderController::homeRequested, this, [this, pages, homePage]() {
        pages->setCurrentWidget(homePage);
        setWindowTitle(QStringLiteral("Home - NCAD"));
    });
    const auto launchNewDesign = [this, pages, workspacePage, homePage, documents = services.document](
                                     const QString &initialDesignType) {
        ncad::NewDesignDialog dialog(this, initialDesignType);
        if (dialog.exec() != QDialog::Accepted) {
            return;
        }
        documents->createDocument(dialog.documentOptions());
        homePage->setStatusMessage(QString());
        pages->setCurrentWidget(workspacePage);
    };
    connect(homePage, &ncad::HomeDashboardWidget::newDesignRequested, this,
            [launchNewDesign]() { launchNewDesign(QStringLiteral("Part Design")); });
    connect(homePage, &ncad::HomeDashboardWidget::newAssemblyRequested, this,
            [launchNewDesign]() { launchNewDesign(QStringLiteral("Assembly Design")); });
    connect(homePage, &ncad::HomeDashboardWidget::documentRequested, this,
            [this, pages, workspacePage, homePage, documents = services.document](const QString &documentId) {
                documents->switchDocument(documentId);
                homePage->setStatusMessage(QString());
                const ncad::DocumentInfo activeDocument = documents->activeDocument();
                const QString marker = activeDocument.dirty ? QStringLiteral(" *") : QString();
                setWindowTitle(QStringLiteral("%1%2  —  NCAD").arg(activeDocument.name, marker));
                pages->setCurrentWidget(workspacePage);
            });
    connect(homePage, &ncad::HomeDashboardWidget::refreshRequested, this,
            [updateHomeDocuments]() { updateHomeDocuments(); });
    connect(homePage, &ncad::HomeDashboardWidget::saveRequested,
            services.document, &ncad::IDocumentService::saveDocument);
    connect(homePage, &ncad::HomeDashboardWidget::undoRequested,
            services.document, &ncad::IDocumentService::undo);
    connect(homePage, &ncad::HomeDashboardWidget::redoRequested,
            services.document, &ncad::IDocumentService::redo);
    connect(homePage, &ncad::HomeDashboardWidget::openDesignRequested, this, [homePage]() {
        homePage->setStatusMessage(QStringLiteral("Open Design will be available when the CAD file backend is connected."));
    });

    connect(m_headerController, &ncad::HeaderController::preferencesRequested,
            m_viewportController, &ncad::ViewportController::showPreferencesPopup);
    connect(ui->topBar, &ncad::TopBarWidget::accountActionTriggered, this, [this](const QString &label) {
        if (label == QStringLiteral("Command Search")) {
            m_viewportController->showCommandSearchPopup();
        }
    });
    connect(ui->browser, &ncad::BrowserWidget::contextMenuRequested, this,
            [this](ncad::ContextTarget target, const QString &entityName, const QPoint &globalPos) {
                m_viewportController->showContextMenu({target, entityName, -1, globalPos});
            });
    connect(ui->timeline, &ncad::TimelineWidget::featureContextMenuRequested, this,
            [this](int step, const QPoint &globalPos) {
                m_viewportController->showContextMenu({
                    ncad::ContextTarget::TimelineFeature,
                    QStringLiteral("Step %1").arg(step),
                    step,
                    globalPos
                });
            });
    connect(m_viewportController, &ncad::ViewportController::rollTimelineRequested,
            services.timeline, &ncad::ITimelineService::setCurrentStep);

    // Route service status feedback to the subtle viewport status hint.
    auto bindStatus = [this](auto *service) {
        connect(service, &std::remove_pointer_t<decltype(service)>::statusMessage,
                m_viewportController, &ncad::ViewportController::showStatusHint);
    };
    bindStatus(services.document);
    bindStatus(services.scene);
    bindStatus(services.commands);
    bindStatus(services.viewport);
    bindStatus(services.timeline);
    bindStatus(m_headerController);
    bindStatus(m_browserController);
    bindStatus(m_timelineController);
}

MainWindow::~MainWindow() = default;
