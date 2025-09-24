#include "logindialog.h"
#include "registerdialog.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QPixmap>

QMap<QString, QString> LoginDialog::users;
LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Sign in"));
    setMinimumSize(400, 300);

    logoLabel = new QLabel(this);
    QPixmap logo(":/images/logo.png");
    logoLabel->setPixmap(logo.scaled(80, 80, Qt::KeepAspectRatio,Qt::SmoothTransformation));
    logoLabel->setAlignment(Qt::AlignCenter);

    usernameEdit = new QLineEdit(this);
    usernameEdit->setPlaceholderText("Username");
    QRegularExpression userRe("^[A-Za-z0-9_]{3,20}$");
    usernameEdit->setValidator(new QRegularExpressionValidator(userRe, this));

    passwordEdit = new QLineEdit(this);
    passwordEdit->setPlaceholderText("Password");
    QRegularExpression passRe("^.{6,10}$");
    passwordEdit->setValidator(new QRegularExpressionValidator(passRe, this));



    QLabel *title = new QLabel(tr("<h2>Login</h2>"));
    title->setAlignment(Qt::AlignCenter);

    QPushButton *closeButton = new QPushButton(tr("Close"),this);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::reject);

    QPushButton *submitButton = new QPushButton(tr("Submit"),this);

    QPushButton *registerButton = new QPushButton(tr("Register"),this);
    connect(registerButton, &QPushButton::clicked, this, [this]() {
        RegisterDialog regDlg(this);
        regDlg.exec();
    });

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addStretch(1);
    layout->addWidget(logoLabel);
    layout->addWidget(usernameEdit);
    layout->addWidget(passwordEdit);
    layout->addWidget(submitButton,0, Qt::AlignCenter);
    layout->addWidget(registerButton,0, Qt::AlignCenter);
    layout->addWidget(closeButton, 0, Qt::AlignCenter);

    setLayout(layout);

    auto validateField = [](QLineEdit *field) {
        if(field->hasAcceptableInput()) {
            field->setStyleSheet("");
        }else {
            field->setStyleSheet("border: 2px solid red");
        }
    };

    connect(usernameEdit, &QLineEdit::textChanged, this, [this, validateField] () {
        validateField(usernameEdit);
    });

    connect(passwordEdit, &QLineEdit::textChanged, this, [this, validateField] () {
        validateField(passwordEdit);
    });

    connect(submitButton, &QPushButton::clicked,this,[this](){
        QString username = usernameEdit->text();
        QString password = passwordEdit->text();

        if(LoginDialog::users.contains(username)&& LoginDialog::users[username]==password) {
          accept();
        } else {
            usernameEdit->setStyleSheet("border: 2px solid red;");
            passwordEdit->setStyleSheet("border: 2px solid red;");
        }
    });
}

LoginDialog::~LoginDialog()= default;

