#include "FileCardWidget.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>

FileCardWidget::FileCardWidget(FileData &data, int index, QWidget *parent)
    : QFrame(parent), m_file(data), m_index(index)
{
    setStyleSheet(
        "QFrame { background-color: #FFFFFF; border: 1px solid #E0E0E0; border-radius: 8px; }"
        "QFrame:hover { background-color: #57B9FF; }"
        );
    setFixedSize(150, 220);

    QVBoxLayout *cardLayout = new QVBoxLayout(this);
    cardLayout->setContentsMargins(10, 10, 10, 10);
    cardLayout->setSpacing(5);

    // File icon
    QLabel *iconLabel = new QLabel(this);
    QPixmap pix(QString(":/icons/%1").arg(m_file.iconName));
    pix = pix.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    iconLabel->setPixmap(pix);
    iconLabel->setAlignment(Qt::AlignHCenter);
    cardLayout->addWidget(iconLabel);

    // File name
    QLabel *nameLabel = new QLabel(m_file.fileName, this);
    nameLabel->setStyleSheet("font-weight: bold; font-size: 12px; color: #000000;");
    nameLabel->setAlignment(Qt::AlignHCenter);
    cardLayout->addWidget(nameLabel);

    // Date modified
    QString dateStr = m_file.dateModified.toString("yyyy-MM-dd hh:mm");
    QLabel *dateLabel = new QLabel(QString("Modified: %1").arg(dateStr), this);
    dateLabel->setStyleSheet("color: #555555; font-size: 10px;");
    dateLabel->setAlignment(Qt::AlignHCenter);
    cardLayout->addWidget(dateLabel);

    // Favorite button
    favoriteBtn = new QPushButton(this);
    favoriteBtn->setStyleSheet(
        "QPushButton { background-color: #FFFFFF; border: 1px solid #CCCCCC; border-radius: 4px; padding: 2px 4px; color: #000000; }"
        "QPushButton:hover { background-color: #F0F0F0; }"
        );
    connect(favoriteBtn, &QPushButton::clicked, this, &FileCardWidget::onFavoriteClicked);
    cardLayout->addWidget(favoriteBtn);

    // Select button
    selectBtn = new QPushButton(this);
    selectBtn->setStyleSheet(
        "QPushButton { background-color: #FFFFFF; border: 1px solid #CCCCCC; border-radius: 4px; padding: 2px 4px; color: #000000; }"
        "QPushButton:hover { background-color: #F0F0F0; }"
        );
    connect(selectBtn, &QPushButton::clicked, this, &FileCardWidget::onSelectClicked);
    cardLayout->addWidget(selectBtn);

    cardLayout->addStretch();

    updateButtons();
}

void FileCardWidget::onFavoriteClicked()
{
    m_file.isFavorite = !m_file.isFavorite;
    updateButtons();
    emit favoriteToggled(m_index, m_file.isFavorite);
}

void FileCardWidget::onSelectClicked()
{
    m_file.isSelected = !m_file.isSelected;
    updateButtons();
    emit selectedToggled(m_index, m_file.isSelected);
}

void FileCardWidget::updateButtons()
{
    favoriteBtn->setText(m_file.isFavorite ? "Unfavorite" : "Favorite");
    selectBtn->setText(m_file.isSelected ? "Deselect" : "Select");
}
