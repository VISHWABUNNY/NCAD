#include "ui/SplashScreen.h"
#include "ui_SplashScreen.h"

#include <QGuiApplication>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QScreen>
#include <QtGlobal>

namespace ncad {

SplashScreen::SplashScreen(QWidget *parent)
    : QWidget(parent, Qt::FramelessWindowHint | Qt::SplashScreen | Qt::WindowStaysOnTopHint)
    , ui(std::make_unique<Ui::SplashScreen>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_TranslucentBackground, true);

    const QPixmap artwork(QStringLiteral(":/brand/ncad_splash.jpg"));
    if (!artwork.isNull()) {
        const QSize cardSize = ui->heroLabel->size();
        const QPixmap scaled = artwork.scaled(cardSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        const int sx = (scaled.width() - cardSize.width()) / 2;
        const int sy = (scaled.height() - cardSize.height()) / 2;

        QPixmap rounded(cardSize);
        rounded.fill(Qt::transparent);
        QPainter p(&rounded);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        QPainterPath clip;
        clip.addRoundedRect(QRectF(rounded.rect()), 15.0, 15.0);
        p.setClipPath(clip);
        p.drawPixmap(0, 0, scaled, sx, sy, cardSize.width(), cardSize.height());
        ui->heroLabel->setPixmap(rounded);
    }

    ui->heroLabel->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    ui->scrimWidget->setAttribute(Qt::WA_TransparentForMouseEvents, true);

    if (const QScreen *screen = QGuiApplication::primaryScreen()) {
        const QRect avail = screen->availableGeometry();
        move(avail.center() - rect().center());
    }
}

SplashScreen::~SplashScreen() = default;

void SplashScreen::setProgress(double value, const QString &status)
{
    const double clamped = qBound(0.0, value, 1.0);
    ui->progressBar->setValue(qRound(clamped * 1000.0));
    ui->statusLabel->setText(status);
}

void SplashScreen::mousePressEvent(QMouseEvent *event)
{
    emit dismissed();
    QWidget::mousePressEvent(event);
}

} // namespace ncad
