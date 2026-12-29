#include "mainwindow.h"
#include "backend/occt/OcctBackend.h"
#include "ui/SplashScreen.h"
#include "ui/ThemePalette.h"

#include <QApplication>
#include <QIcon>
#include <QTimer>

int main(int argc, char *argv[])
{
    // Keep Qt file dialogs in the application palette, not the OS accent theme.
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc, argv);
    app.setStyle(QStringLiteral("Fusion"));
    app.setPalette(ncad::theme::applicationPalette());
    app.setWindowIcon(QIcon(QStringLiteral(":/brand/ncad_icon.png")));

    ncad::OcctBackendHost backend;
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
            splash->setProgress(p, QStringLiteral("Initializing NCAD workspace…"));
        }
        if (step >= 26) {
            finishSplash();
        }
    });
    progressTimer->start();

    return QApplication::exec();
}
