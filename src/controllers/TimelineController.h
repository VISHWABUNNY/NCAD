#pragma once

#include <QObject>

class QEvent;
class QTimer;

namespace ncad {

class ITimelineService;
class TimelineWidget;

class TimelineController final : public QObject {
    Q_OBJECT
public:
    TimelineController(TimelineWidget *timelineWidget, ITimelineService *timeline, QObject *parent = nullptr);

signals:
    void statusMessage(const QString &message);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void syncStep(int step, int count);
    void togglePlayback();
    void stopPlayback();
    void showTimeline();
    void scheduleHide();

    TimelineWidget *m_widget = nullptr;
    ITimelineService *m_timeline = nullptr;
    QTimer *m_playTimer = nullptr;
    QTimer *m_hideTimer = nullptr;
};

} // namespace ncad
