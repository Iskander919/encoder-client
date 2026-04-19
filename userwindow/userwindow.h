#ifndef USERWINDOW_H
#define USERWINDOW_H

#include <QWidget>

class UserWindow : public QWidget {
public:

    explicit UserWindow(QWidget *parent = nullptr);
    ~UserWindow();

private:

    void setupConnections();
    void setupUi();

};

#endif // USERWINDOW_H
