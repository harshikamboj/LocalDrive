#include "SearchBar.h"

SearchBar::SearchBar(QWidget *parent)
    : QLineEdit(parent)
{
    setPlaceholderText("Search...");
    setClearButtonEnabled(true);
    setStyleSheet(
        "QLineEdit { font-size: 14px; padding: 6px; background-color: #ECECEC; border-radius: 4px; color: #000000; }"
        "QLineEdit:focus { background-color: #FFFFFF; }"
        );
}
