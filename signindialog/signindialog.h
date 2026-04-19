#ifndef SIGNINDIALOG_H
#define SIGNINDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include "network_manager.h"

class SignInDialog : public QDialog {
public:

    explicit SignInDialog(QWidget *parent = nullptr);

private:
    // button that sends email if password and login are correct
    QPushButton *confirmButton      = nullptr;

    // button that returns "accept" if otp code is correct
    QPushButton *finalConfirmButton = nullptr;

    // login as guest button
    QPushButton *loginAsGuestButton = nullptr;

    QLineEdit *loginForm    = nullptr;

    QLineEdit *passwordForm = nullptr;

    QLineEdit *codeForm     = nullptr;

    QString usernameToRequest;

    // OTP *otp = nullptr;

    void setSignInDialogUi();
    void setSignInDialogConnections();

    void updateConfirmButton();

private slots:
    void confirmClicked();
    void finalConfirmClicked();
    void loginAsGuestClicked();

    void passwordFormChanged();
    void loginFormChanged();

};

#endif // SIGNINDIALOG_H
