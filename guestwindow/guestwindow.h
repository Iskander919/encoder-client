#ifndef GUESTWINDOW_H
#define GUESTWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>

class GuestWindow : public QWidget {

public:

    explicit GuestWindow(QWidget *parent = nullptr);
    ~GuestWindow();

private:

    void setupUi();
    void setupConnections();

    QVBoxLayout *layout = nullptr;

    QLineEdit *msgEdit = nullptr;
    QLineEdit *encryptedEdit = nullptr;

    QLabel *msgLabel = nullptr;
    QLabel *encryptedLabel = nullptr;

};

#endif // GUESTWINDOW_H
