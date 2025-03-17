#ifndef FILECARDWIDGET_H
#define FILECARDWIDGET_H

#include <QFrame>
#include "MainWindow.h"

class QPushButton;

class FileCardWidget : public QFrame
{
    Q_OBJECT
public:
    explicit FileCardWidget(FileData &data, int index, QWidget *parent = nullptr);

signals:
    void favoriteToggled(int fileIndex, bool isFav);
    void selectedToggled(int fileIndex, bool isSelected);

private slots:
    void onFavoriteClicked();
    void onSelectClicked();

private:
    FileData &m_file;
    int m_index;

    QPushButton *favoriteBtn;
    QPushButton *selectBtn;

    void updateButtons();
};

#endif // FILECARDWIDGET_H
