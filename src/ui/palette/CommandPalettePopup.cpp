#include "ui/palette/CommandPalettePopup.h"

#include "ui/ribbon/Section3Catalog.h"
#include "ui_CommandFieldCheckRow.h"
#include "ui_CommandFieldChoiceRow.h"
#include "ui_CommandFieldTextRow.h"
#include "ui_CommandPopupWidget.h"
#include "ui_CommandSearchPopupWidget.h"
#include "ui_PreferencesPopupWidget.h"
#include "ui_SketchPaletteWidget.h"

#include <QCompleter>
#include <QPushButton>

namespace ncad {

namespace {

bool looksLikeToggle(const QString &label)
{
    const QString l = label.toLower();
    return l.startsWith(QStringLiteral("show ")) || l.startsWith(QStringLiteral("keep ")) ||
           l.startsWith(QStringLiteral("preserve ")) || l.startsWith(QStringLiteral("enable ")) ||
           l.startsWith(QStringLiteral("allow ")) || l.startsWith(QStringLiteral("hide ")) ||
           l.startsWith(QStringLiteral("create copy")) || l.startsWith(QStringLiteral("flip")) ||
           l.startsWith(QStringLiteral("closed ")) || l.startsWith(QStringLiteral("suppress ")) ||
           l.startsWith(QStringLiteral("ignore ")) || l.startsWith(QStringLiteral("auto ")) ||
           l.startsWith(QStringLiteral("link "));
}

QStringList splitInlineChoices(const QString &label, QString &outName)
{
    const int open = label.indexOf(QLatin1Char('('));
    const int close = label.lastIndexOf(QLatin1Char(')'));
    if (open > 0 && close > open) {
        const QString inside = label.mid(open + 1, close - open - 1);
        if (inside.contains(QLatin1Char('/'))) {
            QStringList opts;
            for (const QString &part : inside.split(QLatin1Char('/'), Qt::SkipEmptyParts)) {
                opts.append(part.trimmed());
            }
            if (opts.size() >= 2) {
                outName = label.left(open).trimmed();
                return opts;
            }
        }
    }
    outName = label;
    return {};
}

} // namespace

CommandPalettePopup::CommandPalettePopup(const QString &title, QWidget *parent)
    : FloatingPalette(title, parent)
{
    connect(this, &FloatingPalette::closeOrDockRequested, this, [this]() {
        emit actionCancelled();
        close();
    });
}

bool CommandPalettePopup::canAcceptFromContext() const
{
    return !isHidden() && m_acceptButton && m_acceptButton->isEnabled();
}

void CommandPalettePopup::acceptFromContext()
{
    if (canAcceptFromContext()) m_acceptButton->click();
}

void CommandPalettePopup::cancelFromContext()
{
    if (isHidden()) return;
    if (m_cancelButton && m_cancelButton->isEnabled()) {
        m_cancelButton->click();
    } else {
        emit actionCancelled();
        close();
    }
}

CommandPalettePopup *CommandPalettePopup::createSketchPalette(QWidget *parent)
{
    auto *palette = new CommandPalettePopup(QString(), parent);
    auto *body = new QWidget(palette);
    Ui::SketchPaletteBody bodyUi;
    bodyUi.setupUi(body);
    palette->setBodyWidget(body);

    palette->bindCollapsibleSection(bodyUi.statusHeader, bodyUi.statusContent);
    palette->bindCollapsibleSection(bodyUi.optionsHeader, bodyUi.optionsContent);

    connect(bodyUi.lookAtBtn, &QPushButton::clicked, palette, [palette]() {
        emit palette->actionAccepted(QStringLiteral("Sketch view: Look At plane (preview)"));
    });
    connect(bodyUi.computeBtn, &QPushButton::clicked, palette, [palette]() {
        emit palette->actionAccepted(QStringLiteral("Sketch constraints solved (preview)"));
    });

    QPushButton *cancelBtn = bodyUi.cancelBtn;
    QPushButton *finishBtn = bodyUi.finishBtn;
    palette->m_isSketchPalette = true;
    palette->m_acceptButton = finishBtn;
    palette->m_cancelButton = cancelBtn;
    connect(cancelBtn, &QPushButton::clicked, palette, [palette]() {
        emit palette->actionCancelled();
        palette->close();
    });
    connect(finishBtn, &QPushButton::clicked, palette, [palette]() {
        emit palette->actionAccepted(QStringLiteral("Sketch finished (frontend preview)"));
        palette->close();
    });

    palette->refreshPreferredSize();
    return palette;
}

CommandPalettePopup *CommandPalettePopup::createCommandPopup(const QString &commandIdOrLabel, QWidget *parent)
{
    int nodeIdx = section3::findNodeById(commandIdOrLabel);
    if (nodeIdx < 0) {
        nodeIdx = section3::findNodeByLabelAnywhere(commandIdOrLabel);
    }

    const QString title = (nodeIdx >= 0)
        ? QString::fromUtf8(section3::nodeAt(nodeIdx).label)
        : commandIdOrLabel;

    auto *palette = new CommandPalettePopup(title, parent);
    auto *body = new QWidget(palette);
    Ui::CommandPopupBody bodyUi;
    bodyUi.setupUi(body);
    palette->setBodyWidget(body);

    if (nodeIdx >= 0) {
        const auto &node = section3::nodeAt(nodeIdx);
        bodyUi.pathLabel->setText(section3::breadcrumbFor(nodeIdx));
        if (node.optionalCapability) {
            bodyUi.availabilityBanner->setText(
                QStringLiteral("Optional capability — requires additional kernel / translator validation."));
            bodyUi.availabilityBanner->setVisible(true);
            bodyUi.validationLabel->setText(QStringLiteral("Status: Optional / preview only"));
        } else {
            bodyUi.availabilityBanner->setVisible(false);
        }

        const auto children = section3::childrenOf(nodeIdx);
        constexpr int kMaxVisibleFields = 9;
        int shown = 0;
        for (int chIdx : children) {
            if (shown >= kMaxVisibleFields) {
                break;
            }
            const auto &child = section3::nodeAt(chIdx);
            const QString childLabel = QString::fromUtf8(child.label);
            const auto subChildren = section3::childrenOf(chIdx);

            if (!subChildren.isEmpty()) {
                auto *row = new QWidget(bodyUi.dynamicFieldsHost);
                Ui::CommandFieldChoiceRow rowUi;
                rowUi.setupUi(row);
                rowUi.fieldLabel->setText(childLabel);
                rowUi.fieldLabel->setToolTip(childLabel);
                for (int subIdx : subChildren) {
                    rowUi.fieldCombo->addItem(QString::fromUtf8(section3::nodeAt(subIdx).label));
                }
                bodyUi.dynamicFieldsLayout->addWidget(row);
            } else {
                QString cleanedName;
                const QStringList inlineOpts = splitInlineChoices(childLabel, cleanedName);
                if (!inlineOpts.isEmpty()) {
                    auto *row = new QWidget(bodyUi.dynamicFieldsHost);
                    Ui::CommandFieldChoiceRow rowUi;
                    rowUi.setupUi(row);
                    rowUi.fieldLabel->setText(cleanedName);
                    rowUi.fieldLabel->setToolTip(childLabel);
                    rowUi.fieldCombo->addItems(inlineOpts);
                    bodyUi.dynamicFieldsLayout->addWidget(row);
                } else if (looksLikeToggle(childLabel)) {
                    auto *row = new QWidget(bodyUi.dynamicFieldsHost);
                    Ui::CommandFieldCheckRow rowUi;
                    rowUi.setupUi(row);
                    rowUi.fieldLabel->setText(childLabel);
                    bodyUi.dynamicFieldsLayout->addWidget(row);
                } else {
                    auto *row = new QWidget(bodyUi.dynamicFieldsHost);
                    Ui::CommandFieldTextRow rowUi;
                    rowUi.setupUi(row);
                    rowUi.fieldLabel->setText(childLabel);
                    rowUi.fieldLabel->setToolTip(childLabel);
                    bodyUi.dynamicFieldsLayout->addWidget(row);
                }
            }
            ++shown;
        }
        if (children.size() > kMaxVisibleFields) {
            bodyUi.validationLabel->setText(
                QStringLiteral("Showing %1 of %2 schema fields — preview mode")
                    .arg(kMaxVisibleFields)
                    .arg(children.size()));
        } else if (children.isEmpty()) {
            auto *row = new QWidget(bodyUi.dynamicFieldsHost);
            Ui::CommandFieldTextRow rowUi;
            rowUi.setupUi(row);
            rowUi.fieldLabel->setText(QStringLiteral("Target"));
            rowUi.fieldEdit->setPlaceholderText(QStringLiteral("Active selection"));
            bodyUi.dynamicFieldsLayout->addWidget(row);
        }
    } else {
        bodyUi.pathLabel->setText(QStringLiteral("COMMAND"));
        bodyUi.availabilityBanner->setVisible(false);
        auto *row = new QWidget(bodyUi.dynamicFieldsHost);
        Ui::CommandFieldTextRow rowUi;
        rowUi.setupUi(row);
        rowUi.fieldLabel->setText(QStringLiteral("Value"));
        rowUi.fieldEdit->setText(QStringLiteral("25 mm"));
        bodyUi.dynamicFieldsLayout->addWidget(row);
    }

    palette->bindCollapsibleSection(bodyUi.inputsHeader, bodyUi.inputsContent);
    palette->bindCollapsibleSection(bodyUi.advancedHeader, bodyUi.advancedContent);
    palette->bindCollapsibleSection(bodyUi.resultHeader, bodyUi.resultContent);

    QPushButton *resetBtn = bodyUi.resetBtn;
    QPushButton *cancelBtn = bodyUi.cancelBtn;
    QPushButton *applyBtn = bodyUi.applyBtn;
    QPushButton *okBtn = bodyUi.okBtn;
    palette->m_acceptButton = okBtn;
    palette->m_cancelButton = cancelBtn;

    connect(resetBtn, &QPushButton::clicked, palette, [palette, bodyUi]() {
        bodyUi.toleranceSpin->setValue(0.01);
        bodyUi.continuityCombo->setCurrentIndex(0);
        bodyUi.resultNameEdit->clear();
        bodyUi.operationCombo->setCurrentIndex(0);
        bodyUi.keepToolsCheck->setChecked(false);
        bodyUi.previewCheck->setChecked(true);
        emit palette->actionAccepted(QStringLiteral("Reset command parameters"));
    });
    connect(cancelBtn, &QPushButton::clicked, palette, [palette]() {
        emit palette->actionCancelled();
        palette->close();
    });
    connect(applyBtn, &QPushButton::clicked, palette, [palette, title]() {
        emit palette->actionAccepted(QStringLiteral("%1 applied (preview — backend not connected)").arg(title));
    });
    connect(okBtn, &QPushButton::clicked, palette, [palette, title]() {
        emit palette->actionAccepted(QStringLiteral("%1 committed (preview — backend not connected)").arg(title));
        palette->close();
    });

    palette->refreshPreferredSize();
    return palette;
}

CommandPalettePopup *CommandPalettePopup::createPreferencesPalette(QWidget *parent)
{
    auto *palette = new CommandPalettePopup(QString(), parent);
    auto *body = new QWidget(palette);
    Ui::PreferencesPopupBody bodyUi;
    bodyUi.setupUi(body);
    palette->setBodyWidget(body);

    palette->bindCollapsibleSection(bodyUi.generalHeader, bodyUi.generalContent);

    QPushButton *doneBtn = bodyUi.doneBtn;
    palette->m_acceptButton = doneBtn;
    connect(doneBtn, &QPushButton::clicked, palette, [palette]() {
        emit palette->actionAccepted(QStringLiteral("Preferences saved (preview)"));
        palette->close();
    });

    palette->refreshPreferredSize();
    return palette;
}

CommandPalettePopup *CommandPalettePopup::createCommandSearchPalette(const QStringList &commands, QWidget *parent)
{
    auto *palette = new CommandPalettePopup(QString(), parent);
    auto *body = new QWidget(palette);
    Ui::CommandSearchPopupBody bodyUi;
    bodyUi.setupUi(body);
    palette->setBodyWidget(body);

    palette->bindCollapsibleSection(bodyUi.searchHeader, bodyUi.searchContent);

    QStringList allNames = commands;
    if (allNames.size() < 30) {
        const auto descriptors = section3::allCommandDescriptors();
        for (const auto &d : descriptors) {
            allNames.append(d.label);
        }
    }
    allNames.removeDuplicates();

    QLineEdit *input = bodyUi.searchInput;
    auto *completer = new QCompleter(allNames, input);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchContains);
    input->setCompleter(completer);

    auto trigger = [palette, input](const QString &cmd) {
        const QString trimmed = cmd.trimmed();
        if (trimmed.isEmpty()) {
            return;
        }
        emit palette->commandSelected(trimmed);
        input->clear();
        palette->close();
    };

    connect(input, &QLineEdit::returnPressed, palette, [trigger, input]() {
        trigger(input->text());
    });
    connect(completer, qOverload<const QString &>(&QCompleter::activated), palette, trigger);

    QPushButton *closeBtn = bodyUi.closeBtn;
    palette->m_cancelButton = closeBtn;
    connect(closeBtn, &QPushButton::clicked, palette, [palette]() {
        emit palette->actionCancelled();
        palette->close();
    });

    palette->refreshPreferredSize();
    input->setFocus();
    return palette;
}

} // namespace ncad
