#pragma once

#include <QWidget>

namespace ncad {

// Scrubbable history timeline track promoted inside TimelineWidget.ui.
class TimelineTrackWidget final : public QWidget {
    Q_OBJECT
public:
    explicit TimelineTrackWidget(QWidget *parent = nullptr);

    void setRange(int step, int count);

signals:
    void scrubbed(int step);
    void contextMenuRequested(int step, const QPoint &globalPos);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    int stepAtX(qreal x) const;
    void updateFromX(qreal x);

    int m_step = 0;
    int m_count = 100;
    bool m_dragging = false;
};

} // namespace ncad
