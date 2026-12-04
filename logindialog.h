#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include "QDialog"
#include "QComboBox"
#include "QLineEdit"
#include "QPushButton"
#include "QLabel"

#include "QVBoxLayout"
#include "QSqlQuery"
#include "QDebug"

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr);
    QString getRole() const {
        return selectedRole;
    }
private slots:
    void checkLogin();
private:
    QComboBox *roleCombo;
    QLineEdit *passInput;
    QLabel *errorLabel;
    QString selectedRole;
};

#endif // LOGINDIALOG_H
