#include "ui/bottombar/TimelineWidget.h"
#include "ui_TimelineWidget.h"

#include "ui/icons/BottomBarIcons.h"

#include <QPainter>
#include <QStyle>

namespace ncad {

TimelineWidget::TimelineWidget(QWidget *parent)
    : QFrame(parent)
    , ui(std::make_unique<Ui::TimelineWidget>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);
    setMouseTracking(true);

    const QSize iconSz(13, 13);
    ui->firstButton->setIcon(bottom_icons::stepFirst());
    ui->firstButton->setIconSize(iconSz);
    ui->previousButton->setIcon(bottom_icons::stepPrev());
    ui->previousButton->setIconSize(iconSz);
    ui->playButton->setIcon(bottom_icons::play());
    ui->playButton->setIconSize(iconSz);
    ui->nextButton->setIcon(bottom_icons::stepNext());
    ui->nextButton->setIconSize(iconSz);
    ui->lastButton->setIcon(bottom_icons::stepLast());
    ui->lastButton->setIconSize(iconSz);
    ui->settingsButton->setIcon(bottom_icons::gear());
    ui->settingsButton->setIconSize(QSize(15, 15));

    connect(ui->firstButton, &QToolButton::clicked, this, &TimelineWidget::firstClicked);
    connect(ui->previousButton, &QToolButton::clicked, this, &TimelineWidget::previousClicked);
    connect(ui->playButton, &QToolButton::clicked, this, &TimelineWidget::playToggled);
    connect(ui->nextButton, &QToolButton::clicked, this, &TimelineWidget::nextClicked);
    connect(ui->lastButton, &QToolButton::clicked, this, &TimelineWidget::lastClicked);
    connect(ui->trackContainer, &TimelineTrackWidget::scrubbed, this, &TimelineWidget::stepChanged);
    connect(ui->trackContainer, &TimelineTrackWidget::contextMenuRequested, this, &TimelineWidget::featureContextMenuRequested);
    connect(ui->settingsButton, &QToolButton::clicked, this, &TimelineWidget::settingsClicked);
}

TimelineWidget::~TimelineWidget() = default;

void TimelineWidget::setCollapsed(bool collapsed)
{
    if (m_collapsed == collapsed) {
        return;
    }

    m_collapsed = collapsed;
    ui->firstButton->setVisible(!collapsed);
    ui->previousButton->setVisible(!collapsed);
    ui->playButton->setVisible(!collapsed);
    ui->nextButton->setVisible(!collapsed);
    ui->lastButton->setVisible(!collapsed);
    ui->trackContainer->setVisible(!collapsed);
    ui->settingsButton->setVisible(!collapsed);
    setFixedHeight(collapsed ? 4 : 28);
    setProperty("collapsed", collapsed);
    style()->unpolish(this);
    style()->polish(this);
    update();
    emit collapsedChanged(collapsed);
}

void TimelineWidget::setStep(int step, int stepCount)
{
    ui->trackContainer->setRange(step, stepCount);
}

void TimelineWidget::setPlaying(bool playing)
{
    ui->playButton->setIcon(playing ? bottom_icons::pause() : bottom_icons::play());
    ui->playButton->setToolTip(playing ? QStringLiteral("Pause") : QStringLiteral("Play"));
}

void TimelineWidget::paintEvent(QPaintEvent *event)
{
    QFrame::paintEvent(event);
    if (!m_collapsed) {
        return;
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(144, 156, 174, 190));
    painter.drawRoundedRect(QRectF((width() - 48) / 2.0, 0.5, 48, 3), 1.5, 1.5);
}

} // namespace ncad
