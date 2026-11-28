#include "mainwindow.h"
#include "QApplication"
#include "QFile"
#include "QDebug"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QApplication::setWindowIcon(QIcon(":/app_icon.png"));

    QFile styleFile(":/style.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QString styleSheet = QString::fromUtf8(styleFile.readAll());
        a.setStyleSheet(styleSheet);
        styleFile.close();
        qDebug() << "Стили успешно загружены из ресурсов!";
    } else {
        qDebug() << "Ошибка: не удалось загрузить стили из ресурсов.";
    }

    MainWindow w;
    w.show();
    return a.exec();
}
