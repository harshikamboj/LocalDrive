#ifndef FILEHIERARCHYVIEW_H
#define FILEHIERARCHYVIEW_H

#include <QWidget>
#include "MainWindow.h" // for FileData and SortCriteria
#include <QSet>

class QStackedWidget;

class FileHierarchyView : public QWidget
{
    Q_OBJECT
public:
    explicit FileHierarchyView(QWidget *parent = nullptr);

    void setFileData(QList<FileData> *files);
    void setCategory(const QString &category);
    void rebuild();
    void sort(SortCriteria criteria);
    void updateView();

    // **New**: For search
public slots:
    void setSearchTerm(const QString &term);

signals:
    // Emitted whenever selection changes to update toolbar states
    void selectionInfoChanged(int selectedCount, bool allSelected, bool noneSelected);

public slots:
    void onSelectAllToggled();
    void onRenameRequested();
    void onDeleteRequested();

    void fileFavoriteToggled(int fileIndex, bool isFav);
    void fileSelectedToggled(int fileIndex, bool isSelected);

private:
    QStackedWidget *stackedWidget;
    QList<FileData> *allFiles;
    QString currentCategory;

    // **New**: Store user-typed text
    QString searchTerm;

    QWidget* createCategoryPage(const QList<FileData> &files);
    QList<FileData> filterFilesByCategory(const QString &category) const;
    void updateSelectionInfo();
    QList<int> getCurrentPageFileIndices() const;
};

#endif // FILEHIERARCHYVIEW_H
