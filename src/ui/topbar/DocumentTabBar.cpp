#include "ui/topbar/DocumentTabBar.h"
#include "ui_DocumentTabBar.h"
#include "ui_DocumentTabItem.h"

#include "ui/icons/TopBarIcons.h"

#include <QHBoxLayout>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QScrollBar>
#include <QPointer>
#include <QTimer>
#include <QStyle>

#include <QVariant>

namespace ncad {

namespace {

class DocumentTabItem final : public QWidget {
    Q_OBJECT
public:
    DocumentTabItem(const DocumentInfo &doc, bool active, bool showLock, QWidget *parent = nullptr)
        : QWidget(parent)
        , ui(std::make_unique<Ui::DocumentTabItem>())
        , m_docId(doc.id)
    {
        ui->setupUi(this);
        setAttribute(Qt::WA_StyledBackground, true);
        setProperty("active", active);
        style()->unpolish(this);
        style()->polish(this);

        if (showLock) {
            ui->lockIcon->setPixmap(icons::lock(active).pixmap(ui->lockIcon->property("artworkSize").toSize()));
            ui->lockIcon->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        } else {
            ui->lockIcon->hide();
        }

        const QString titleText = doc.dirty ? (doc.name + QStringLiteral(" *")) : doc.name;
        ui->docTabTitle->setText(ui->docTabTitle->fontMetrics().elidedText(titleText, Qt::ElideMiddle, 170));
        setToolTip(doc.filePath.isEmpty() ? titleText.toHtmlEscaped() : doc.filePath.toHtmlEscaped());
        ui->docTabTitle->setProperty("active", active);
        ui->docTabTitle->style()->unpolish(ui->docTabTitle);
        ui->docTabTitle->style()->polish(ui->docTabTitle);
        ui->docTabTitle->setAttribute(Qt::WA_TransparentForMouseEvents, true);

        ui->docTabClose->setIcon(icons::close(active));
        ui->docTabClose->setToolTip(QStringLiteral("Close %1").arg(doc.name));
        connect(ui->docTabClose, &QToolButton::clicked, this, [this]() {
            emit closeRequested(m_docId);
        });
    }

signals:
    void activated(const QString &docId);
    void closeRequested(const QString &docId);

protected:
    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Space) {
            emit activated(m_docId); event->accept(); return;
        }
        QWidget::keyPressEvent(event);
    }
    void mousePressEvent(QMouseEvent *event) override
    {
        if (event->button() == Qt::LeftButton) {
            emit activated(m_docId);
        }
        QWidget::mousePressEvent(event);
    }

private:
    std::unique_ptr<Ui::DocumentTabItem> ui;
    QString m_docId;
};

} // namespace

DocumentTabBar::DocumentTabBar(QWidget *parent)
    : QWidget(parent)
    , ui(std::make_unique<Ui::DocumentTabBar>())
{
    ui->setupUi(this);
    auto *bar = ui->tabsScroll->horizontalScrollBar();
    auto refresh = [this, bar]() {
        const bool overflow = bar->maximum() > bar->minimum();
        ui->scrollLeft->setVisible(overflow);
        ui->scrollRight->setVisible(overflow);
        ui->scrollLeft->setEnabled(bar->value() > bar->minimum());
        ui->scrollRight->setEnabled(bar->value() < bar->maximum());
    };
    connect(bar, &QScrollBar::rangeChanged, this, refresh);
    connect(bar, &QScrollBar::valueChanged, this, refresh);
    connect(ui->scrollLeft, &QToolButton::clicked, this, [bar]() { bar->setValue(bar->value() - 180); });
    connect(ui->scrollRight, &QToolButton::clicked, this, [bar]() { bar->setValue(bar->value() + 180); });
}

DocumentTabBar::~DocumentTabBar() = default;

void DocumentTabBar::setDocuments(const QVector<DocumentInfo> &docs, const QString &activeId)
{
    if (m_documents == docs && m_activeId == activeId) {
        return;
    }
    m_documents = docs;
    m_activeId = activeId;
    rebuildTabs();
}

void DocumentTabBar::rebuildTabs()
{
    while (QLayoutItem *item = ui->tabsLayout->takeAt(0)) {
        if (QWidget *w = item->widget()) {
            w->hide();
            w->deleteLater();
        }
        delete item;
    }

    QPointer<QWidget> activeTab;
    for (const auto &doc : m_documents) {
        const bool isActive = (doc.id == m_activeId);
        auto *tab = new DocumentTabItem(doc, isActive, false, ui->tabContents);
        if (isActive) activeTab = tab;
        connect(tab, &DocumentTabItem::activated, this, &DocumentTabBar::tabActivated);
        connect(tab, &DocumentTabItem::closeRequested, this, &DocumentTabBar::tabCloseRequested);
        ui->tabsLayout->addWidget(tab);
    }
    ui->tabsLayout->addStretch(1);
    if (activeTab) QTimer::singleShot(0, this, [this, activeTab]() {
        if (activeTab && activeTab->isVisible()) ui->tabsScroll->ensureWidgetVisible(activeTab, 0, 0);
    });
}

} // namespace ncad

#include "DocumentTabBar.moc"
