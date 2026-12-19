#include "mainwindow.h"
#include "services/StubBackendServices.h"
#include "ui/SplashScreen.h"

#include <QApplication>
#include <QIcon>
#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon(QStringLiteral(":/brand/ncad_icon.png")));

    // Single composition root: swap StubBackendHost with real CAD backend
    // service implementations here when the backend is ready.
    ncad::StubBackendHost backend;
    MainWindow window(backend.services());

    auto *splash = new ncad::SplashScreen();
    splash->show();

    auto *progressTimer = new QTimer(&app);
    bool launched = false;
    auto finishSplash = [&, splash, progressTimer]() {
        if (launched) {
            return;
        }
        launched = true;
        progressTimer->stop();
        progressTimer->deleteLater();
        window.showMaximized();
        window.raise();
        window.activateWindow();
        splash->close();
        splash->deleteLater();
    };

    QObject::connect(splash, &ncad::SplashScreen::dismissed, &app, finishSplash);

    int step = 0;
    progressTimer->setInterval(45);
    QObject::connect(progressTimer, &QTimer::timeout, &app, [splash, finishSplash, &step]() {
        ++step;
        const double p = step / 26.0;
        if (step == 8) {
            splash->setProgress(p, QStringLiteral("Loading UI controllers…"));
        } else if (step == 18) {
            splash->setProgress(p, QStringLiteral("Preparing viewport host…"));
        } else {
            splash->setProgress(p, QStringLiteral("Initializing frontend workspace…"));
        }
        if (step >= 26) {
            finishSplash();
        }
    });
    progressTimer->start();

    return QApplication::exec();
}
