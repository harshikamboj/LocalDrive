#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDateTime>
#include <QList>
#include <QString>
#include <QWidget>

// Sorting Criteria
enum class SortCriteria {
    NameAsc,
    NameDesc,
    DateAsc,
    DateDesc,
    TypeAsc,
    TypeDesc
};

// FileData Struct
struct FileData {
    QString iconName;
    QString fileName;
    QString extension;
    bool isFavorite = false;
    bool isSelected = false;
    QDateTime dateModified;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    void showWindow();
    void loadUserPreferences();

private:
    QList<FileData> allFiles;
};

#endif // MAINWINDOW_H
