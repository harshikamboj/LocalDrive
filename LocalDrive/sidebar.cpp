#include "Sidebar.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QStringList>
#include <QLabel>
#include <QFrame>
#include <QPixmap>

Sidebar::Sidebar(QWidget *parent)
    : QWidget(parent)
{
    setStyleSheet("background-color: #F8F9FA;");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(20,20,20,20);
    layout->setSpacing(15);

    createUserInfo();
    createCategoryButtons();

    layout->addStretch();
    setLayout(layout);
}

void Sidebar::createUserInfo()
{
    // Admin info with avatar
    QLabel *avatarLabel = new QLabel(this);
    QPixmap avatarPix(":/icons/avatar.png");
    avatarPix = avatarPix.scaled(80,80, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    avatarLabel->setPixmap(avatarPix);
    avatarLabel->setAlignment(Qt::AlignHCenter);

    QLabel *userName = new QLabel("Admin", this);
    userName->setStyleSheet("font-weight: bold; font-size: 16px; color: #000000;");
    userName->setAlignment(Qt::AlignHCenter);

    QLabel *userHandle = new QLabel("@adminuser", this);
    userHandle->setStyleSheet("color: #777; font-size: 12px;");
    userHandle->setAlignment(Qt::AlignHCenter);

    QVBoxLayout *vbox = qobject_cast<QVBoxLayout*>(layout());
    vbox->addWidget(avatarLabel);
    vbox->addWidget(userName);
    vbox->addWidget(userHandle);
    vbox->addSpacing(20);
}

void Sidebar::createCategoryButtons()
{
    QStringList categories = {"All Files", "Images", "Videos", "Music", "Documents", "Favorites", "Other"};
    QVBoxLayout *vbox = qobject_cast<QVBoxLayout*>(layout());

    QString buttonStyle = R"(
        QPushButton {
            background-color: transparent;
            color: #000000;
            font-size: 14px;
            text-align: left;
            border: none;
            padding: 4px 0;
        }
        QPushButton:hover {
            background-color: #E6E6E6;
        }
    )";

    for (const QString &cat : categories) {
        QPushButton *btn = new QPushButton(cat, this);
        btn->setStyleSheet(buttonStyle);
        vbox->addWidget(btn);
        connect(btn, &QPushButton::clicked, this, [this, cat](){
            emit categorySelected(cat);
        });
    }
}
