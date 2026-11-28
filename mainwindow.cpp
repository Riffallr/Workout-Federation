#include "mainwindow.h"


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    resize(1100, 700);

    createUI();
}

MainWindow::~MainWindow() {}

void MainWindow::createUI() {
    centralWidget = new QWidget(this);
    centralWidget->setObjectName("MainCentral");
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // sidebar (left side menu)
    QWidget *sidebar = new QWidget();
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(240);
    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(15, 30, 15, 30);
    sidebarLayout->setSpacing(10);

    QLabel *logo = new QLabel("WORKOUT\nFEDERATION");
    logo->setStyleSheet("color: white; font-size: 20px; font-weight: 900; margin-bottom: 30px;");
    sidebarLayout->addWidget(logo);

    QStringList menuItems = {"Главная", "Спортсмены", "Заявки", "Судейство", "Протоколы"};
    for (int i = 0; i < menuItems.size(); ++i) {
        QPushButton *btn = new QPushButton(menuItems[i]);
        btn->setProperty("class", "menu-btn");
        btn->setCheckable(true);
        btn->setCursor(Qt::PointingHandCursor);
        if (i == 0) {
            btn->setChecked(true);
        }
        connect(btn, &QPushButton::clicked, this, [this, i]() {
            switchPage(i);
        });

        menuButtons.append(btn);
        sidebarLayout->addWidget(btn);
    }
    sidebarLayout->addStretch();

    QLabel *footerText = new QLabel("Версия 1.1\nАвтор: Riffall");
    footerText->setStyleSheet("color: #666666; font-size: 12px; padding-left: 20px; margin-bottom: 10px; font-family: 'Segoe UI', Mluvka, sans-serif; font-weight: bold;");
    footerText->setAlignment(Qt::AlignLeft | Qt::AlignBottom);


    sidebarLayout->addWidget(footerText);
    mainLayout->addWidget(sidebar);

    // right side(content)
    QWidget *contentArea = new QWidget();
    contentArea->setObjectName("contentArea");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentArea);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    // top(on top words)
    QWidget *topBar = new QWidget();
    topBar->setFixedHeight(50);
    QHBoxLayout *topBarLayout = new QHBoxLayout(topBar);
    topBarLayout->setContentsMargins(20, 0, 0, 0);

    QLabel *pageTitle = new QLabel("Обзор");
    pageTitle->setProperty("class", "subtitle");
    topBarLayout->addWidget(pageTitle);
    topBarLayout->addStretch();

    QPushButton *btnMin = new QPushButton("—");
    btnMin->setProperty("class", "win-ctrl");
    btnMin->setCursor(Qt::PointingHandCursor);
    connect(btnMin, &QPushButton::clicked, this, &QWidget::showMinimized);

    QPushButton *btnClose = new QPushButton("✕");
    btnClose->setProperty("class", "win-ctrl close-btn");
    btnClose->setCursor(Qt::PointingHandCursor);
    connect(btnClose, &QPushButton::clicked, this, &QWidget::close);

    topBarLayout->addWidget(btnMin);
    topBarLayout->addWidget(btnClose);
    contentLayout->addWidget(topBar);

    // pages
    pages = new QStackedWidget();
    pages->addWidget(createDashboardPage());

    // for empty pages
    for (int i = 1; i < 5; ++i) {
        QWidget *emptyPage = new QWidget();
        QVBoxLayout *vbox = new QVBoxLayout(emptyPage);
        QLabel *lbl = new QLabel("Раздел в разработке..."); // <-- Исправлено
        lbl->setAlignment(Qt::AlignCenter);
        lbl->setStyleSheet("color: #666; font-size: 24px;");
        vbox->addWidget(lbl);
        pages->addWidget(emptyPage);
    }

    contentLayout->addWidget(pages);
    mainLayout->addWidget(contentArea);
}

// main page
QWidget* MainWindow::createDashboardPage() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(20);

    QLabel *title = new QLabel("Добро пожаловать в систему");
    title->setProperty("class", "title");
    layout->addWidget(title);

    QLabel *subtitle = new QLabel("Управление соревнованиями по воркауту (дисциплина Фристайл)");
    subtitle->setProperty("class", "subtitle");
    layout->addWidget(subtitle);

    QHBoxLayout *cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(20);

    QStringList cardTitles = {"Всего спортсменов", "Активных заявок", "Судей", "Соревнований"};
    QStringList cardValues = {"156", "24", "12", "3"};

    for (int i = 0; i < 4; ++i) {
        QFrame *card = new QFrame();
        card->setProperty("class", "card");
        card->setFixedHeight(120);

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        QLabel *valLbl = new QLabel(cardValues[i]);
        valLbl->setStyleSheet("color: #FF5722; font-size: 32px; font-weight: bold;");

        QLabel *titleLbl = new QLabel(cardTitles[i]);
        titleLbl->setStyleSheet("color: #A0A0A0; font-size: 13px;");

        cardLayout->addWidget(valLbl);
        cardLayout->addWidget(titleLbl);
        cardsLayout->addWidget(card);
    }
    layout->addLayout(cardsLayout);

    QPushButton *actionBtn = new QPushButton("Создать новое соревнование");
    actionBtn->setProperty("class", "primary-btn");
    actionBtn->setFixedWidth(250);
    actionBtn->setCursor(Qt::PointingHandCursor);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(actionBtn);
    btnLayout->addStretch();
    layout->addLayout(btnLayout);

    layout->addStretch();
    return page;
}

void MainWindow::switchPage(int index) {
    for (int i = 0; i < menuButtons.size(); ++i) {
        menuButtons[i]->setChecked(i == index);
    }

    QWidget *currentWidget = pages->currentWidget();
    QWidget *nextWidget = pages->widget(index);

    if (currentWidget == nextWidget) return;

    pages->setCurrentIndex(index);

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(nextWidget);
    nextWidget->setGraphicsEffect(effect);

    QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
    animation->setDuration(500);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->start(QAbstractAnimation::DeleteWhenStopped);

    connect(animation, &QPropertyAnimation::finished, [nextWidget]() {
        nextWidget->setGraphicsEffect(nullptr);
    });
}

void MainWindow::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event){
    if (event->buttons() & Qt::LeftButton) {
        move(event->globalPosition().toPoint() - m_dragPosition);
        event->accept();
    }
}

void MainWindow::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QPainterPath path;
    path.addRoundedRect(rect(), 15, 15);

    painter.fillPath(path, QColor("#121212"));
}



