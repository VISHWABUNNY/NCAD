#include "ui/topbar/DocumentTabBar.h"
#include "ui_DocumentTabBar.h"
#include "ui_DocumentTabItem.h"

#include "ui/icons/TopBarIcons.h"

#include <QHBoxLayout>
#include <QMouseEvent>
#include <QStyle>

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
            ui->lockIcon->setPixmap(icons::lock(active ? QColor(0xa6, 0xaa, 0xb6) : QColor(0x76, 0x79, 0x82)).pixmap(11, 11));
            ui->lockIcon->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        } else {
            ui->lockIcon->hide();
        }

        const QString titleText = doc.dirty ? (doc.name + QStringLiteral(" *")) : doc.name;
        ui->docTabTitle->setText(titleText);
        ui->docTabTitle->setProperty("active", active);
        ui->docTabTitle->style()->unpolish(ui->docTabTitle);
        ui->docTabTitle->style()->polish(ui->docTabTitle);
        ui->docTabTitle->setAttribute(Qt::WA_TransparentForMouseEvents, true);

        ui->docTabClose->setIcon(icons::close(active ? QColor(0xa8, 0xac, 0xb8) : QColor(0x70, 0x73, 0x7c)));
        ui->docTabClose->setToolTip(QStringLiteral("Close %1").arg(doc.name));
        connect(ui->docTabClose, &QToolButton::clicked, this, [this]() {
            emit closeRequested(m_docId);
        });
    }

signals:
    void activated(const QString &docId);
    void closeRequested(const QString &docId);

protected:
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

    for (const auto &doc : m_documents) {
        const bool isActive = (doc.id == m_activeId);
        auto *tab = new DocumentTabItem(doc, isActive, true, this);
        connect(tab, &DocumentTabItem::activated, this, &DocumentTabBar::tabActivated);
        connect(tab, &DocumentTabItem::closeRequested, this, &DocumentTabBar::tabCloseRequested);
        ui->tabsLayout->addWidget(tab, 1);
    }
}

} // namespace ncad

#include "DocumentTabBar.moc"
