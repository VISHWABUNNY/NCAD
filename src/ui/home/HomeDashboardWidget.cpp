#include "ui/home/HomeDashboardWidget.h"
#include "ui_HomeDashboardWidget.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QHeaderView>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListView>
#include <QPushButton>
#include <QSize>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolButton>

namespace ncad {

HomeDashboardWidget::HomeDashboardWidget(QWidget *parent)
    : QWidget(parent)
{
    Ui::HomeDashboardWidget form;
    form.setupUi(this);

    m_searchField = form.searchField;
    m_recentSearchField = form.recentSearchField;
    m_recentTable = form.recentTable;
    m_recentGrid = form.recentGrid;
    m_recentViews = form.recentViews;
    m_filterCombo = form.recentFilter;
    m_emptyState = form.emptyState;
    m_statusMessage = form.statusMessage;
    m_recentCount = form.recentCount;
    m_listViewButton = form.listViewButton;
    m_gridViewButton = form.gridViewButton;
    m_continueCardButton = form.continueCardButton;
    // Item data are application filter keys, independent of the Designer labels.
    m_filterCombo->setItemData(0, QStringLiteral("all"));
    m_filterCombo->setItemData(1, QStringLiteral("current"));
    m_filterCombo->setItemData(2, QStringLiteral("unsaved"));
    // Qt Designer has no per-section resize-mode property.
    m_recentTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_recentTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_recentTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_recentTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_recentTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);

    connect(form.openButton, &QPushButton::clicked, this, &HomeDashboardWidget::openDesignRequested);
    connect(form.newButton, &QPushButton::clicked, this, &HomeDashboardWidget::newDesignRequested);
    connect(form.newAction, &QPushButton::clicked, this, &HomeDashboardWidget::newDesignRequested);
    connect(form.workspaceAction, &QPushButton::clicked, this, &HomeDashboardWidget::newDesignRequested);
    connect(form.assemblyAction, &QPushButton::clicked, this, &HomeDashboardWidget::newAssemblyRequested);
    connect(form.openAction, &QPushButton::clicked, this, &HomeDashboardWidget::openDesignRequested);
    connect(form.uploadAction, &QPushButton::clicked, this, &HomeDashboardWidget::importDesignRequested);
    connect(form.projectsButton, &QPushButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Project storage is not connected in this preview."));
    });
    connect(form.samplesButton, &QPushButton::clicked, this, [this]() {
        setStatusMessage(QStringLiteral("Sample designs are not available in this preview."));
    });
    connect(m_continueCardButton, &QPushButton::clicked, this, [this]() {
        if (!m_activeDocumentId.isEmpty()) {
            emit documentRequested(m_activeDocumentId);
        }
    });
    connect(form.bannerSearchButton, &QPushButton::clicked, this, [this]() {
        m_recentTable->setFocus(Qt::OtherFocusReason);
    });
    connect(m_searchField, &QLineEdit::textChanged, this, [this](const QString &text) {
        if (m_recentSearchField->text() != text) {
            const QSignalBlocker blocker(m_recentSearchField);
            m_recentSearchField->setText(text);
        }
        filterRecentDocuments(text);
    });
    connect(m_recentSearchField, &QLineEdit::textChanged, this, [this](const QString &text) {
        if (m_searchField->text() != text) {
            const QSignalBlocker blocker(m_searchField);
            m_searchField->setText(text);
        }
        filterRecentDocuments(text);
    });
    connect(m_filterCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this]() {
        filterRecentDocuments(m_recentSearchField->text());
    });
    connect(m_listViewButton, &QToolButton::clicked, this, [this]() {
        filterRecentDocuments(m_recentSearchField->text());
    });
    connect(m_gridViewButton, &QToolButton::clicked, this, [this]() {
        filterRecentDocuments(m_recentSearchField->text());
    });
    connect(form.refreshButton, &QToolButton::clicked, this, &HomeDashboardWidget::refreshRequested);
    connect(m_recentTable, &QTableWidget::cellDoubleClicked, this, [this](int row, int) {
        const QTableWidgetItem *item = m_recentTable->item(row, 0);
        if (item) {
            emit documentRequested(item->data(Qt::UserRole).toString());
        }
    });
    connect(m_recentGrid, &QListWidget::itemDoubleClicked, this, [this](const QListWidgetItem *item) {
        emit documentRequested(item->data(Qt::UserRole).toString());
    });
}

void HomeDashboardWidget::setRecentDocuments(const QVector<DocumentInfo> &documents,
                                             const QString &activeDocumentId)
{
    m_documents = documents;
    m_activeDocumentId = activeDocumentId;
    m_continueCardButton->setEnabled(!m_activeDocumentId.isEmpty());
    m_recentTable->setRowCount(m_documents.size());
    m_recentGrid->clear();

    for (int row = 0; row < m_documents.size(); ++row) {
        const DocumentInfo &document = m_documents.at(row);
        const QString status = document.id == m_activeDocumentId
            ? (document.dirty ? QStringLiteral("Current / Unsaved") : QStringLiteral("Current"))
            : (document.dirty ? QStringLiteral("Unsaved") : QStringLiteral("Open"));

        auto *nameItem = new QTableWidgetItem(document.name);
        nameItem->setData(Qt::UserRole, document.id);
        m_recentTable->setItem(row, 0, nameItem);
        m_recentTable->setItem(row, 1, new QTableWidgetItem(document.designType));
        m_recentTable->setItem(row, 2, new QTableWidgetItem(document.filePath.isEmpty() ? QStringLiteral("Unsaved project") : document.filePath));
        m_recentTable->setItem(row, 3, new QTableWidgetItem(document.units));
        m_recentTable->setItem(row, 4, new QTableWidgetItem(status));

        QString iconPath = QStringLiteral(":/ui-art/home_part.png");
        if (document.designType == QStringLiteral("Assembly Design")) {
            iconPath = QStringLiteral(":/ui-art/home_assembly.png");
        } else if (document.designType == QStringLiteral("Hybrid Design")) {
            iconPath = QStringLiteral(":/ui-art/design_hybrid.png");
        } else if (document.designType == QStringLiteral("Drawing")) {
            iconPath = QStringLiteral(":/ui-art/design_drawing.png");
        }
        auto *gridItem = new QListWidgetItem(QIcon(iconPath), document.name);
        gridItem->setData(Qt::UserRole, document.id);
        gridItem->setData(Qt::UserRole + 1,
                          QStringLiteral("%1 %2 %3 %4 %5")
                              .arg(document.name, document.designType, document.units,
                                   document.filePath.isEmpty() ? QStringLiteral("Unsaved project") : document.filePath, status));
        gridItem->setData(Qt::UserRole + 2, status);
        gridItem->setToolTip(QStringLiteral("%1\n%2 | %3").arg(document.name, document.designType, document.units));
        m_recentGrid->addItem(gridItem);
    }

    filterRecentDocuments(m_recentSearchField->text());
}

void HomeDashboardWidget::setStatusMessage(const QString &message)
{
    m_statusMessage->setText(message);
    m_statusMessage->setVisible(!message.isEmpty());
}

void HomeDashboardWidget::filterRecentDocuments(const QString &query)
{
    const QString filter = m_filterCombo->currentData().toString();
    int visibleRows = 0;

    for (int row = 0; row < m_recentTable->rowCount(); ++row) {
        QString searchableText;
        for (int column = 0; column < m_recentTable->columnCount(); ++column) {
            const QTableWidgetItem *item = m_recentTable->item(row, column);
            if (item) {
                searchableText += item->text() + QLatin1Char(' ');
            }
        }
        const QString status = m_recentTable->item(row, 4)->text();
        const bool matchesFilter = filter == QStringLiteral("all")
            || (filter == QStringLiteral("current") && status.contains(QStringLiteral("Current")))
            || (filter == QStringLiteral("unsaved") && status.contains(QStringLiteral("Unsaved")));
        const bool matches = matchesFilter && (query.isEmpty()
            || searchableText.contains(query, Qt::CaseInsensitive));
        m_recentTable->setRowHidden(row, !matches);
        m_recentGrid->item(row)->setHidden(!matches);
        if (matches) {
            ++visibleRows;
        }
    }

    m_recentCount->setText(m_documents.size() == 1
        ? QStringLiteral("1 design in this session")
        : QStringLiteral("%1 designs in this session").arg(m_documents.size()));
    if (visibleRows == 0) {
        m_emptyState->setText(m_documents.isEmpty()
            ? QStringLiteral("No recent designs yet. Create a new design to get started.")
            : QStringLiteral("No designs match your search or filter."));
        m_recentViews->setCurrentWidget(m_emptyState);
    } else if (m_gridViewButton->isChecked()) {
        m_recentViews->setCurrentWidget(m_recentGrid);
    } else {
        m_recentViews->setCurrentWidget(m_recentTable);
    }
}

} // namespace ncad
