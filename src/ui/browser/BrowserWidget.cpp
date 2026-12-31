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
    ui->rowsScroll->setAutoFillBackground(false);
    ui->rowsScroll->viewport()->setAutoFillBackground(false);
    ui->rowsHost->setAutoFillBackground(false);

    m_expandedNodes.insert(QStringLiteral("root"));
    m_expandedNodes.insert(QStringLiteral("bodies"));
    m_expandedNodes.insert(QStringLiteral("components"));
    m_expandedNodes.insert(QStringLiteral("sheets"));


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

void BrowserWidget::setDocumentContext(const DocumentInfo &doc,
                                       const QVector<ComponentOccurrence> &components,
                                       const QString &activeComponentId,
                                       const QVector<JointInfo> &joints,
                                       const QVector<SketchInfo> &sketches,
                                       const QVector<DrawingSheetInfo> &sheets,
                                       const QString &activeSheetId,
                                       const QStringList &contactSets,
                                       const QStringList &motionStudies,
                                       const QStringList &constructionItems,
                                       const QStringList &analyses)
{
    m_documentName = doc.name;
    m_units = doc.units.isEmpty() ? QStringLiteral("mm") : doc.units;
    m_designType = designTypeFromString(doc.designType);
    m_referencedDesignName = doc.referencedDesignName;
    m_components = components;
    m_activeComponentId = activeComponentId;
    m_joints = joints;
    m_sketches = sketches;
    m_drawingSheets = sheets;
    m_activeSheetId = activeSheetId;
    m_contactSets = contactSets;
    m_motionStudies = motionStudies;
    m_constructionItems = constructionItems;
    m_analyses = analyses;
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

void BrowserWidget::setBodyComponentMap(const QHash<QString, QString> &bodyComponentIds)
{
    m_bodyComponentIds = bodyComponentIds;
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
    ui->rowsLayout->invalidate();
    ui->rowsLayout->activate();
    ui->rowsHost->updateGeometry();
    const int contentHeight = qMax(ui->rowsLayout->sizeHint().height(),
                                   ui->rowsHost->sizeHint().height());
    const int preferred = 24 + (m_minimized ? 0 : ui->browserRootLayout->spacing() + contentHeight);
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

    auto addBodyRows = [&](int indent, const QStringList &bodies) {
        for (const QString &body : bodies) {
            addRow({
                indent, false, body == m_selectedBody,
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
    };

    const bool isDrawing = (m_designType == DesignType::Drawing);
    const bool rootExpanded = m_expandedNodes.contains(QStringLiteral("root"));
    const QString rootLabel = m_designType == DesignType::Assembly
        ? QStringLiteral("%1 (Assembly)").arg(m_documentName)
        : (m_designType == DesignType::Hybrid
               ? QStringLiteral("%1 (Hybrid)").arg(m_documentName)
               : (isDrawing ? QStringLiteral("%1 (Drawing)").arg(m_documentName) : m_documentName));
    addRow({
        0, true, false,
        true, rootExpanded,
        !isDrawing, m_rootVisible,
        browser_icons::component(),
        rootLabel,
        !isDrawing,
        [this]() { toggleExpanded(QStringLiteral("root")); },
        [this]() {
            m_rootVisible = !m_rootVisible;
            rebuildRows();
            emit statusHint(m_rootVisible ? QStringLiteral("Design visible") : QStringLiteral("Design hidden"));
        },
        [this]() { toggleExpanded(QStringLiteral("root")); },
        [this]() { emit statusHint(QStringLiteral("Active document: %1 (%2)").arg(m_documentName, designTypeToString(m_designType))); },
        [this](const QPoint &gp) { emit contextMenuRequested(ContextTarget::Component, m_documentName, gp); }
    });

    if (!rootExpanded) {
        refreshPreferredSize();
        return;
    }

    // Shared Document Settings across all 4 design types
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
            32, false, false, false, false, false, true, QIcon(),
            QStringLiteral("Units: %1").arg(m_units),
            false, nullptr, nullptr, nullptr, nullptr
        });
        addRow({
            32, false, false, false, false, false, true, QIcon(),
            QStringLiteral("Design Type: %1").arg(designTypeToString(m_designType)),
            false, nullptr, nullptr, nullptr, nullptr
        });
        if (m_designType == DesignType::Part) {
            addRow({
                32, false, false, false, false, false, true, browser_icons::gear(),
                QStringLiteral("Convert to Hybrid Design…"),
                false, nullptr, nullptr,
                [this]() { emit convertDesignTypeRequested(QStringLiteral("Hybrid Design")); },
                nullptr
            });
            addRow({
                32, false, false, false, false, false, true, browser_icons::gear(),
                QStringLiteral("Convert to Assembly Design…"),
                false, nullptr, nullptr,
                [this]() { emit convertDesignTypeRequested(QStringLiteral("Assembly Design")); },
                nullptr
            });
        } else if (m_designType == DesignType::Assembly) {
            addRow({
                32, false, false, false, false, false, true, browser_icons::gear(),
                QStringLiteral("Convert to Hybrid Design…"),
                false, nullptr, nullptr,
                [this]() { emit convertDesignTypeRequested(QStringLiteral("Hybrid Design")); },
                nullptr
            });
            addRow({
                32, false, false, false, false, false, true, browser_icons::gear(),
                QStringLiteral("Convert to Part Design…"),
                false, nullptr, nullptr,
                [this]() { emit convertDesignTypeRequested(QStringLiteral("Part Design")); },
                nullptr
            });
        } else if (m_designType == DesignType::Hybrid) {
            addRow({
                32, false, false, false, false, false, true, browser_icons::gear(),
                QStringLiteral("Convert to Assembly Design…"),
                false, nullptr, nullptr,
                [this]() { emit convertDesignTypeRequested(QStringLiteral("Assembly Design")); },
                nullptr
            });
            addRow({
                32, false, false, false, false, false, true, browser_icons::gear(),
                QStringLiteral("Convert to Part Design…"),
                false, nullptr, nullptr,
                [this]() { emit convertDesignTypeRequested(QStringLiteral("Part Design")); },
                nullptr
            });
        }
        if (!isDrawing) {
            addRow({
                32, false, false, false, false, false, true, browser_icons::view(),
                QStringLiteral("Create Linked Drawing…"),
                false, nullptr, nullptr,
                [this]() { emit createLinkedDrawingRequested(); },
                nullptr
            });
        } else {
            QString stdName = QStringLiteral("ISO");
            QString paper = QStringLiteral("A3");
            for (const auto &sh : m_drawingSheets) {
                if (sh.id == m_activeSheetId || m_activeSheetId.isEmpty()) {
                    stdName = sh.standard;
                    paper = sh.paperSize;
                    break;
                }
            }
            addRow({
                32, false, false, false, false, false, true, QIcon(),
                QStringLiteral("Standard: %1  |  Sheet: %2").arg(stdName, paper),
                false, nullptr, nullptr, nullptr, nullptr
            });
        }
    }

    if (isDrawing) {
        // Drawing Browser tree: Sheets -> Sheet Settings, Border, Title Block,
        // Drawing Sketches, Design References, Views, Parts List
        for (const auto &sheet : m_drawingSheets) {
            const QString sid = sheet.id;
            const QString sheetKey = QStringLiteral("sheet:%1").arg(sid);
            const bool sheetOpen = m_expandedNodes.contains(sheetKey) || sid == m_activeSheetId;
            addRow({
                14, false, sid == m_activeSheetId,
                true, sheetOpen,
                false, true,
                browser_icons::view(),
                QStringLiteral("%1 (%2)").arg(sheet.name, sheet.paperSize),
                true,
                [this, sheetKey]() { toggleExpanded(sheetKey); },
                nullptr,
                [this, sid]() { emit activeDrawingSheetRequested(sid); },
                [this, sid]() { emit activeDrawingSheetRequested(sid); }
            });
            if (sheetOpen) {
                addRow({
                    32, false, false, false, false, false, true, browser_icons::gear(),
                    QStringLiteral("Sheet Settings (%1)").arg(sheet.paperSize),
                    false, nullptr, nullptr, nullptr, nullptr
                });
                addRow({
                    32, false, false, false, false, false, true, browser_icons::folder(),
                    QStringLiteral("Border"),
                    false, nullptr, nullptr, nullptr, nullptr
                });
                addRow({
                    32, false, false, false, false, false, true, browser_icons::folder(),
                    QStringLiteral("Title Block (%1)").arg(sheet.standard),
                    false, nullptr, nullptr, nullptr, nullptr
                });
                addRow({
                    32, false, false, false, false, true, m_sketchesVisible, browser_icons::folder(),
                    QStringLiteral("Drawing Sketches (%1)").arg(m_sketches.size()),
                    false, nullptr, nullptr, nullptr, nullptr
                });
                const QString refLabel = m_referencedDesignName.isEmpty()
                    ? QStringLiteral("Design References")
                    : QStringLiteral("Design References: %1").arg(m_referencedDesignName);
                addRow({
                    32, false, false, false, false, false, true, browser_icons::component(),
                    refLabel,
                    false, nullptr, nullptr, nullptr, nullptr
                });
                for (const QString &vw : sheet.views) {
                    addRow({
                        32, false, false, false, false, false, true, browser_icons::view(),
                        vw,
                        false, nullptr, nullptr, nullptr, nullptr
                    });
                }
                addRow({
                    32, false, false, false, false, false, true, browser_icons::folder(),
                    QStringLiteral("Parts List"),
                    false, nullptr, nullptr, nullptr, nullptr
                });
            }
        }
        if (!m_bodyNames.isEmpty()) {
            const bool refsOpen = m_expandedNodes.contains(QStringLiteral("references"));
            addRow({
                14, false, false,
                true, refsOpen,
                false, true,
                browser_icons::folder(),
                QStringLiteral("Drawing Geometry (%1)").arg(m_bodyNames.size()),
                false,
                [this]() { toggleExpanded(QStringLiteral("references")); },
                nullptr,
                [this]() { toggleExpanded(QStringLiteral("references")); },
                nullptr
            });
            if (refsOpen) addBodyRows(32, m_bodyNames);
        }

        refreshPreferredSize();
        return;
    }

    // Shared 3D Nodes: Named Views & Origin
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

    // Part & Hybrid: top-level Bodies folder
    if (m_designType == DesignType::Part || m_designType == DesignType::Hybrid) {
        QStringList topBodies;
        for (const QString &b : m_bodyNames) {
            if (m_designType == DesignType::Part || m_bodyComponentIds.value(b).isEmpty()) {
                topBodies.append(b);
            }
        }
        const bool bodiesOpen = m_expandedNodes.contains(QStringLiteral("bodies"));
        addRow({
            14, false, false,
            true, bodiesOpen,
            true, m_componentVisible,
            browser_icons::folder(),
            QStringLiteral("Bodies (%1)").arg(topBodies.size()),
            false,
            [this]() { toggleExpanded(QStringLiteral("bodies")); },
            [this]() { emit allBodiesVisibilityToggled(!m_componentVisible); },
            [this]() { toggleExpanded(QStringLiteral("bodies")); },
            nullptr
        });
        if (bodiesOpen) {
            addBodyRows(32, topBodies);
        }
    }

    // Part & Hybrid: Sketches & Construction
    if (m_designType == DesignType::Part || m_designType == DesignType::Hybrid) {
        const bool sketchesOpen = m_expandedNodes.contains(QStringLiteral("sketches"));
        addRow({
            14, false, false,
            true, sketchesOpen,
            true, m_sketchesVisible,
            browser_icons::folder(),
            QStringLiteral("Sketches (%1)").arg(m_sketches.size()),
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
        if (sketchesOpen) {
            for (const auto &sk : m_sketches) {
                addRow({
                    32, false, false, false, false, true, sk.visible,
                    browser_icons::plane(),
                    QStringLiteral("%1 (%2)").arg(sk.name, sk.plane),
                    false, nullptr, nullptr, nullptr, nullptr,
                    [this, sk](const QPoint &gp) { emit contextMenuRequested(ContextTarget::Sketch, sk.name, gp); }
                });
            }
        }

        const bool constrOpen = m_expandedNodes.contains(QStringLiteral("construction"));
        addRow({
            14, false, false,
            true, constrOpen,
            false, true,
            browser_icons::folder(),
            QStringLiteral("Construction (%1)").arg(m_constructionItems.size()),
            false,
            [this]() { toggleExpanded(QStringLiteral("construction")); },
            nullptr,
            [this]() { toggleExpanded(QStringLiteral("construction")); },
            nullptr
        });
        if (constrOpen) {
            for (const QString &item : m_constructionItems) {
                addRow({
                    32, false, false, false, false, false, true,
                    browser_icons::plane(), item, false, nullptr, nullptr, nullptr, nullptr
                });
            }
        }
    }

    // Assembly & Hybrid: Joints, Contact Sets, Motion Studies, and Components
    if (m_designType == DesignType::Assembly || m_designType == DesignType::Hybrid) {
        const bool jointsOpen = m_expandedNodes.contains(QStringLiteral("joints"));
        addRow({
            14, false, false,
            true, jointsOpen,
            false, true,
            browser_icons::folder(),
            QStringLiteral("Joints (%1)").arg(m_joints.size()),
            false,
            [this]() { toggleExpanded(QStringLiteral("joints")); },
            nullptr,
            [this]() { toggleExpanded(QStringLiteral("joints")); },
            nullptr
        });
        if (jointsOpen) {
            for (const auto &j : m_joints) {
                addRow({
                    32, false, false, false, false, false, true,
                    browser_icons::gear(),
                    QStringLiteral("%1 (%2)").arg(j.name, j.type),
                    false, nullptr, nullptr, nullptr, nullptr
                });
            }
        }

        const bool contactsOpen = m_expandedNodes.contains(QStringLiteral("contacts"));
        addRow({
            14, false, false,
            true, contactsOpen,
            false, true,
            browser_icons::folder(),
            QStringLiteral("Contact Sets (%1)").arg(m_contactSets.size()),
            false,
            [this]() { toggleExpanded(QStringLiteral("contacts")); },
            nullptr,
            [this]() { toggleExpanded(QStringLiteral("contacts")); },
            nullptr
        });
        if (contactsOpen) {
            for (const QString &cs : m_contactSets) {
                addRow({32, false, false, false, false, false, true, browser_icons::gear(), cs, false, nullptr, nullptr, nullptr, nullptr});
            }
        }

        const bool motionOpen = m_expandedNodes.contains(QStringLiteral("motion"));
        addRow({
            14, false, false,
            true, motionOpen,
            false, true,
            browser_icons::folder(),
            QStringLiteral("Motion Studies (%1)").arg(m_motionStudies.size()),
            false,
            [this]() { toggleExpanded(QStringLiteral("motion")); },
            nullptr,
            [this]() { toggleExpanded(QStringLiteral("motion")); },
            nullptr
        });
        if (motionOpen) {
            for (const QString &ms : m_motionStudies) {
                addRow({32, false, false, false, false, false, true, browser_icons::view(), ms, false, nullptr, nullptr, nullptr, nullptr});
            }
        }

        for (const auto &comp : m_components) {
            const QString cid = comp.id;
            const QString compKey = QStringLiteral("comp:%1").arg(cid);
            const bool compOpen = m_expandedNodes.contains(compKey);
            QStringList compBodies;
            for (const QString &b : m_bodyNames) {
                if (m_bodyComponentIds.value(b) == cid) {
                    compBodies.append(b);
                }
            }
            const QString tag = comp.external ? QStringLiteral(" [External]") : QString();
            addRow({
                14, false, cid == m_activeComponentId,
                true, compOpen,
                true, comp.visible,
                browser_icons::component(),
                comp.name + tag,
                true,
                [this, compKey]() { toggleExpanded(compKey); },
                [this, cid, vis = comp.visible]() { emit componentVisibilityToggled(cid, !vis); },
                [this, cid]() { emit activeComponentRequested(cid); },
                [this, cid]() { emit activeComponentRequested(cid); },
                [this, cname = comp.name](const QPoint &gp) {
                    emit contextMenuRequested(ContextTarget::Component, cname, gp);
                }
            });
            if (compOpen) {
                addBodyRows(32, compBodies);
            }
        }
        if (m_designType == DesignType::Assembly) {
            QStringList unassigned;
            for (const QString &b : m_bodyNames) {
                if (m_bodyComponentIds.value(b).isEmpty()) unassigned.append(b);
            }
            addBodyRows(14, unassigned);
        }
    }

    // Part & Hybrid: Analysis
    if (m_designType == DesignType::Part || m_designType == DesignType::Hybrid) {
        const bool analysisOpen = m_expandedNodes.contains(QStringLiteral("analysis"));
        addRow({
            14, false, false,
            true, analysisOpen,
            false, true,
            browser_icons::folder(),
            QStringLiteral("Analysis (%1)").arg(m_analyses.size()),
            false,
            [this]() { toggleExpanded(QStringLiteral("analysis")); },
            nullptr,
            [this]() { toggleExpanded(QStringLiteral("analysis")); },
            nullptr
        });
        if (analysisOpen) {
            for (const QString &a : m_analyses) {
                addRow({
                    32, false, false, false, false, false, true,
                    browser_icons::view(), a, false, nullptr, nullptr, nullptr, nullptr
                });
            }
        }
    }

    refreshPreferredSize();
}

} // namespace ncad

#include "BrowserWidget.moc"
