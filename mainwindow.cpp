#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "controllers/BrowserController.h"
#include "controllers/HeaderController.h"
#include "controllers/PropertiesController.h"
#include "controllers/RibbonController.h"
#include "controllers/TimelineController.h"
#include "controllers/ViewportController.h"

#include <type_traits>

MainWindow::MainWindow(const ncad::BackendServices &services, QWidget *parent)
    : QMainWindow(parent)
    , ui(std::make_unique<Ui::NCAD>())
{
    ui->setupUi(this);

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
