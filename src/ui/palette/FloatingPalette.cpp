#include "ui/palette/FloatingPalette.h"
#include "ui_FloatingPalette.h"
#include "ui_PaletteFooterButton.h"

#include "ui/icons/BrowserIcons.h"

#include <QAbstractButton>
#include <QEvent>
#include <QLayout>
#include <QMouseEvent>
#include <QPushButton>
#include <QStyle>
#include <QToolButton>

namespace ncad {

FloatingPalette::FloatingPalette(const QString &title, int fixedWidth, QWidget *parent)
    : QFrame(parent)
    , ui(std::make_unique<Ui::FloatingPalette>())
{
    ui->setupUi(this);
    setFixedWidth(fixedWidth);
    setAttribute(Qt::WA_StyledBackground, true);

    ui->paletteTitle->setText(title.toUpper());
    ui->paletteTitle->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    ui->paletteMinBtn->setIcon(browser_icons::minus());
    ui->paletteMinBtn->setIconSize(QSize(11, 11));
    ui->paletteDockBtn->setIcon(browser_icons::doubleChevronRight());
    ui->paletteDockBtn->setIconSize(QSize(11, 11));

    ui->paletteDivider->setVisible(false);
    ui->paletteFooter->setVisible(false);
    ui->paletteHeader->installEventFilter(this);

    connect(ui->paletteMinBtn, &QToolButton::clicked, this, [this]() {
        setMinimized(!m_minimized);
    });
    connect(ui->paletteDockBtn, &QToolButton::clicked, this, &FloatingPalette::closeOrDockRequested);
}

FloatingPalette::~FloatingPalette() = default;

void FloatingPalette::setTitle(const QString &title)
{
    ui->paletteTitle->setText(title.toUpper());
}

void FloatingPalette::setMinimized(bool minimized)
{
    if (m_minimized == minimized) {
        return;
    }
    m_minimized = minimized;
    ui->paletteBody->setVisible(!m_minimized);
    const bool hasFooter = (ui->paletteFooterLayout->count() > 1);
    ui->paletteDivider->setVisible(!m_minimized && hasFooter);
    ui->paletteFooter->setVisible(!m_minimized && hasFooter);
    ui->paletteMinBtn->setIcon(m_minimized ? browser_icons::plus() : browser_icons::minus());
    layout()->activate();
    resize(width(), sizeHint().height());
    emit minimizedChanged(m_minimized);
}

void FloatingPalette::setBodyWidget(QWidget *widget)
{
    if (!widget) {
        return;
    }
    widget->setParent(ui->paletteBody);
    ui->paletteBodyLayout->addWidget(widget);
    layout()->activate();
    adjustSize();
}

QPushButton *FloatingPalette::addFooterButton(const QString &text)
{
    auto *btn = new QPushButton(ui->paletteFooter);
    Ui::PaletteFooterButton btnUi;
    btnUi.setupUi(btn);
    btn->setText(text);
    ui->paletteFooterLayout->addWidget(btn);
    ui->paletteDivider->setVisible(!m_minimized);
    ui->paletteFooter->setVisible(!m_minimized);
    layout()->activate();
    adjustSize();
    return btn;
}

void FloatingPalette::bindCollapsibleSection(QAbstractButton *headerButton, QWidget *contentWidget, bool initiallyExpanded)
{
    if (!headerButton || !contentWidget) {
        return;
    }
    headerButton->setProperty("paletteSectionHeader", true);
    headerButton->style()->unpolish(headerButton);
    headerButton->style()->polish(headerButton);
    headerButton->setIconSize(QSize(10, 10));
    headerButton->setIcon(initiallyExpanded ? browser_icons::chevronDown() : browser_icons::chevronRight());
    headerButton->setCursor(Qt::PointingHandCursor);
    contentWidget->setVisible(initiallyExpanded);

    connect(headerButton, &QAbstractButton::clicked, this, [this, headerButton, contentWidget]() {
        const bool next = !contentWidget->isVisible();
        contentWidget->setVisible(next);
        headerButton->setIcon(next ? browser_icons::chevronDown() : browser_icons::chevronRight());
        layout()->activate();
        resize(width(), sizeHint().height());
    });
}

bool FloatingPalette::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->paletteHeader) {
        if (event->type() == QEvent::MouseButtonPress) {
            auto *me = static_cast<QMouseEvent *>(event);
            if (me->button() == Qt::LeftButton) {
                m_dragging = true;
                m_dragOffset = me->globalPosition().toPoint() - pos();
                raise();
                return true;
            }
        } else if (event->type() == QEvent::MouseMove && m_dragging) {
            auto *me = static_cast<QMouseEvent *>(event);
            QPoint next = me->globalPosition().toPoint() - m_dragOffset;
            if (QWidget *p = parentWidget()) {
                next.setX(qBound(4, next.x(), qMax(4, p->width() - width() - 4)));
                next.setY(qBound(4, next.y(), qMax(4, p->height() - height() - 4)));
            }
            move(next);
            return true;
        } else if (event->type() == QEvent::MouseButtonRelease && m_dragging) {
            m_dragging = false;
            return true;
        }
    }
    return QFrame::eventFilter(watched, event);
}

} // namespace ncad
