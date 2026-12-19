#include "controllers/TimelineController.h"

#include "interfaces/IBackendServices.h"
#include "ui/bottombar/TimelineWidget.h"

#include <QTimer>

namespace ncad {

TimelineController::TimelineController(TimelineWidget *timelineWidget, ITimelineService *timeline, QObject *parent)
    : QObject(parent)
    , m_widget(timelineWidget)
    , m_timeline(timeline)
    , m_playTimer(new QTimer(this))
{
    m_playTimer->setInterval(90);

    connect(m_playTimer, &QTimer::timeout, this, [this]() {
        if (m_timeline->currentStep() >= m_timeline->stepCount()) {
            stopPlayback();
            return;
        }
        m_timeline->stepNext();
    });

    connect(m_widget, &TimelineWidget::firstClicked, this, [this]() {
        stopPlayback();
        m_timeline->stepFirst();
    });
    connect(m_widget, &TimelineWidget::previousClicked, this, [this]() {
        stopPlayback();
        m_timeline->stepPrevious();
    });
    connect(m_widget, &TimelineWidget::playToggled, this, &TimelineController::togglePlayback);
    connect(m_widget, &TimelineWidget::nextClicked, this, [this]() {
        stopPlayback();
        m_timeline->stepNext();
    });
    connect(m_widget, &TimelineWidget::lastClicked, this, [this]() {
        stopPlayback();
        m_timeline->stepLast();
    });
    connect(m_widget, &TimelineWidget::stepChanged, m_timeline, &ITimelineService::setCurrentStep);
    connect(m_widget, &TimelineWidget::settingsClicked, this, [this]() {
        emit statusMessage(QStringLiteral("Timeline settings placeholder"));
    });

    connect(m_timeline, &ITimelineService::currentStepChanged, this, &TimelineController::syncStep);
    syncStep(m_timeline->currentStep(), m_timeline->stepCount());
}

void TimelineController::syncStep(int step, int count)
{
    m_widget->setStep(step, count);
}

void TimelineController::togglePlayback()
{
    if (m_playTimer->isActive()) {
        stopPlayback();
        return;
    }
    if (m_timeline->currentStep() >= m_timeline->stepCount()) {
        m_timeline->stepFirst();
    }
    m_playTimer->start();
    m_widget->setPlaying(true);
    emit statusMessage(QStringLiteral("Playing timeline preview"));
}

void TimelineController::stopPlayback()
{
    if (!m_playTimer->isActive()) {
        return;
    }
    m_playTimer->stop();
    m_widget->setPlaying(false);
}

} // namespace ncad
