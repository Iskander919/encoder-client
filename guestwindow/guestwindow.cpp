#include "guestwindow.h"

/**
 * @brief UserWindow::UserWindow
 * @param parent
 * @return none
 */
GuestWindow::GuestWindow(QWidget *parent) : QWidget{parent} {

    setupUi();


}

/**
 * @brief UserWindow::~UserWindow
 * @param none
 * @return none
 */
GuestWindow::~GuestWindow() {

}

/**
 * @brief MainWindow::setupUi
 * @param none
 * @return none
 */
void GuestWindow::setupUi() {

    layout = new QVBoxLayout(this);

    msgLabel = new QLabel("Enter the message you want to encrypt: ");
    encryptedLabel = new QLabel("Encrypted message (GOST 34.12 - 2015): ");

    msgEdit       = new QLineEdit();
    encryptedEdit = new QLineEdit();
    encryptedEdit -> setReadOnly(true);

    layout -> addWidget(msgLabel);
    layout -> addWidget(msgEdit);

    layout -> addWidget(encryptedLabel);
    layout -> addWidget(encryptedEdit);

    layout -> addStretch(10);

}
