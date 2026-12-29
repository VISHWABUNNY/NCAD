#include "ui/palette/FloatingPalette.h"
#include "ui_FloatingPalette.h"

#include "ui/icons/BrowserIcons.h"

#include <QAbstractButton>
#include <QEvent>
#include <QLayout>
#include <QMouseEvent>
#include <QPushButton>
#include <QStyle>
#include <QToolButton>
#include <QVariant>

namespace ncad {

FloatingPalette::FloatingPalette(const QString &title, QWidget *parent)
    : QFrame(parent)
    , ui(std::make_unique<Ui::FloatingPalette>())
{
    ui->setupUi(this);
    setFixedWidth(property("paletteWidth").toInt());
    setAttribute(Qt::WA_StyledBackground, true);

    ui->paletteTitle->setText(title.toUpper());
    ui->paletteTitle->setAttribute(Qt::WA_TransparentForMouseEvents, true);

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
    ui->paletteScroll->setVisible(!m_minimized);
    const bool hasFooter = (ui->paletteFooterLayout->count() > 1);
    ui->paletteDivider->setVisible(!m_minimized && hasFooter);
    ui->paletteFooter->setVisible(!m_minimized && hasFooter);
    ui->paletteMinBtn->setIcon(m_minimized ? browser_icons::plus() : browser_icons::minus());
    refreshPreferredSize();
    emit minimizedChanged(m_minimized);
}

void FloatingPalette::setAvailableHeight(int height)
{
    setMaximumHeight(qMax(24, height));
    refreshPreferredSize();
}

void FloatingPalette::refreshPreferredSize()
{
    // Scroll the body when the viewport is short; keep the header and
    // any command footer accessible at all times.
    ui->paletteBodyLayout->activate();
    int fullHeight = 24;
    if (!ui->paletteScroll->isHidden())
        fullHeight += ui->paletteBodyLayout->sizeHint().height();
    if (!ui->paletteDivider->isHidden())
        fullHeight += qMax(1, ui->paletteDivider->sizeHint().height());
    if (!ui->paletteFooter->isHidden())
        fullHeight += ui->paletteFooterLayout->sizeHint().height();
    const auto margins = layout()->contentsMargins();
    fullHeight += margins.top() + margins.bottom();
    resize(width(), qMin(maximumHeight(), qMax(24, fullHeight)));
    layout()->activate();
}

void FloatingPalette::setBodyWidget(QWidget *widget)
{
    if (!widget) {
        return;
    }
    // The per-popup form owns its preferred width, title, and footer controls.
    const QVariant width = widget->property("paletteWidth");
    if (width.isValid()) setFixedWidth(width.toInt());
    const QVariant title = widget->property("paletteTitle");
    if (title.isValid()) setTitle(title.toString());
    widget->setParent(ui->paletteBody);
    ui->paletteBodyLayout->addWidget(widget);
    widget->show();
    if (QWidget *footer = widget->findChild<QWidget *>(QStringLiteral("footerActions"), Qt::FindDirectChildrenOnly)) {
        if (QLayout *source = footer->layout()) {
            while (QLayoutItem *item = source->takeAt(0)) {
                if (QWidget *button = item->widget()) {
                    button->setParent(ui->paletteFooter);
                    ui->paletteFooterLayout->addWidget(button);
                    button->show();
                }
                delete item;
            }
        }
    }
    const bool hasFooter = ui->paletteFooterLayout->count() > 1;
    ui->paletteDivider->setVisible(!m_minimized && hasFooter);
    ui->paletteFooter->setVisible(!m_minimized && hasFooter);
    refreshPreferredSize();
}

void FloatingPalette::bindCollapsibleSection(QAbstractButton *headerButton, QWidget *contentWidget)
{
    if (!headerButton || !contentWidget) {
        return;
    }
    contentWidget->setVisible(contentWidget->property("initiallyExpanded").toBool());
    // The old footer builder adjusted the palette after all fields were created.
    // Do the same when the form-backed sections have been initialized.
    refreshPreferredSize();

    connect(headerButton, &QAbstractButton::clicked, this, [this, headerButton, contentWidget]() {
        const bool next = contentWidget->isHidden();
        contentWidget->setVisible(next);
        headerButton->setIcon(next ? browser_icons::chevronDown() : browser_icons::chevronRight());
        refreshPreferredSize();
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
