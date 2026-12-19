#pragma once

#include <QFrame>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class TimelineWidget;
}
QT_END_NAMESPACE

namespace ncad {

// Fusion-style bottom timeline bar backed by TimelineWidget.ui.
class TimelineWidget final : public QFrame {
    Q_OBJECT
public:
    explicit TimelineWidget(QWidget *parent = nullptr);
    ~TimelineWidget() override;

    void setStep(int step, int stepCount);
    void setPlaying(bool playing);

signals:
    void firstClicked();
    void previousClicked();
    void playToggled();
    void nextClicked();
    void lastClicked();
    void stepChanged(int step);
    void settingsClicked();
    void featureContextMenuRequested(int clickedStep, const QPoint &globalPos);

private:
    std::unique_ptr<Ui::TimelineWidget> ui;
};

} // namespace ncad
