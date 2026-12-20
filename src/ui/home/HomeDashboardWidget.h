#pragma once

#include "core/Types.h"

#include <QWidget>
#include <QVector>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QStackedWidget;
class QTableWidget;
class QToolButton;

namespace ncad {

class HomeDashboardWidget final : public QWidget {
    Q_OBJECT
public:
    explicit HomeDashboardWidget(QWidget *parent = nullptr);

    void setRecentDocuments(const QVector<DocumentInfo> &documents, const QString &activeDocumentId);
    void setStatusMessage(const QString &message);
    void setUndoRedoEnabled(bool canUndo, bool canRedo);

signals:
    void newDesignRequested();
    void newAssemblyRequested();
    void openDesignRequested();
    void saveRequested();
    void undoRequested();
    void redoRequested();
    void refreshRequested();
    void documentRequested(const QString &documentId);

private:
    void filterRecentDocuments(const QString &query);

    QLineEdit *m_searchField = nullptr;
    QLineEdit *m_recentSearchField = nullptr;
    QTableWidget *m_recentTable = nullptr;
    QListWidget *m_recentGrid = nullptr;
    QStackedWidget *m_recentViews = nullptr;
    QComboBox *m_filterCombo = nullptr;
    QLabel *m_emptyState = nullptr;
    QLabel *m_statusMessage = nullptr;
    QLabel *m_recentCount = nullptr;
    QToolButton *m_listViewButton = nullptr;
    QToolButton *m_gridViewButton = nullptr;
    QToolButton *m_undoButton = nullptr;
    QToolButton *m_redoButton = nullptr;
    QPushButton *m_continueCardButton = nullptr;
    QVector<DocumentInfo> m_documents;
    QString m_activeDocumentId;
};

} // namespace ncad
