#include "MainWindow.h"
#include "Sidebar.h"
#include "SearchBar.h"
#include "Toolbar.h"
#include "FileHierarchyView.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QDebug>
#include <QPalette>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // White background
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setAutoFillBackground(true);
    setPalette(pal);

    // Initialize sample data
    allFiles = {
        { "pdf.png",    "ProjectPlan.pdf",   ".pdf",  false, false, QDateTime(QDate(2023,1,10), QTime(0,0)) },
        { "excel.png",  "Financials.xlsx",   ".xlsx", false, false, QDateTime(QDate(2023,2,15), QTime(12,0)) },
        { "word.png",   "Resume.docx",       ".docx", false, false, QDateTime(QDate(2022,11,5), QTime(8,30)) },
        { "ppt.png",    "Slides.pptx",       ".pptx", false, false, QDateTime(QDate(2023,3,1), QTime(9,0)) },
        { "music.png",  "Song.mp3",          ".mp3",  false, false, QDateTime(QDate(2023,1,25), QTime(15,0)) },
        { "video.png",  "Vacation.mp4",      ".mp4",  false, false, QDateTime(QDate(2023,2,20), QTime(10,15)) },
        { "image.png",  "Screenshot.png",    ".png",  false, false, QDateTime(QDate(2023,1,5), QTime(16,45)) },
        { "image.png",  "Portrait.jpg",      ".jpg",  false, false, QDateTime(QDate(2022,12,30), QTime(11,30)) },
        { "video.png",  "Clip.avi",          ".avi",  false, false, QDateTime(QDate(2023,2,1), QTime(14,20)) },
        { "doc.png",    "OldDoc.doc",        ".doc",  false, false, QDateTime(QDate(2021,6,15), QTime(9,30)) },
        { "excel.png",  "Stats.csv",         ".csv",  false, false, QDateTime(QDate(2023,1,20), QTime(10,0)) },
        { "image.png",  "Vector.svg",        ".svg",  false, false, QDateTime(QDate(2023,3,5), QTime(13,0)) },
        { "txt.png",    "Notes.txt",         ".txt",  false, false, QDateTime(QDate(2023,2,28), QTime(7,45)) },
        { "image.png",  "Logo.bmp",          ".bmp",  false, false, QDateTime(QDate(2022,12,1), QTime(8,0)) },
        { "pdf.png",    "Manual.rtf",        ".rtf",  false, false, QDateTime(QDate(2023,1,15), QTime(9,0)) },
        { "video.png",  "Demo.flv",          ".flv",  false, false, QDateTime(QDate(2023,3,10), QTime(10,30)) },
        { "image.png",  "Animation.gif",     ".gif",  false, false, QDateTime(QDate(2023,2,10), QTime(12,15)) },
        { "ppt.png",    "OldSlides.ppt",     ".ppt",  false, false, QDateTime(QDate(2023,1,1), QTime(14,0)) },
        { "doc.png",    "WebDoc.html",       ".html", false, false, QDateTime(QDate(2022,11,20), QTime(16,0)) },
        { "random.png", "CustomFile.xyz",    ".xyz",  false, false, QDateTime(QDate(2023,2,5), QTime(11,0)) }
    };

    // Central widget
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);

    // Top bar: SearchBar & Toolbar
    QHBoxLayout *topBar = new QHBoxLayout();
    topBar->setContentsMargins(10,10,10,10);
    topBar->setSpacing(10);

    SearchBar *searchBar = new SearchBar(this);
    topBar->addWidget(searchBar, 1);

    Toolbar *toolbar = new Toolbar(this);
    topBar->addWidget(toolbar, 0);

    mainLayout->addLayout(topBar, 0);

    // Main content: Sidebar & FileHierarchyView
    QHBoxLayout *contentLayout = new QHBoxLayout();
    contentLayout->setContentsMargins(10,0,10,10);
    contentLayout->setSpacing(10);

    Sidebar *sidebar = new Sidebar(this);
    contentLayout->addWidget(sidebar, 0);

    FileHierarchyView *fileView = new FileHierarchyView(this);
    fileView->setFileData(&allFiles);
    contentLayout->addWidget(fileView, 1);

    mainLayout->addLayout(contentLayout, 1);

    // Connect signals
    connect(sidebar, &Sidebar::categorySelected, fileView, &FileHierarchyView::setCategory);
    connect(toolbar, &Toolbar::sortRequested, [fileView](int criteria){
        SortCriteria sc = static_cast<SortCriteria>(criteria);
        fileView->sort(sc);
    });
    connect(toolbar, &Toolbar::renameRequested, fileView, &FileHierarchyView::onRenameRequested);
    connect(toolbar, &Toolbar::deleteRequested, fileView, &FileHierarchyView::onDeleteRequested);
    connect(toolbar, &Toolbar::selectAllToggled, fileView, &FileHierarchyView::onSelectAllToggled);
    connect(fileView, &FileHierarchyView::selectionInfoChanged, toolbar, &Toolbar::onSelectionInfoChanged);

    // **New**: connect search bar to fileView
    // We'll do partial substring matching (case-insensitive)
    connect(searchBar, &QLineEdit::textChanged, fileView, &FileHierarchyView::setSearchTerm);

    setWindowTitle("Local Drive Client");
    resize(1000, 600);
}

void MainWindow::showWindow()
{
    show();
}

void MainWindow::loadUserPreferences()
{
    qDebug() << "Loading user preferences...";
}
