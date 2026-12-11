#include "logindialog.h"

LoginDialog::LoginDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Авторизация");
    setFixedSize(400,350);
    setStyleSheet("QDialog {background-color: #1E1E1E; color: white; }"
                  "QLabel { color: white; font-size: 14px; }"
                  "QLineEdit, QComboBox {background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 8px; border-radius: 4px; font-size: 14px; }"
                  "QPushButton {background-color: #FF5722; color: white; border: none; border-radius: 6px; padding: 10px; font-weight: bold; font-size: 14px; }"
                  "QPushButton:hover {background-color: #E64A19; }");

    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *title = new QLabel("Вход в систему");
    title->setStyleSheet("font-size: 20px; font-weight: bold; margin-bottom: 15px; color: #FF5722;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    layout->addWidget(new QLabel("Выберите роль:"));
    roleCombo = new QComboBox();
    roleCombo->addItems({"Администратор", "Секретарь", "Судья"});
    layout->addWidget(roleCombo);

    layout->addWidget(new QLabel("Пароль: "));
    passInput = new QLineEdit();
    passInput->setEchoMode(QLineEdit::Password);
    layout->addWidget(passInput);

    errorLabel = new QLabel("");
    errorLabel->setStyleSheet("color: #E53935;");
    layout->addWidget(errorLabel);

    QPushButton *btnLogin = new QPushButton("Войти");
    btnLogin->setCursor(Qt::PointingHandCursor);
    connect(btnLogin, &QPushButton::clicked, this, &LoginDialog::checkLogin);
    layout->addWidget(btnLogin);

    QLabel *footerText = new QLabel("Версия 1.9.6 Автор: Riffall");
    footerText->setStyleSheet("color: #666666; font-size: 12px; padding-left: 15px; margin-bottom: 10px; font-family: 'Segoe UI', Mluvka, sans-serif; font-weight: bold;");
    footerText->setAlignment(Qt::AlignCenter | Qt::AlignBottom);

    layout->addWidget(footerText);
}

void LoginDialog::checkLogin(){
    QString role = roleCombo->currentText();
    QString pass = passInput->text();

    QSqlQuery query;
    query.prepare("SELECT * FROM users WHERE role = :role AND password = :pass");
    query.bindValue(":role", role);
    query.bindValue(":pass", pass);

    if (query.exec() && query.next()) {
        selectedRole = role;
        accept();
    } else {
        errorLabel->setText("Неверный пароль!");
        passInput->clear();
    }
}
