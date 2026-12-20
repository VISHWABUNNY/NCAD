#include "controllers/TimelineController.h"

#include "interfaces/IBackendServices.h"
#include "ui/bottombar/TimelineWidget.h"

#include <QEvent>
#include <QTimer>

namespace ncad {

TimelineController::TimelineController(TimelineWidget *timelineWidget, ITimelineService *timeline, QObject *parent)
    : QObject(parent)
    , m_widget(timelineWidget)
    , m_timeline(timeline)
    , m_playTimer(new QTimer(this))
    , m_hideTimer(new QTimer(this))
{
    m_playTimer->setInterval(90);
    m_hideTimer->setSingleShot(true);
    m_hideTimer->setInterval(3000);
    m_widget->installEventFilter(this);

    connect(m_hideTimer, &QTimer::timeout, this, [this]() {
        if (!m_playTimer->isActive() && !m_widget->underMouse()) {
            m_widget->setCollapsed(true);
        }
    });

    connect(m_playTimer, &QTimer::timeout, this, [this]() {
        if (m_timeline->currentStep() >= m_timeline->stepCount()) {
            stopPlayback();
            return;
        }
        m_timeline->stepNext();
    });

    connect(m_widget, &TimelineWidget::firstClicked, this, [this]() {
        showTimeline();
        stopPlayback();
        m_timeline->stepFirst();
    });
    connect(m_widget, &TimelineWidget::previousClicked, this, [this]() {
        showTimeline();
        stopPlayback();
        m_timeline->stepPrevious();
    });
    connect(m_widget, &TimelineWidget::playToggled, this, &TimelineController::togglePlayback);
    connect(m_widget, &TimelineWidget::nextClicked, this, [this]() {
        showTimeline();
        stopPlayback();
        m_timeline->stepNext();
    });
    connect(m_widget, &TimelineWidget::lastClicked, this, [this]() {
        showTimeline();
        stopPlayback();
        m_timeline->stepLast();
    });
    connect(m_widget, &TimelineWidget::stepChanged, m_timeline, &ITimelineService::setCurrentStep);
    connect(m_widget, &TimelineWidget::stepChanged, this, [this](int) {
        showTimeline();
    });
    connect(m_widget, &TimelineWidget::settingsClicked, this, [this]() {
        showTimeline();
        emit statusMessage(QStringLiteral("Timeline settings placeholder"));
    });
    connect(m_widget, &TimelineWidget::featureContextMenuRequested, this, [this](int, const QPoint &) {
        showTimeline();
    });

    connect(m_timeline, &ITimelineService::currentStepChanged, this, [this](int step, int count) {
        syncStep(step, count);
        showTimeline();
    });
    m_widget->setCollapsed(true);
    syncStep(m_timeline->currentStep(), m_timeline->stepCount());
}

bool TimelineController::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_widget) {
        if (event->type() == QEvent::Enter) {
            showTimeline();
        } else if (event->type() == QEvent::Leave) {
            scheduleHide();
        }
    }
    return QObject::eventFilter(watched, event);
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
    showTimeline();
    if (m_timeline->currentStep() >= m_timeline->stepCount()) {
        m_timeline->stepFirst();
    }
    m_hideTimer->stop();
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
    scheduleHide();
}

void TimelineController::showTimeline()
{
    m_hideTimer->stop();
    m_widget->setCollapsed(false);
    if (!m_playTimer->isActive() && !m_widget->underMouse()) {
        m_hideTimer->start();
    }
}

void TimelineController::scheduleHide()
{
    if (!m_playTimer->isActive()) {
        m_hideTimer->start();
    }
}

} // namespace ncad
