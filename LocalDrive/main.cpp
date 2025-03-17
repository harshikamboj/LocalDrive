#include <QApplication>
#include "LoginWindow.h"    // Our updated login window header.
#include "MainWindow.h"     // LocalDrive's main window header.

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Create and show the login window first.
    LoginWindow *loginWin = new LoginWindow();
    loginWin->show();

    // When login is successful, open the LocalDrive main window.
    QObject::connect(loginWin, &LoginWindow::loginSuccessful, [=](){
        MainWindow *mainWin = new MainWindow();
        mainWin->loadUserPreferences();
        mainWin->showWindow();
        loginWin->close();
    });

    return app.exec();
}
