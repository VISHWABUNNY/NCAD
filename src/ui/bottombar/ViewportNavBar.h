#pragma once

#include <QFrame>
#include <QHash>
#include <memory>

class QToolButton;
class QMenu;

QT_BEGIN_NAMESPACE
namespace Ui {
class ViewportNavBar;
}
QT_END_NAMESPACE

namespace ncad {

// Floating Fusion-style viewport navigation strip backed by ViewportNavBar.ui.
class ViewportNavBar final : public QFrame {
    Q_OBJECT
public:
    explicit ViewportNavBar(QWidget *parent = nullptr);
    ~ViewportNavBar() override;

    void setActiveToolId(const QString &toolId);
    void setDrawingMode(bool drawingMode);
    QPoint ringCenter() const;
    QPoint homeSlotCenter() const;

signals:
    void toolSelected(const QString &toolId);
    void fitRequested();
    void lookAtRequested();
    void commandTriggered(const QString &label);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void attachMenu(QToolButton *button, QMenu *menu, bool contextMenuOnly = false);
    void layoutRadialButtons();
    void updateRingMask();

    std::unique_ptr<Ui::ViewportNavBar> ui;
    QHash<QString, QToolButton *> m_toolButtons;
    bool m_drawingMode = false;
};

} // namespace ncad
