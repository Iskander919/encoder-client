#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow{parent} {

    setupUi();
    setupConnections();

}

MainWindow::~MainWindow() {

    delete(userWindow);

}

/**
 * @brief MainWindow::setupUi that setups ui elements of MainWindow
 * @param
 * @return
 */
void MainWindow::setupUi() {

    /*
     * definig central widget(MainWindow) and layout
     */

    mainStack = new QStackedWidget(this);
    setCentralWidget(mainStack);


    mainPage   = new QWidget();
    userWindow = new UserWindow();
    guestWindow = new GuestWindow();

    mainStack -> addWidget(mainPage);
    mainStack -> addWidget(userWindow);
    mainStack -> addWidget(guestWindow);

    QVBoxLayout *layout = new QVBoxLayout(mainPage);

    /*
     * defining head label
     */
    QLabel *header = new QLabel("Security App");
    layout -> addWidget(header);
    header -> setStyleSheet("border: 3px solid black; font-size: 16px;");
    header -> setAlignment(Qt::AlignCenter);


    /*
     * defining buttons
     */

    signInButton = new QPushButton("Sign in");
    signUpButton = new QPushButton("Sign up");

    closeButton  = new QPushButton("Close app");


    layout -> addWidget(signInButton);
    layout -> addWidget(signUpButton);
    layout -> addWidget(closeButton);

    resize(400, 400);
    setWindowTitle("Iskander's Security App");


}

/**
 * @brief MainWindow::setupConnections() - function that setups connections between slots and signals
 * @param
 * @return
 */
void MainWindow::setupConnections() {

    connect(closeButton, &QPushButton::clicked, this, &QWidget::close); // connecting Close button

    connect(signUpButton, &QPushButton::clicked, this, &MainWindow::signUpClicked); // connecting Sign up button

    connect(signInButton, &QPushButton::clicked, this, &MainWindow::signInClicked); // connecting Sign in button

}

/**
 * @brief MainWindow::signUpClicked
 */
void MainWindow::signUpClicked() {

    AuthDialog authDialog(this); // "this" is a parent widget (MainWindow)

    authDialog.exec();

}

/**
 * @brief MainWindow::signInClicked
 */
void MainWindow::signInClicked() {

    SignInDialog SignInDialogObj(this); // "this" is a parent widget (MainWindow)
    int returnCode = SignInDialogObj.exec();

    if (returnCode == 10) {

        qDebug() << "Signing in accepted: go to USER window";
        mainStack -> setCurrentWidget(userWindow);

    }

    else if (returnCode == 20) {

        qDebug() << "Signing in accepted: go to GUEST window";
        mainStack -> setCurrentWidget(guestWindow);

    }

    else qDebug() << "Signing in is not accepted";

}



