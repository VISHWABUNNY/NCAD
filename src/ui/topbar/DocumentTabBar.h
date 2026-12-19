#pragma once

#include "core/Types.h"

#include <QVector>
#include <QWidget>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class DocumentTabBar;
}
QT_END_NAMESPACE

namespace ncad {

// Fusion-style horizontal document tab strip backed by DocumentTabBar.ui and
// DocumentTabItem.ui. Pure frontend widget: emits tab intents and reflects
// document state supplied by HeaderController / IDocumentService.
class DocumentTabBar final : public QWidget {
    Q_OBJECT
public:
    explicit DocumentTabBar(QWidget *parent = nullptr);
    ~DocumentTabBar() override;

    void setDocuments(const QVector<DocumentInfo> &docs, const QString &activeId);

signals:
    void tabActivated(const QString &documentId);
    void tabCloseRequested(const QString &documentId);

private:
    void rebuildTabs();

    std::unique_ptr<Ui::DocumentTabBar> ui;
    QVector<DocumentInfo> m_documents;
    QString m_activeId;
};

} // namespace ncad
