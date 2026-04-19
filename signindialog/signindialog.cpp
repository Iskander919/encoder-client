#include "signindialog.h"
#include <iostream>

SignInDialog::SignInDialog(QWidget *parent) : QDialog(parent) {

    this -> usernameToRequest = "";

    setWindowModality(Qt::WindowModality::WindowModal);
    setFixedSize(200, 250);

    setSignInDialogUi();
    setSignInDialogConnections();

}

/**
 * @brief SignInDialog::setSignInDialogUi
 */
void SignInDialog::setSignInDialogUi() {

    setWindowTitle("Sign In");

    QVBoxLayout *signInLayout = new QVBoxLayout(this);

    // defining login label
    QLabel *labelLogin = new QLabel;
    labelLogin -> setText("Login: ");

    // defining password label
    QLabel *labelPassword = new QLabel;
    labelPassword -> setText("Password: ");

    // defining otp code label
    QLabel *labelCode = new QLabel;
    labelCode -> setText("Code: ");

    loginForm    = new QLineEdit(this);

    passwordForm = new QLineEdit(this);

    codeForm     = new QLineEdit(this);

    signInLayout -> addWidget(labelLogin); // "Enter login" label
    signInLayout -> addWidget(loginForm);  // login line edit


    signInLayout -> addWidget(labelPassword); // "Enter password" label
    signInLayout -> addWidget(passwordForm);  // password line edit

    signInLayout -> addWidget(labelCode); // "Enter code" label
    signInLayout -> addWidget(codeForm);  // code line edit
    codeForm -> setEnabled(false);

    // defining "Send code" button:
    confirmButton = new QPushButton("Send code", this);
    signInLayout -> addWidget(confirmButton);
    confirmButton -> setEnabled(false);

    // defining "Confirm" button:
    finalConfirmButton = new QPushButton("Confirm");
    signInLayout -> addWidget(finalConfirmButton);
    finalConfirmButton -> setEnabled(false);

    // defining "Login as guest button"
    loginAsGuestButton = new QPushButton("Login as guest");
    signInLayout -> addWidget(loginAsGuestButton);

}

/**
 * @brief SignInDialog::setSignInDialogConnections
 */
void SignInDialog::setSignInDialogConnections() {

    connect(confirmButton, &QPushButton::clicked, this, &SignInDialog::confirmClicked);

    connect(loginForm, &QLineEdit::textChanged, this, &SignInDialog::loginFormChanged);

    connect(passwordForm, &QLineEdit::textChanged, this, &SignInDialog::passwordFormChanged);

    connect(finalConfirmButton, &QPushButton::clicked, this, &SignInDialog::finalConfirmClicked);

    connect(loginAsGuestButton, &QPushButton::clicked, this, &SignInDialog::loginAsGuestClicked);

}

/**
 * @brief SignInDialog::confirmClicked - handler of "Send Email button"
 */
void SignInDialog::confirmClicked() {

    QString loginToCheck = loginForm -> text();
    QString passwordToCheck = passwordForm -> text();

    QJsonObject jsonObj = {{"login", loginToCheck}};

    NetworkManager::instance().request(NetworkManager::HttpMethod::GET,
                                       "/users", jsonObj);

}

/**
 * @brief SignInDialog::loginFormChanged
 */
void SignInDialog::loginFormChanged() {

    updateConfirmButton();

}

/**
 * @brief SignInDialog::passwordFormChanged
 */
void SignInDialog::passwordFormChanged() {

    updateConfirmButton();

}

/**
 * @brief SignInDialog::updateConfirmButton
 */
void SignInDialog::updateConfirmButton() {

    bool loginIsEmpty = loginForm -> text().isEmpty();
    bool passwordIsEmpty = passwordForm -> text().isEmpty();

    confirmButton -> setEnabled(!loginIsEmpty && !passwordIsEmpty);

}

/**
 * @brief SignInDialog::finalConfirmClicked
 */
void SignInDialog::finalConfirmClicked() {

    QString userEnteredCode = codeForm -> text();

    /*
    if(otp -> otpCodeAccepted(userEnteredCode)) {

        qDebug() << "OTP code accepted";

        otp -> deleteCode();

        this -> done(10);

        return;

    }

    qDebug() << "OTP code is not accepted";

    otp -> deleteCode();
*/
    return;

}

/**
 * @brief SignInDialog::loginAsGuestClicked
 */
void SignInDialog::loginAsGuestClicked() {

    this -> done(20);

}

