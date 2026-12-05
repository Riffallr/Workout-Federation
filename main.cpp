#include "mainwindow.h"
#include "databasemanager.h"
#include "logindialog.h"

#include "QApplication"
#include "QFile"
#include "QDebug"
#include "QIcon"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    if(!DatabaseManager::init()) {
        qDebug() << "Error: unable to start data base";
        return -1;
    }

    QApplication::setWindowIcon(QIcon(":/app_icon.png"));


    QFile styleFile(":/style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QString styleSheet = QString::fromUtf8(styleFile.readAll());
        a.setStyleSheet(styleSheet);
        styleFile.close();
        qDebug() << "styles succesfully loaded";
    } else {
        qDebug() << "Error: unable to load styles from resources";
    }

    LoginDialog login;
    if (login.exec() == QDialog::Accepted) {
        QString userRole = login.getRole();


        MainWindow w(userRole);
        w.show();
        return a.exec();
    }

    return 0;
}
