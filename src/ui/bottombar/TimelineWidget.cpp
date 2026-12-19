#include "ui/bottombar/TimelineWidget.h"
#include "ui_TimelineWidget.h"

#include "ui/icons/BottomBarIcons.h"

namespace ncad {

TimelineWidget::TimelineWidget(QWidget *parent)
    : QFrame(parent)
    , ui(std::make_unique<Ui::TimelineWidget>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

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

void TimelineWidget::setStep(int step, int stepCount)
{
    ui->trackContainer->setRange(step, stepCount);
}

void TimelineWidget::setPlaying(bool playing)
{
    ui->playButton->setIcon(playing ? bottom_icons::pause() : bottom_icons::play());
    ui->playButton->setToolTip(playing ? QStringLiteral("Pause") : QStringLiteral("Play"));
}

} // namespace ncad
