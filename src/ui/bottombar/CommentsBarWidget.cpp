#include "ui/bottombar/CommentsBarWidget.h"
#include "ui_CommentsBarWidget.h"

#include "ui/icons/BottomBarIcons.h"

namespace ncad {

CommentsBarWidget::CommentsBarWidget(QWidget *parent)
    : QFrame(parent)
    , ui(std::make_unique<Ui::CommentsBarWidget>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    ui->commentsPlusBtn->setIcon(bottom_icons::plus());
    ui->commentsPlusBtn->setIconSize(QSize(11, 11));
    connect(ui->commentsPlusBtn, &QToolButton::clicked, this, &CommentsBarWidget::addCommentRequested);
}

CommentsBarWidget::~CommentsBarWidget() = default;

} // namespace ncad
