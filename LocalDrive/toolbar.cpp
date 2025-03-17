#include "Toolbar.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QMenu>
#include <QAction>
#include <QLabel>

Toolbar::Toolbar(QWidget *parent)
    : QWidget(parent)
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(8);

    QString btnStyle = R"(
        QPushButton {
            background-color: #FFFFFF;
            color: #000000;
            border: 1px solid #CCCCCC;
            border-radius: 4px;
            padding: 4px 8px;
        }
        QPushButton:disabled {
            background-color: #F0F0F0;
            color: #AAAAAA;
        }
        QPushButton:hover:!disabled {
            background-color: #E6E6E6;
        }
    )";

    // "Select All" button
    selectAllBtn = new QPushButton("Select All", this);
    selectAllBtn->setStyleSheet(btnStyle);
    connect(selectAllBtn, &QPushButton::clicked, this, &Toolbar::onSelectAllClicked);
    layout->addWidget(selectAllBtn);

    // "X selected" label
    selectedCountLabel = new QLabel("0 selected", this);
    selectedCountLabel->setStyleSheet("font-size: 14px; color: #000000;");
    layout->addWidget(selectedCountLabel);

    layout->addStretch();

    // Rename
    renameBtn = new QPushButton("Rename", this);
    renameBtn->setStyleSheet(btnStyle);
    connect(renameBtn, &QPushButton::clicked, this, [this](){
        emit renameRequested();
    });
    layout->addWidget(renameBtn);

    // Delete
    deleteBtn = new QPushButton("Delete", this);
    deleteBtn->setStyleSheet(btnStyle);
    connect(deleteBtn, &QPushButton::clicked, this, [this](){
        emit deleteRequested();
    });
    layout->addWidget(deleteBtn);

    // Sort
    sortBtn = new QPushButton("Sort", this);
    sortBtn->setStyleSheet(btnStyle);
    QMenu *sortMenu = new QMenu(sortBtn);
    sortMenu->setStyleSheet(
        "QMenu { background-color: #FFFFFF; color: #000000; border: 1px solid #CCCCCC; }"
        "QMenu::item:selected { background-color: #E6E6E6; color: #000000; }"
        );
    QAction *sortNameAsc  = new QAction("Name (Ascending)", sortMenu);
    QAction *sortNameDesc = new QAction("Name (Descending)", sortMenu);
    QAction *sortDateAsc  = new QAction("Date modified (Ascending)", sortMenu);
    QAction *sortDateDesc = new QAction("Date modified (Descending)", sortMenu);
    QAction *sortTypeAsc  = new QAction("Type (Ascending)", sortMenu);
    QAction *sortTypeDesc = new QAction("Type (Descending)", sortMenu);

    connect(sortNameAsc,  &QAction::triggered, this, [this](){ emit sortRequested(0); });
    connect(sortNameDesc, &QAction::triggered, this, [this](){ emit sortRequested(1); });
    connect(sortDateAsc,  &QAction::triggered, this, [this](){ emit sortRequested(2); });
    connect(sortDateDesc, &QAction::triggered, this, [this](){ emit sortRequested(3); });
    connect(sortTypeAsc,  &QAction::triggered, this, [this](){ emit sortRequested(4); });
    connect(sortTypeDesc, &QAction::triggered, this, [this](){ emit sortRequested(5); });

    sortMenu->addAction(sortNameAsc);
    sortMenu->addAction(sortNameDesc);
    sortMenu->addAction(sortDateAsc);
    sortMenu->addAction(sortDateDesc);
    sortMenu->addAction(sortTypeAsc);
    sortMenu->addAction(sortTypeDesc);

    connect(sortBtn, &QPushButton::clicked, this, [this, sortMenu](){
        QPoint pos = this->sortBtn->mapToGlobal(QPoint(0, this->sortBtn->height()));
        sortMenu->exec(pos);
    });
    layout->addWidget(sortBtn);

    // Upload
    uploadBtn = new QPushButton("Upload", this);
    uploadBtn->setStyleSheet(
        "QPushButton { background-color: #007BFF; color: #000000; padding: 8px 16px; border-radius: 4px; }"
        "QPushButton:hover { background-color: #0056b3; }"
        );
    connect(uploadBtn, &QPushButton::clicked, this, [this](){
        emit uploadRequested();
    });
    layout->addWidget(uploadBtn);

    setLayout(layout);
    updateButtonStates();
}

void Toolbar::onSelectAllClicked()
{
    emit selectAllToggled();
}

void Toolbar::onSelectionInfoChanged(int selectedCount, bool allSelected, bool noneSelected)
{
    currentSelectedCount = selectedCount;
    isAllSelected = allSelected;
    isNoneSelected = noneSelected;

    // Update "Select All" text
    selectAllBtn->setText(isAllSelected ? "Deselect All" : "Select All");

    // Update label
    selectedCountLabel->setText(QString("%1 selected").arg(currentSelectedCount));

    // Update rename/delete states
    updateButtonStates();
}

void Toolbar::updateButtonStates()
{
    // rename enabled only if exactly 1 is selected
    renameBtn->setEnabled(currentSelectedCount == 1);

    // delete enabled only if at least 1 is selected
    deleteBtn->setEnabled(currentSelectedCount > 0);
}
