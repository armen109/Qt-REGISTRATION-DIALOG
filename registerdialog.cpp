#include "registerdialog.h"
#include "logindialog.h"
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QPixmap>
#include <QString>
#include <QPushButton>


RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Register");
    setMinimumSize(400, 300);

    logoLabel = new QLabel(this);
    QPixmap logo(":/images/logo.png");
    logoLabel->setPixmap(logo.scaled(200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    logoLabel->setAlignment(Qt::AlignCenter);

    usernameEdit = new QLineEdit(this);
    usernameEdit->setPlaceholderText("Username");
    QRegularExpression userRe("^[A-Za-z0-9_]{3,30}$");
    usernameEdit->setValidator(new QRegularExpressionValidator(userRe, this));

    passwordEdit = new QLineEdit(this);
    passwordEdit->setPlaceholderText("Password");
    QRegularExpression passRe("^.{6,10}$");
    passwordEdit->setValidator(new QRegularExpressionValidator(passRe, this));

    QLabel *title = new QLabel(tr("<h2>Registration</h2>"));
    title->setAlignment(Qt::AlignCenter);

    QPushButton *registerButton = new QPushButton("Register", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addWidget(logoLabel);
    layout->addWidget(usernameEdit);
    layout->addWidget(passwordEdit);
    layout->addWidget(registerButton, 0, Qt::AlignHCenter);
    setLayout(layout);

    auto validateField = [](QLineEdit *field) {
        if (field->hasAcceptableInput())
            field->setStyleSheet("");
        else
            field->setStyleSheet("border: 2px solid red;");
    };

    connect(usernameEdit, &QLineEdit::textChanged, this, [this, validateField]() {
        validateField(usernameEdit);
    });
    connect(passwordEdit, &QLineEdit::textChanged, this, [this, validateField]() {
        validateField(passwordEdit);
    });

    connect(registerButton, &QPushButton::clicked, this, [this](){
        if(usernameEdit->hasAcceptableInput() && passwordEdit
            ->hasAcceptableInput()){
            QString username = usernameEdit->text();
            QString password = passwordEdit->text();

            LoginDialog::users[username] = password;

            accept();
        }else {
            if(!usernameEdit->hasAcceptableInput())
                usernameEdit->setStyleSheet("border: 2px solid red;");
            if(!passwordEdit->hasAcceptableInput())
                passwordEdit->setStyleSheet("border: 2px solid red;");
        }
    });

}

RegisterDialog::~RegisterDialog() = default;
