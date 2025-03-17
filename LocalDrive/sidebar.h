#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QString>

class QLabel;

class Sidebar : public QWidget
{
    Q_OBJECT
public:
    explicit Sidebar(QWidget *parent = nullptr);

signals:
    void categorySelected(const QString &category);

private:
    void createUserInfo();
    void createCategoryButtons();
};

#endif // SIDEBAR_H
