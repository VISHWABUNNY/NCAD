#pragma once

#include <QWidget>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class SplashScreen;
}
QT_END_NAMESPACE

namespace ncad {

// Frameless dark startup splash screen backed by SplashScreen.ui.
// Dismisses on click or once the startup animation finishes.
class SplashScreen final : public QWidget {
    Q_OBJECT
public:
    explicit SplashScreen(QWidget *parent = nullptr);
    ~SplashScreen() override;

    void setProgress(double value, const QString &status);

signals:
    void dismissed();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    std::unique_ptr<Ui::SplashScreen> ui;
};

} // namespace ncad
