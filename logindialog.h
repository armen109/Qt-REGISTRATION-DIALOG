#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QMap>
#include <QString>

class QLabel;
class QLineEdit;
class QPushButton;
class QVBoxLayout;


class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

    static QMap<QString, QString> users;

private:
    QLabel *logoLabel;
    QLineEdit *usernameEdit;
    QLineEdit *passwordEdit;
};
#endif
