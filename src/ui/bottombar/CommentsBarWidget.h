#pragma once

#include <QFrame>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class CommentsBarWidget;
}
QT_END_NAMESPACE

namespace ncad {

// Floating bottom-left "COMMENTS +" pill backed by CommentsBarWidget.ui.
class CommentsBarWidget final : public QFrame {
    Q_OBJECT
public:
    explicit CommentsBarWidget(QWidget *parent = nullptr);
    ~CommentsBarWidget() override;

signals:
    void addCommentRequested();

private:
    std::unique_ptr<Ui::CommentsBarWidget> ui;
};

} // namespace ncad
