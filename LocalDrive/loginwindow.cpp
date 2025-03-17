#include "LoginWindow.h"
#include "ui_LoginWindow.h"  // This must match the generated header from your loginwindow.ui
#include <QMessageBox>
#include <QStackedWidget>
#include <QVBoxLayout>

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    // Create a QStackedWidget to manage the pages.
    stackedWidget = new QStackedWidget(this);
    stackedWidget->addWidget(ui->centralwidget);  // Login page (page index 0)

    // Add additional pages from the .ui file.
    QWidget *page2 = ui->page2;  // For example, the help page.
    stackedWidget->addWidget(page2);  // page index 1

    QWidget *page3 = ui->page3;  // (Optional) Login successful page.
    stackedWidget->addWidget(page3);  // page index 2

    QWidget *page4 = ui->page4;  // Forgot password page.
    stackedWidget->addWidget(page4);  // page index 3

    setCentralWidget(stackedWidget);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::on_helpButton_clicked()
{
    stackedWidget->setCurrentIndex(1);
}

void LoginWindow::on_backButton_2_clicked()
{
    stackedWidget->setCurrentIndex(0);
}

void LoginWindow::on_loginButton_clicked()
{
    QString username = ui->usernameLineEdit->text();
    QString password = ui->passwordLineEdit->text();

    if (username == "admin" && password == "1234") {
        QMessageBox::information(this, "Login Successful", "Welcome!");
        emit loginSuccessful();
    } else {
        QMessageBox::warning(this, "Login Failed", "Incorrect username or password.");
    }
}

void LoginWindow::on_backButton_clicked()
{
    stackedWidget->setCurrentIndex(0);
}

void LoginWindow::on_backButton_3_clicked()
{
    stackedWidget->setCurrentIndex(0);
}

void LoginWindow::on_retrieveButton_clicked()
{
    QString username = ui->NameLineEdit_2->text();

    if (username == "admin") {
        QMessageBox::information(this, "Your Password is", "1234");
    } else {
        QMessageBox::warning(this, "Error", "Username not found.");
    }
}

void LoginWindow::on_forgotButton_clicked()
{
    stackedWidget->setCurrentIndex(3);
}
