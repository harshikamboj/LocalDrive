#ifndef TOOLBAR_H
#define TOOLBAR_H

#include <QWidget>

class QPushButton;
class QMenu;
class QLabel;

class Toolbar : public QWidget
{
    Q_OBJECT
public:
    explicit Toolbar(QWidget *parent = nullptr);

signals:
    // For rename/delete logic
    void renameRequested();
    void deleteRequested();
    // For sorting
    void sortRequested(int sortCriteria);
    // For "Select All"
    void selectAllToggled();
    // (optional) For upload
    void uploadRequested();

public slots:
    // Called when the FileHierarchyView changes selection info
    void onSelectionInfoChanged(int selectedCount, bool allSelected, bool noneSelected);

private slots:
    void onSelectAllClicked();

private:
    QPushButton *renameBtn;
    QPushButton *deleteBtn;
    QPushButton *sortBtn;
    QPushButton *uploadBtn;

    // "Select All" button
    QPushButton *selectAllBtn;
    // "X selected" label
    QLabel *selectedCountLabel;

    int currentSelectedCount = 0;
    bool isAllSelected = false;
    bool isNoneSelected = true;

    void updateButtonStates();
};

#endif // TOOLBAR_H
