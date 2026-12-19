#pragma once

#include <QFrame>
#include <QString>
#include <memory>

class QAbstractButton;
class QPushButton;
class QWidget;

QT_BEGIN_NAMESPACE
namespace Ui {
class FloatingPalette;
}
QT_END_NAMESPACE

namespace ncad {

// Reusable Fusion-style floating palette frame backed by FloatingPalette.ui.
// Hosts any Qt Designer .ui body widget and optional footer buttons, with
// drag-by-header and collapse/expand behavior.
class FloatingPalette : public QFrame {
    Q_OBJECT
public:
    explicit FloatingPalette(const QString &title,
                             int fixedWidth = 236,
                             QWidget *parent = nullptr);
    ~FloatingPalette() override;

    void setTitle(const QString &title);
    void setMinimized(bool minimized);
    [[nodiscard]] bool isMinimized() const { return m_minimized; }

    void setBodyWidget(QWidget *widget);
    QPushButton *addFooterButton(const QString &text);
    void bindCollapsibleSection(QAbstractButton *headerButton, QWidget *contentWidget, bool initiallyExpanded = true);

signals:
    void closeOrDockRequested();
    void minimizedChanged(bool minimized);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    std::unique_ptr<Ui::FloatingPalette> ui;
    bool m_minimized = false;
    bool m_dragging = false;
    QPoint m_dragOffset;
};

} // namespace ncad
