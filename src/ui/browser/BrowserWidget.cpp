#include "ui/browser/BrowserWidget.h"
#include "ui_BrowserRowWidget.h"
#include "ui_BrowserWidget.h"

#include "ui/icons/BrowserIcons.h"

#include <QMouseEvent>
#include <QStyle>
#include <functional>

#include <QVariant>

namespace ncad {

namespace {

struct RowSpec {
    int indent = 0;
    bool isRoot = false;
    bool selected = false;
    bool hasChevron = false;
    bool expanded = false;
    bool hasEye = false;
    bool eyeOpen = true;
    QIcon icon;
    QString label;
    bool showRadio = false;
    std::function<void()> onChevron;
    std::function<void()> onEye;
    std::function<void()> onClick;
    std::function<void()> onRadio;
    std::function<void(const QPoint &)> onContextMenu;
};

class BrowserRowWidget final : public QWidget {
    Q_OBJECT
public:
    explicit BrowserRowWidget(const RowSpec &spec, QWidget *parent = nullptr)
        : QWidget(parent)
        , ui(std::make_unique<Ui::BrowserRowWidget>())
        , m_onClick(spec.onClick)
        , m_onContextMenu(spec.onContextMenu)
    {
        ui->setupUi(this);
        ui->rowLineLayout->setContentsMargins(spec.indent, 0, 0, 0);

        ui->pillFrame->setAttribute(Qt::WA_StyledBackground, true);
        ui->pillFrame->setProperty("rootRow", spec.isRoot);
        ui->pillFrame->setProperty("selected", spec.selected);
        ui->pillFrame->style()->unpolish(ui->pillFrame);
        ui->pillFrame->style()->polish(ui->pillFrame);
        if (spec.onClick) {
            ui->pillFrame->setCursor(Qt::PointingHandCursor);
        }

        ui->chevBtn->setVisible(spec.hasChevron);
        ui->chevPlaceholder->setVisible(!spec.hasChevron);
        if (spec.hasChevron) {
            ui->chevBtn->setIcon(spec.expanded ? browser_icons::chevronDown() : browser_icons::chevronRight());
            connect(ui->chevBtn, &QToolButton::clicked, this, [cb = spec.onChevron]() {
                if (cb) cb();
            });
        }

        ui->eyeBtn->setVisible(spec.hasEye);
        if (spec.hasEye) {
            ui->eyeBtn->setIcon(spec.eyeOpen ? browser_icons::eyeOpen() : browser_icons::eyeClosed());
            ui->eyeBtn->setToolTip(spec.eyeOpen ? QStringLiteral("Hide") : QStringLiteral("Show"));
            connect(ui->eyeBtn, &QToolButton::clicked, this, [cb = spec.onEye]() {
                if (cb) cb();
            });
        }

        if (!spec.icon.isNull()) {
            ui->iconLbl->setPixmap(spec.icon.pixmap(ui->iconLbl->property("artworkSize").toSize()));
            ui->iconLbl->setAttribute(Qt::WA_TransparentForMouseEvents, true);
            ui->iconLbl->show();
        } else {
            ui->iconLbl->hide();
        }

        ui->textLbl->setText(spec.label);
        ui->textLbl->setProperty("rootRow", spec.isRoot);
        ui->textLbl->style()->unpolish(ui->textLbl);
        ui->textLbl->style()->polish(ui->textLbl);
        ui->textLbl->setAttribute(Qt::WA_TransparentForMouseEvents, true);

        ui->radioPill->setVisible(spec.showRadio);
        if (spec.showRadio) {
            connect(ui->radioPill, &QToolButton::clicked, this, [cb = spec.onRadio]() {
                if (cb) cb();
            });
        }
    }

protected:
    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton && m_onClick &&
            ui->pillFrame->geometry().contains(event->pos())) {
            m_onClick();
        } else if (event->button() == Qt::RightButton && m_onContextMenu &&
                   ui->pillFrame->geometry().contains(event->pos())) {
            m_onContextMenu(event->globalPosition().toPoint());
            return;
        }
        QWidget::mousePressEvent(event);
    }

private:
    std::unique_ptr<Ui::BrowserRowWidget> ui;
    std::function<void()> m_onClick;
    std::function<void(const QPoint &)> m_onContextMenu;
};

} // namespace

BrowserWidget::BrowserWidget(QWidget *parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::BrowserWidget>())
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground, true);

    m_expandedNodes.insert(QStringLiteral("root"));


    connect(ui->collapseSideButton, &QToolButton::clicked, this, &BrowserWidget::hideRequested);
    connect(ui->minimizeButton, &QToolButton::clicked, this, &BrowserWidget::toggleMinimized);

    rebuildRows();
}

BrowserWidget::~BrowserWidget() = default;

void BrowserWidget::setDocumentName(const QString &name, const QString &units)
{
    if (m_documentName == name && m_units == units) {
        return;
    }
    m_documentName = name;
    m_units = units.isEmpty() ? QStringLiteral("mm") : units;
    rebuildRows();
}

void BrowserWidget::setBodies(const QStringList &bodyNames, const QString &selectedBody)
{
    m_bodyNames = bodyNames;
    m_selectedBody = selectedBody;
    rebuildRows();
}

void BrowserWidget::setBodyVisibilities(const QHash<QString, bool> &visibilities)
{
    m_bodyVisibilities=visibilities;
    m_componentVisible=false;
    for(bool visible:visibilities)if(visible)m_componentVisible=true;
    rebuildRows();
}

void BrowserWidget::setSelectedBody(const QString &bodyName)
{
    if (m_selectedBody == bodyName) {
        return;
    }
    m_selectedBody = bodyName;
    rebuildRows();
}

void BrowserWidget::setPlaneVisibility(const PlaneVisibility &planes)
{
    if (m_planes == planes) {
        return;
    }
    m_planes = planes;
    rebuildRows();
}

void BrowserWidget::setAvailableHeight(int height)
{
    setMaximumHeight(qMax(24, height));
    refreshPreferredSize();
}

void BrowserWidget::refreshPreferredSize()
{
    ui->rowsLayout->activate();
    const int preferred = 24 + (m_minimized ? 0 : ui->browserRootLayout->spacing()
                                  + ui->rowsLayout->sizeHint().height());
    resize(width(), qMin(preferred, maximumHeight()));
    layout()->activate();
}

void BrowserWidget::toggleMinimized()
{
    m_minimized = !m_minimized;
    ui->rowsScroll->setVisible(!m_minimized);
    ui->minimizeButton->setIcon(m_minimized ? browser_icons::plus() : browser_icons::minus());
    refreshPreferredSize();
}

void BrowserWidget::toggleExpanded(const QString &nodeId)
{
    if (m_expandedNodes.contains(nodeId)) {
        m_expandedNodes.remove(nodeId);
    } else {
        m_expandedNodes.insert(nodeId);
    }
    rebuildRows();
}

void BrowserWidget::rebuildRows()
{
    QVBoxLayout *layout = ui->rowsLayout;
    while (QLayoutItem *item = layout->takeAt(0)) {
        if (QWidget *w = item->widget()) {
            w->hide(); // prevent removed rows painting over their replacements
            w->deleteLater();
        }
        delete item;
    }

    auto addRow = [&](const RowSpec &spec) {
        layout->addWidget(new BrowserRowWidget(spec, ui->rowsHost));
    };

    const bool rootExpanded = m_expandedNodes.contains(QStringLiteral("root"));
    addRow({
        0, true, false,
        true, rootExpanded,
        true, m_rootVisible,
        browser_icons::component(),
        QStringLiteral("%1 (1)").arg(m_documentName),
        true,
        [this]() { toggleExpanded(QStringLiteral("root")); },
        [this]() {
            m_rootVisible = !m_rootVisible;
            rebuildRows();
            emit statusHint(m_rootVisible ? QStringLiteral("Assembly visible") : QStringLiteral("Assembly hidden"));
        },
        [this]() { toggleExpanded(QStringLiteral("root")); },
        [this]() { emit statusHint(QStringLiteral("Active component: %1").arg(m_documentName)); },
        [this](const QPoint &gp) { emit contextMenuRequested(ContextTarget::Component, m_documentName, gp); }
    });

    if (!rootExpanded) {
        refreshPreferredSize();
        return;
    }

    // Document Settings
    const bool settingsOpen = m_expandedNodes.contains(QStringLiteral("settings"));
    addRow({
        14, false, false,
        true, settingsOpen,
        false, true,
        browser_icons::gear(),
        QStringLiteral("Document Settings"),
        false,
        [this]() { toggleExpanded(QStringLiteral("settings")); },
        nullptr,
        [this]() { toggleExpanded(QStringLiteral("settings")); },
        nullptr
    });
    if (settingsOpen) {
        addRow({
            32, false, false,
            false, false,
            false, true,
            QIcon(),
            QStringLiteral("Units: %1").arg(m_units),
            false, nullptr, nullptr, nullptr, nullptr
        });
    }

    // Named Views
    const bool viewsOpen = m_expandedNodes.contains(QStringLiteral("views"));
    addRow({
        14, false, false,
        true, viewsOpen,
        false, true,
        browser_icons::folder(),
        QStringLiteral("Named Views"),
        false,
        [this]() { toggleExpanded(QStringLiteral("views")); },
        nullptr,
        [this]() { toggleExpanded(QStringLiteral("views")); },
        nullptr
    });
    if (viewsOpen) {
        const QVector<QPair<QString, ViewPreset>> views = {
            {QStringLiteral("Front"), ViewPreset::Front},
            {QStringLiteral("Top"), ViewPreset::Top},
            {QStringLiteral("Right"), ViewPreset::Right},
            {QStringLiteral("Iso"), ViewPreset::Iso}
        };
        for (const auto &v : views) {
            const ViewPreset preset = v.second;
            addRow({
                32, false, false,
                false, false,
                false, true,
                browser_icons::view(),
                v.first,
                false, nullptr, nullptr,
                [this, preset]() { emit viewPresetRequested(preset); },
                nullptr
            });
        }
    }

    // Origin
    const bool originOpen = m_expandedNodes.contains(QStringLiteral("origin"));
    const bool anyPlaneVisible = m_planes.xy || m_planes.yz || m_planes.xz;
    addRow({
        14, false, false,
        true, originOpen,
        true, anyPlaneVisible,
        browser_icons::folder(),
        QStringLiteral("Origin"),
        false,
        [this]() { toggleExpanded(QStringLiteral("origin")); },
        [this, anyPlaneVisible]() { emit originFolderVisibilityToggled(!anyPlaneVisible); },
        [this]() { toggleExpanded(QStringLiteral("origin")); },
        nullptr
    });
    if (originOpen) {
        const QVector<QPair<QString, bool>> planes = {
            {QStringLiteral("XY"), m_planes.xy},
            {QStringLiteral("YZ"), m_planes.yz},
            {QStringLiteral("XZ"), m_planes.xz}
        };
        for (const auto &pl : planes) {
            const QString planeName = pl.first;
            addRow({
                32, false, false,
                false, false,
                true, pl.second,
                browser_icons::plane(),
                planeName,
                false, nullptr,
                [this, planeName]() { emit planeVisibilityToggled(planeName); },
                [this, planeName]() { emit planeVisibilityToggled(planeName); },
                nullptr
            });
        }
    }

    // Canvases
    const bool canvasesOpen = m_expandedNodes.contains(QStringLiteral("canvases"));
    addRow({
        14, false, false,
        true, canvasesOpen,
        true, m_canvasesVisible,
        browser_icons::folder(),
        QStringLiteral("Canvases"),
        false,
        [this]() { toggleExpanded(QStringLiteral("canvases")); },
        [this]() {
            m_canvasesVisible = !m_canvasesVisible;
            rebuildRows();
        },
        [this]() { toggleExpanded(QStringLiteral("canvases")); },
        nullptr
    });

    // Sketches
    const bool sketchesOpen = m_expandedNodes.contains(QStringLiteral("sketches"));
    addRow({
        14, false, false,
        true, sketchesOpen,
        true, m_sketchesVisible,
        browser_icons::folder(),
        QStringLiteral("Sketches"),
        false,
        [this]() { toggleExpanded(QStringLiteral("sketches")); },
        [this]() {
            m_sketchesVisible = !m_sketchesVisible;
            rebuildRows();
        },
        [this]() { toggleExpanded(QStringLiteral("sketches")); },
        nullptr,
        [this](const QPoint &gp) { emit contextMenuRequested(ContextTarget::Sketch, QStringLiteral("Sketches"), gp); }
    });

    // Component instance (expands to Bodies)
    const bool compOpen = m_expandedNodes.contains(QStringLiteral("component"));
    const QString compName = QStringLiteral("%1:1").arg(m_documentName);
    addRow({
        14, false, false,
        true, compOpen,
        true, m_componentVisible,
        browser_icons::component(),
        compName,
        false,
        [this]() { toggleExpanded(QStringLiteral("component")); },
        [this]() {
            emit allBodiesVisibilityToggled(!m_componentVisible);
        },
        [this]() { toggleExpanded(QStringLiteral("component")); },
        nullptr,
        [this, compName](const QPoint &gp) { emit contextMenuRequested(ContextTarget::Component, compName, gp); }
    });
    if (compOpen) {
        for (const QString &body : m_bodyNames) {
            addRow({
                32, false, body == m_selectedBody,
                false, false,
                true, m_bodyVisibilities.value(body, true),
                browser_icons::bodyCube(),
                body,
                false, nullptr,
                [this, body]() { emit bodyVisibilityToggled(body, !m_bodyVisibilities.value(body, true)); },
                [this, body]() { emit bodySelected(body); },
                nullptr,
                [this, body](const QPoint &gp) {
                    emit bodySelected(body);
                    emit contextMenuRequested(ContextTarget::Body, body, gp);
                }
            });
        }
    }

    refreshPreferredSize();
}

} // namespace ncad

#include "BrowserWidget.moc"
