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
#include <QCloseEvent>
#include <type_traits>

MainWindow::MainWindow(const ncad::BackendServices &services, QWidget *parent)
    : QMainWindow(parent)
    , ui(std::make_unique<Ui::NCAD>())
{
    ui->setupUi(this);

    // The global navbar lives outside the content stack in mainwindow.ui.
    auto *pages = ui->contentPages;
    auto *workspacePage = ui->workspacePage;
    auto *homePage = ui->homeDashboard;
    pages->setCurrentWidget(homePage);

    auto updateHomeDocuments = [homePage, documents = services.document]() {
        homePage->setRecentDocuments(documents->openDocuments(), documents->activeDocument().id);
    };
    updateHomeDocuments();
    connect(services.document, &ncad::IDocumentService::documentsChanged, this,
            [updateHomeDocuments](const QVector<ncad::DocumentInfo> &) {
                updateHomeDocuments();
            });
    connect(services.document, &ncad::IDocumentService::activeDocumentChanged, this,
            [updateHomeDocuments](const ncad::DocumentInfo &) {
                updateHomeDocuments();
            });
    m_headerController = new ncad::HeaderController(this, ui->topBar, services.document, this);
    connect(m_headerController, &ncad::HeaderController::dataPanelVisibilityChanged,
            ui->browser, &QWidget::setVisible);
    const auto applyBrowserPreference = [this](bool visible) {
        ui->browser->setVisible(visible);
        ui->topBar->setDataPanelChecked(visible);
    };
    connect(m_headerController, &ncad::HeaderController::preferencesApplied, this, applyBrowserPreference);
    applyBrowserPreference(m_headerController->preferences().browserVisible);
    connect(ui->browser, &ncad::BrowserWidget::hideRequested, this, [this]() {
        ui->browser->setVisible(false);
        ui->topBar->setDataPanelChecked(false);
    });
    m_ribbonController = new ncad::RibbonController(ui->ribbon, services.document, services.commands, this);
    m_browserController = new ncad::BrowserController(ui->browser, services.document, services.scene, services.viewport, this);
    m_propertiesController = new ncad::PropertiesController(ui->properties, services.scene, this);
    m_viewportController = new ncad::ViewportController(ui.get(), services.viewport, services.document, services.scene, services.commands, ui->properties, this);
    connect(ui->topBar, &ncad::TopBarWidget::cancelCommandRequested,
            m_viewportController, &ncad::ViewportController::cancelActiveCommand);
    connect(m_viewportController, &ncad::ViewportController::commandCancellationAvailable,
            ui->topBar, &ncad::TopBarWidget::setCommandCancellationAvailable);
    ui->topBar->setCommandCancellationAvailable(m_viewportController->canCancelActiveCommand());
    m_timelineController = new ncad::TimelineController(ui->timeline, services.timeline, this);
    ui->browser->raise();
    ui->properties->raise();
    // Page state is independent of document state: saving or closing a tab
    // while on Home must not unexpectedly change the visible page or title.
    connect(pages, &QStackedWidget::currentChanged, this, [this, pages, homePage](int) {
        m_headerController->setHomeActive(pages->currentWidget() == homePage);
    });
    m_headerController->setHomeActive(true);
    connect(m_headerController, &ncad::HeaderController::homeRequested, this, [pages, homePage]() {
        pages->setCurrentWidget(homePage);
    });

    const auto showWorkspace = [pages, workspacePage, homePage, documents = services.document]() {
        if (documents->activeDocument().id.isEmpty()) {
            homePage->setStatusMessage(QStringLiteral("Create or open a design first."));
            pages->setCurrentWidget(homePage);
            return false;
        }
        homePage->setStatusMessage(QString());
        pages->setCurrentWidget(workspacePage);
        return true;
    };
    const auto activateDocument = [showWorkspace, homePage, documents = services.document](const QString &documentId) {
        documents->switchDocument(documentId);
        // The service may emit nothing when selecting the already-active tab.
        // Navigation still has to happen, notably when returning from Home.
        if (!documentId.isEmpty() && documents->activeDocument().id == documentId) {
            showWorkspace();
        } else {
            homePage->setStatusMessage(QStringLiteral("This design is no longer available."));
        }
    };
    connect(m_headerController, &ncad::HeaderController::documentRequested, this, activateDocument);
    connect(homePage, &ncad::HomeDashboardWidget::documentRequested, this, activateDocument);

    const auto launchNewDesign = [this, showWorkspace, documents = services.document](const QString &initialDesignType) {
        ncad::NewDesignDialog dialog(this, initialDesignType);
        dialog.setDefaultUnits(m_headerController->preferences().defaultUnits);
        if (dialog.exec() == QDialog::Accepted) {
            documents->createDocument(dialog.documentOptions());
            showWorkspace();
        }
    };
    const auto newPartDesign = [launchNewDesign]() { launchNewDesign(QStringLiteral("Part Design")); };
    connect(m_headerController, &ncad::HeaderController::newDesignRequested, this, newPartDesign);
    connect(homePage, &ncad::HomeDashboardWidget::newDesignRequested, this, newPartDesign);
    connect(homePage, &ncad::HomeDashboardWidget::newAssemblyRequested, this,
            [launchNewDesign]() { launchNewDesign(QStringLiteral("Assembly Design")); });

    connect(services.document, &ncad::IDocumentService::documentsChanged, this,
            [pages, homePage](const QVector<ncad::DocumentInfo> &documents) {
                if (documents.isEmpty()) {
                    pages->setCurrentWidget(homePage);
                }
            });
    connect(homePage, &ncad::HomeDashboardWidget::refreshRequested, this, updateHomeDocuments);
    connect(homePage, &ncad::HomeDashboardWidget::openDesignRequested, m_headerController, &ncad::HeaderController::openDesign);
    connect(homePage, &ncad::HomeDashboardWidget::importDesignRequested, m_headerController, &ncad::HeaderController::importDesign);
    connect(m_headerController, &ncad::HeaderController::fileDocumentReady, this, [showWorkspace]() { showWorkspace(); });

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

    // Route shared action feedback to whichever page the user is viewing.
    auto bindStatus = [this, pages, homePage](auto *service) {
        connect(service, &std::remove_pointer_t<decltype(service)>::statusMessage, this,
                [this, pages, homePage](const QString &message) {
                    if (pages->currentWidget() == homePage) {
                        homePage->setStatusMessage(message);
                    } else {
                        m_viewportController->showStatusHint(message);
                    }
                });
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

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_headerController && !m_headerController->confirmCloseAll()) {
        event->ignore();
        return;
    }
    QMainWindow::closeEvent(event);
}
