#pragma once
#include <QWidget>
#include <QPainter>
#include "ui/ThemePalette.h"
#include <QPaintEvent>

namespace ncad {
class HomeBannerWidget final : public QWidget {
public:
    explicit HomeBannerWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setObjectName(QStringLiteral("homeBanner"));
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.fillRect(rect(), theme::background());

        painter.setPen(QPen(theme::foreground(18), 1));
        for (int x = -40; x < width() + 80; x += 74) {
            painter.drawLine(x, 0, x + 48, height());
        }
        painter.drawEllipse(QRect(width() / 4, -38, 100, 92));
        painter.drawEllipse(QRect(width() * 3 / 4, -58, 132, 108));
        painter.drawRect(QRect(width() / 2 - 210, 8, 92, 54));
        painter.setPen(QPen(theme::foreground(65), 1));
        painter.drawLine(0, height() - 1, width(), height() - 1);
    }
};
} // namespace ncad
