#include "ui/home/NewDesignDialog.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPainter>
#include <QPixmap>
#include <QPolygon>
#include <QPushButton>
#include <QSizePolicy>
#include <QToolButton>
#include <QVector>
#include <QVBoxLayout>

namespace ncad {
namespace {

enum class DesignIcon {
    Part,
    Assembly,
    Hybrid,
    Drawing,
    Electronics,
    Library
};

struct DesignChoice {
    QString name;
    QString description;
    DesignIcon icon;
};

void drawCube(QPainter &painter, const QPoint &center, int halfSize)
{
    const QPoint top(center.x(), center.y() - halfSize);
    const QPoint left(center.x() - halfSize, center.y() - halfSize / 2);
    const QPoint middle(center.x(), center.y());
    const QPoint right(center.x() + halfSize, center.y() - halfSize / 2);
    const QPoint bottomLeft(center.x() - halfSize, center.y() + halfSize / 2);
    const QPoint bottom(center.x(), center.y() + halfSize);
    const QPoint bottomRight(center.x() + halfSize, center.y() + halfSize / 2);

    QPolygon topFace;
    topFace << top << left << middle << right;
    QPolygon leftFace;
    leftFace << left << bottomLeft << bottom << middle;
    QPolygon rightFace;
    rightFace << middle << bottom << bottomRight << right;

    painter.setPen(QPen(QColor(QStringLiteral("#263449")), 1.2));
    painter.setBrush(QColor(QStringLiteral("#9aacc8")));
    painter.drawPolygon(topFace);
    painter.setBrush(QColor(QStringLiteral("#7185a5")));
    painter.drawPolygon(leftFace);
    painter.setBrush(QColor(QStringLiteral("#8195b5")));
    painter.drawPolygon(rightFace);
}

QPixmap createDesignIcon(DesignIcon type)
{
    QPixmap icon(88, 82);
    icon.fill(Qt::transparent);

    QPainter painter(&icon);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(QColor(QStringLiteral("#263449")), 1.5));

    switch (type) {
    case DesignIcon::Part:
        drawCube(painter, QPoint(45, 39), 20);
        break;
    case DesignIcon::Assembly:
        drawCube(painter, QPoint(36, 31), 14);
        drawCube(painter, QPoint(54, 48), 14);
        drawCube(painter, QPoint(36, 58), 12);
        break;
    case DesignIcon::Hybrid:
        drawCube(painter, QPoint(35, 48), 16);
        drawCube(painter, QPoint(56, 30), 13);
        drawCube(painter, QPoint(58, 55), 11);
        break;
    case DesignIcon::Drawing: {
        painter.setBrush(QColor(QStringLiteral("#8498b7")));
        painter.drawRect(QRect(24, 13, 42, 54));
        painter.setPen(QPen(QColor(QStringLiteral("#35445a")), 1.5));
        painter.drawLine(31, 26, 57, 26);
        painter.drawLine(31, 32, 48, 32);
        painter.drawRect(QRect(31, 39, 19, 17));
        painter.drawLine(54, 43, 59, 43);
        painter.drawLine(54, 49, 59, 49);
        break;
    }
    case DesignIcon::Electronics: {
        painter.setBrush(QColor(QStringLiteral("#8498b7")));
        painter.drawRect(QRect(21, 22, 46, 38));
        painter.setPen(QPen(QColor(QStringLiteral("#35445a")), 2));
        painter.drawLine(12, 31, 21, 31);
        painter.drawLine(12, 43, 21, 43);
        painter.drawLine(12, 54, 21, 54);
        painter.drawLine(67, 31, 76, 31);
        painter.drawLine(67, 43, 76, 43);
        painter.drawLine(67, 54, 76, 54);
        painter.setPen(QPen(QColor(QStringLiteral("#dce6f1")), 1.5));
        painter.drawRect(QRect(31, 31, 11, 11));
        painter.drawEllipse(QPoint(53, 38), 5, 5);
        painter.drawLine(31, 51, 57, 51);
        break;
    }
    case DesignIcon::Library: {
        painter.setBrush(QColor(QStringLiteral("#8296b5")));
        QPolygon book;
        book << QPoint(27, 16) << QPoint(59, 10) << QPoint(59, 64) << QPoint(27, 70);
        painter.drawPolygon(book);
        painter.setPen(QPen(QColor(QStringLiteral("#dce6f1")), 1.5));
        painter.drawLine(34, 24, 34, 61);
        painter.drawLine(41, 22, 52, 20);
        painter.drawLine(41, 30, 52, 28);
        break;
    }
    }

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(QStringLiteral("#f49a49")));
    painter.drawRect(QRect(9, 67, 9, 9));
    return icon;
}

} // namespace

NewDesignDialog::NewDesignDialog(QWidget *parent, const QString &initialDesignType)
    : QDialog(parent)
{
    setObjectName(QStringLiteral("newDesignDialog"));
    setWindowTitle(QStringLiteral("Create New Design"));
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setModal(true);
    resize(860, 545);
    setMinimumSize(780, 500);
    setStyleSheet(QString::fromUtf8(R"(
QDialog#newDesignDialog {
    background: #414d61;
    border: 1px solid #6a778b;
    color: #eef2f7;
    font: 12px "Segoe UI";
}
QWidget#dialogHeader {
    background: #3a4659;
    border-bottom: 1px solid #59677b;
}
QLabel#dialogTitle {
    color: #f5f6f9;
    font: 600 16px "Segoe UI";
}
QToolButton#dialogClose {
    background: transparent;
    border: none;
    color: #c5ceda;
    font: 18px "Segoe UI";
    min-width: 24px;
    min-height: 24px;
}
QToolButton#dialogClose:hover {
    background: #536075;
    color: #ffffff;
}
QToolButton#designCard {
    background: #3d485b;
    border: 1px solid #303a4a;
    color: #f0f3f8;
    font: 12px "Segoe UI";
    padding: 8px;
    text-align: left;
}
QToolButton#designCard:hover {
    background: #46556b;
    border-color: #66778f;
}
QToolButton#designCard:checked {
    background: #3e5b73;
    border: 2px solid #35b5dd;
}
QFrame#designDetails {
    background: #3b4658;
    border-left: 1px solid #59677b;
}
QLabel#designDetailTitle {
    color: #f4f6fa;
    font: 600 13px "Segoe UI";
}
QLabel#designDescription {
    color: #e0e6ef;
}
QLabel#unitLabel {
    color: #edf1f7;
}
QComboBox#unitCombo {
    background: #303a4a;
    border: 1px solid #56647a;
    border-radius: 2px;
    color: #f0f3f8;
    padding: 5px 8px;
    min-width: 190px;
}
QComboBox#unitCombo::drop-down {
    border: none;
    width: 22px;
}
QLabel#backendNote {
    color: #b6c1d0;
    font: 10px "Segoe UI";
}
QWidget#dialogFooter {
    background: #3a4659;
    border-top: 1px solid #59677b;
}
QPushButton#cancelButton {
    background: transparent;
    border: 1px solid #8e9bad;
    border-radius: 2px;
    color: #f0f3f8;
    padding: 6px 15px;
}
QPushButton#cancelButton:hover {
    background: #4a566a;
}
QPushButton#createButton {
    background: #149bc6;
    border: 1px solid #1aaed8;
    border-radius: 2px;
    color: #ffffff;
    font-weight: 600;
    padding: 6px 16px;
}
QPushButton#createButton:hover {
    background: #1aaed8;
}
)"));

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto *header = new QWidget(this);
    header->setObjectName(QStringLiteral("dialogHeader"));
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(16, 8, 12, 8);
    auto *title = new QLabel(QStringLiteral("What do you want to create?"), header);
    title->setObjectName(QStringLiteral("dialogTitle"));
    headerLayout->addWidget(title);
    headerLayout->addStretch(1);
    auto *closeButton = new QToolButton(header);
    closeButton->setObjectName(QStringLiteral("dialogClose"));
    closeButton->setText(QStringLiteral("x"));
    closeButton->setToolTip(QStringLiteral("Close"));
    headerLayout->addWidget(closeButton);
    rootLayout->addWidget(header);

    auto *body = new QWidget(this);
    auto *bodyLayout = new QHBoxLayout(body);
    bodyLayout->setContentsMargins(16, 16, 16, 16);
    bodyLayout->setSpacing(0);

    auto *cardArea = new QWidget(body);
    auto *cardGrid = new QGridLayout(cardArea);
    cardGrid->setContentsMargins(0, 0, 16, 0);
    cardGrid->setHorizontalSpacing(10);
    cardGrid->setVerticalSpacing(10);

    const QVector<DesignChoice> choices = {
        {QStringLiteral("Part Design"),
         QStringLiteral("Create a single component and build its geometry in the design workspace."),
         DesignIcon::Part},
        {QStringLiteral("Assembly Design"),
         QStringLiteral("Combine parts and assemblies as components, then define their relationships."),
         DesignIcon::Assembly},
        {QStringLiteral("Hybrid Design"),
         QStringLiteral("Start a document for combining solid modeling and direct geometry."),
         DesignIcon::Hybrid},
        {QStringLiteral("Drawing"),
         QStringLiteral("Create a drawing document to describe a design for review or manufacturing."),
         DesignIcon::Drawing},
        {QStringLiteral("Electronics Design"),
         QStringLiteral("Start an electronics design document for boards and components."),
         DesignIcon::Electronics},
        {QStringLiteral("Electronics Library"),
         QStringLiteral("Create a library document for reusable electronics components."),
         DesignIcon::Library}
    };

    auto *cardGroup = new QButtonGroup(this);
    cardGroup->setExclusive(true);
    int initialChoiceIndex = 0;
    for (int index = 0; index < choices.size(); ++index) {
        if (choices.at(index).name == initialDesignType) {
            initialChoiceIndex = index;
            break;
        }
    }

    for (int index = 0; index < choices.size(); ++index) {
        const DesignChoice choice = choices.at(index);
        auto *card = new QToolButton(cardArea);
        card->setObjectName(QStringLiteral("designCard"));
        card->setCheckable(true);
        card->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        card->setIcon(QIcon(createDesignIcon(choice.icon)));
        card->setIconSize(QSize(78, 74));
        card->setText(choice.name);
        card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        card->setMinimumSize(130, 176);
        cardGroup->addButton(card);
        cardGrid->addWidget(card, index / 3, index % 3);
        connect(card, &QToolButton::clicked, this, [this, choice]() {
            setSelectedDesign(choice.name, choice.description);
        });
        if (index == initialChoiceIndex) {
            card->setChecked(true);
            m_selectedDesignType = choice.name;
        }
    }
    for (int column = 0; column < 3; ++column) {
        cardGrid->setColumnStretch(column, 1);
    }
    for (int row = 0; row < 2; ++row) {
        cardGrid->setRowStretch(row, 1);
    }
    bodyLayout->addWidget(cardArea, 11);

    auto *details = new QFrame(body);
    details->setObjectName(QStringLiteral("designDetails"));
    auto *detailsLayout = new QVBoxLayout(details);
    detailsLayout->setContentsMargins(18, 18, 8, 8);
    detailsLayout->setSpacing(12);

    m_designTitle = new QLabel(details);
    m_designTitle->setObjectName(QStringLiteral("designDetailTitle"));
    detailsLayout->addWidget(m_designTitle);

    m_designDescription = new QLabel(details);
    m_designDescription->setObjectName(QStringLiteral("designDescription"));
    m_designDescription->setWordWrap(true);
    m_designDescription->setMinimumHeight(82);
    m_designDescription->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    detailsLayout->addWidget(m_designDescription);
    const DesignChoice initialChoice = choices.at(initialChoiceIndex);
    setSelectedDesign(initialChoice.name, initialChoice.description);

    auto *unitRow = new QHBoxLayout();
    auto *unitLabel = new QLabel(QStringLiteral("Unit System"), details);
    unitLabel->setObjectName(QStringLiteral("unitLabel"));
    unitRow->addWidget(unitLabel);
    unitRow->addSpacing(10);
    m_unitsCombo = new QComboBox(details);
    m_unitsCombo->setObjectName(QStringLiteral("unitCombo"));
    m_unitsCombo->addItem(QStringLiteral("millimeter (mm), gram (g)"), QStringLiteral("mm"));
    m_unitsCombo->addItem(QStringLiteral("centimeter (cm), gram (g)"), QStringLiteral("cm"));
    m_unitsCombo->addItem(QStringLiteral("meter (m), kilogram (kg)"), QStringLiteral("m"));
    m_unitsCombo->addItem(QStringLiteral("inch (in), pound (lb)"), QStringLiteral("in"));
    unitRow->addWidget(m_unitsCombo, 1);
    detailsLayout->addLayout(unitRow);

    auto *backendNote = new QLabel(
        QStringLiteral("Design type and units are stored with the document. Modeling tools depend on the connected CAD backend."),
        details);
    backendNote->setObjectName(QStringLiteral("backendNote"));
    backendNote->setWordWrap(true);
    detailsLayout->addWidget(backendNote);
    detailsLayout->addStretch(1);
    bodyLayout->addWidget(details, 9);
    rootLayout->addWidget(body, 1);

    auto *footer = new QWidget(this);
    footer->setObjectName(QStringLiteral("dialogFooter"));
    auto *footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(16, 10, 16, 10);
    footerLayout->addStretch(1);
    auto *cancelButton = new QPushButton(QStringLiteral("Cancel"), footer);
    cancelButton->setObjectName(QStringLiteral("cancelButton"));
    footerLayout->addWidget(cancelButton);
    auto *createButton = new QPushButton(QStringLiteral("Create New"), footer);
    createButton->setObjectName(QStringLiteral("createButton"));
    footerLayout->addWidget(createButton);
    rootLayout->addWidget(footer);

    connect(closeButton, &QToolButton::clicked, this, &QDialog::reject);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(createButton, &QPushButton::clicked, this, &QDialog::accept);
}

DocumentCreationOptions NewDesignDialog::documentOptions() const
{
    return {m_selectedDesignType, m_unitsCombo->currentData().toString()};
}

void NewDesignDialog::setSelectedDesign(const QString &designType, const QString &description)
{
    m_selectedDesignType = designType;
    m_designTitle->setText(designType);
    m_designDescription->setText(description);
}

} // namespace ncad
