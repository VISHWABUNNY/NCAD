#include "ui/bottombar/TimelineTrackWidget.h"
#include "ui/ThemePalette.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPolygonF>
#include <QtGlobal>

namespace ncad {

TimelineTrackWidget::TimelineTrackWidget(QWidget *parent)
    : QWidget(parent)
{
}

void TimelineTrackWidget::setRange(int step, int count)
{
    m_count = qMax(0, count);
    m_step = qBound(0, step, m_count);
    update();
}

void TimelineTrackWidget::paintEvent(QPaintEvent * /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const int pad = 10;
    const qreal usableW = qMax(1, width() - pad * 2);
    const qreal ratio = m_count > 0 ? static_cast<qreal>(m_step) / static_cast<qreal>(m_count) : 0.0;
    const qreal markerX = pad + ratio * usableW;

    p.setPen(QPen(theme::foreground(35), 1.0));
    for (int i = 0; i <= 10; ++i) {
        const qreal tx = pad + (usableW * i) / 10.0;
        p.drawLine(QPointF(tx, height() * 0.25), QPointF(tx, height() * 0.75));
    }

    const QColor markerColor = theme::foreground();
    p.setPen(QPen(markerColor, 1.8, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(markerX, 10.0), QPointF(markerX, height() - 4.0));

    QPolygonF funnel;
    funnel << QPointF(markerX - 5.5, 4.5)
           << QPointF(markerX + 5.5, 4.5)
           << QPointF(markerX + 1.6, 11.0)
           << QPointF(markerX - 1.6, 11.0);
    p.setPen(Qt::NoPen);
    p.setBrush(markerColor);
    p.drawPolygon(funnel);
}

void TimelineTrackWidget::mousePressEvent(QMouseEvent *event)
{
    if (m_count == 0) { QWidget::mousePressEvent(event); return; }
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        updateFromX(event->position().x());
    } else if (event->button() == Qt::RightButton) {
        emit contextMenuRequested(stepAtX(event->position().x()), event->globalPosition().toPoint());
        return;
    }
    QWidget::mousePressEvent(event);
}

void TimelineTrackWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        updateFromX(event->position().x());
    }
    QWidget::mouseMoveEvent(event);
}

void TimelineTrackWidget::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
    QWidget::mouseReleaseEvent(event);
}

int TimelineTrackWidget::stepAtX(qreal x) const
{
    const int pad = 10;
    const qreal usableW = qMax(1, width() - pad * 2);
    const qreal t = qBound(0.0, (x - pad) / usableW, 1.0);
    return qRound(t * m_count);
}

void TimelineTrackWidget::updateFromX(qreal x)
{
    const int nextStep = stepAtX(x);
    if (nextStep != m_step) {
        m_step = nextStep;
        update();
        emit scrubbed(m_step);
    }
}

} // namespace ncad
