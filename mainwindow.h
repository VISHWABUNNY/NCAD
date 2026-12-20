#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "interfaces/IBackendServices.h"

#include <QMainWindow>
#include <memory>
class QCloseEvent;

QT_BEGIN_NAMESPACE
namespace Ui {
class NCAD;
}
QT_END_NAMESPACE

namespace ncad {
class HeaderController;
class RibbonController;
class BrowserController;
class PropertiesController;
class ViewportController;
class TimelineController;
} // namespace ncad

// Thin composition shell: all widgets are defined and promoted in mainwindow.ui.
// Delegates all behavior to single-responsibility controllers wired against
// backend service interfaces.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(const ncad::BackendServices &services, QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    std::unique_ptr<Ui::NCAD> ui;
    ncad::HeaderController *m_headerController = nullptr;
    ncad::RibbonController *m_ribbonController = nullptr;
    ncad::BrowserController *m_browserController = nullptr;
    ncad::PropertiesController *m_propertiesController = nullptr;
    ncad::ViewportController *m_viewportController = nullptr;
    ncad::TimelineController *m_timelineController = nullptr;
};

#endif // MAINWINDOW_H
