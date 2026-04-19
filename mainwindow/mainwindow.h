#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

#include "guestwindow.h"
#include "signupdialog.h"
#include "signindialog.h"
#include "userwindow.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:

    // decalring widgets as class fields
    QPushButton *signInButton = nullptr;
    QPushButton *signUpButton = nullptr;

    QPushButton *closeButton = nullptr;



    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:

    void setupUi();
    void setupConnections();

    // declaring widgets:
    QStackedWidget *mainStack = nullptr;

    QWidget     *mainPage    = nullptr;
    UserWindow  *userWindow  = nullptr;
    GuestWindow *guestWindow = nullptr;

private slots:

    void signUpClicked();
    void signInClicked();


};

#endif // MAINWINDOW_H
