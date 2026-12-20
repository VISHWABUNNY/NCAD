#pragma once
#include <QWidget>
#include <QPainter>
#include <QLinearGradient>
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
        QLinearGradient background(rect().topLeft(), rect().bottomRight());
        background.setColorAt(0.0, QColor(QStringLiteral("#53617a")));
        background.setColorAt(1.0, QColor(QStringLiteral("#424f65")));
        painter.fillRect(rect(), background);

        painter.setPen(QPen(QColor(215, 225, 241, 18), 1));
        for (int x = -40; x < width() + 80; x += 74) {
            painter.drawLine(x, 0, x + 48, height());
        }
        painter.drawEllipse(QRect(width() / 4, -38, 100, 92));
        painter.drawEllipse(QRect(width() * 3 / 4, -58, 132, 108));
        painter.drawRect(QRect(width() / 2 - 210, 8, 92, 54));
        painter.setPen(QPen(QColor(QStringLiteral("#59677b")), 1));
        painter.drawLine(0, height() - 1, width(), height() - 1);
    }
};
} // namespace ncad
