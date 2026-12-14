#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "QMainWindow"
#include "QWidget"
#include "QVBoxLayout"
#include "QHBoxLayout"
#include "QPushButton"
#include "QLabel"
#include "QFile"
#include "QFileDialog"
#include "QTextStream"
#include "QStringConverter"
#include "QPainter"
#include "QPainterPath"
#include "QDesktopServices"
#include "QUrl"
#include "QStackedWidget"
#include "QPropertyAnimation"
#include "QGraphicsOpacityEffect"
#include "QGraphicsDropShadowEffect"
#include "QMouseEvent"
#include "QTableWidget"
#include "QHeaderView"
#include "QSql"
#include "QSqlError"
#include "QDialog"
#include "QFormLayout"
#include "QLineEdit"
#include "QDialogButtonBox"
#include "QSqlQuery"
#include "QComboBox"
#include "QDoubleSpinBox"
#include "QList"
#include "QMessageBox"
#include "QDateEdit"


class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QString userRole, QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    void createUI();
    void switchPage(int index);
    QWidget* createDashboardPage();

    QWidget* createAthletesPage();

    QWidget *centralWidget;
    QStackedWidget *pages;
    QPoint m_dragPosition;

    QList<QPushButton*> menuButtons;

    void loadAthletesData();

    QString currentRole;

    QWidget* createJudgingPage();

    QWidget* createApplicationsPage();
    QWidget* createProtocolsPage();


    QWidget* createCompetitionsPage();

    QComboBox *branchFilter;
    int currentBranchId = 0;
private slots:
    void addAthlete();
    void deleteAthlete();
    void editAthlete(const QModelIndex &index);

    void addApplication();
    void updateApplicationStatus();

    void addCompetition();

    void rejectApplication();
};

#endif // MAINWINDOW_H
