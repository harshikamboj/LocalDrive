#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginWindow; }  // This expects your UI file to generate ui_LoginWindow.h
QT_END_NAMESPACE

class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

signals:
    void loginSuccessful();

private slots:
    void on_loginButton_clicked();
    void on_forgotButton_clicked();
    void on_helpButton_clicked();
    void on_backButton_2_clicked();
    void on_backButton_clicked();
    void on_backButton_3_clicked();
    void on_retrieveButton_clicked();

private:
    Ui::LoginWindow *ui;
    QStackedWidget *stackedWidget;
};

#endif // LOGINWINDOW_H
