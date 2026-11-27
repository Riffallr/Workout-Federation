#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "QMainWindow"
#include "QWidget"
#include "QVBoxLayout"
#include "QHBoxLayout"
#include "QPushButton"
#include "QLabel"
#include "QFile"
#include "QPainter"
#include "QPainterPath"
#include "QDesktopServices"
#include "QUrl"
#include "QStackedWidget"
#include "QPropertyAnimation"
#include "QGraphicsOpacityEffect"
#include "QGraphicsDropShadowEffect"
#include "QMouseEvent"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void createUI();
    void switchPage(int index);
    QWidget* createDashboardPage();

    QWidget *centralWidget;
    QStackedWidget *pages;
    QPoint m_dragPosition;

    QList<QPushButton*> menuButtons;
};

#endif // MAINWINDOW_H
