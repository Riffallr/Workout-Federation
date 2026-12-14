#include "mainwindow.h"


MainWindow::MainWindow(QString userRole, QWidget *parent) : QMainWindow(parent), currentRole(userRole) {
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

    QStringList menuItems = {"Главная", "Спортсмены", "Заявки", "Судейство", "Протоколы", "Соревнования"};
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

        if (currentRole == "Судья") {
            if (i == 1 || i == 2) {
                btn->hide();
            }
        } else if (currentRole == "Секретарь") {
            if (i == 3) {
                btn->hide();
            }
        }

        menuButtons.append(btn);
        sidebarLayout->addWidget(btn);
    }
    sidebarLayout->addStretch();

    QLabel *footerText = new QLabel("Версия 2.0.0\nАвтор: Riffall");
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

    QLabel *roleLabel = new QLabel("Вы вошли как: " + currentRole);
    roleLabel->setProperty("class", "subtitle");
    roleLabel->setStyleSheet("color: #FF5722; font-weight: bold; font-size: 14px;");
    topBarLayout->addWidget(roleLabel);
    topBarLayout->addStretch();

    QLabel *branchLabel = new QLabel("Филиал:");
    branchLabel->setStyleSheet("color: #A0A0A0; font-size: 12px; margin-left: 20px;");
    topBarLayout->addWidget(branchLabel);

    branchFilter = new QComboBox();
    branchFilter->setStyleSheet("background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; border-radius: 4px; min-width: 150px;");
    branchFilter->addItem("Все филиалы", 0); // id = 0

    QSqlQuery qBranches;
    qBranches.exec("SELECT id, name FROM branches");
    while (qBranches.next()) {
        branchFilter->addItem(qBranches.value(1).toString(), qBranches.value(0).toInt());
    }

    connect(branchFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        currentBranchId = branchFilter->itemData(idx).toInt();
        loadAthletesData();
        pages->removeWidget(pages->widget(2));
        pages->insertWidget(2, createApplicationsPage());
        pages->removeWidget(pages->widget(4));
        pages->insertWidget(4, createProtocolsPage());
        pages->removeWidget(pages->widget(5));
        pages->insertWidget(5, createCompetitionsPage());
        pages->removeWidget(pages->widget(0));
        pages->insertWidget(0, createDashboardPage());
        pages->setCurrentIndex(0);
    });
    topBarLayout->addWidget(branchFilter);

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
    pages->addWidget(createDashboardPage()); // 0
    pages->addWidget(createAthletesPage()); // 1
    pages->addWidget(createApplicationsPage()); // 2
    pages->addWidget(createJudgingPage()); // 3
    pages->addWidget(createProtocolsPage()); // 4
    pages->addWidget(createCompetitionsPage()); // 5

    loadAthletesData();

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

    QLabel *subtitle = new QLabel("Управление соревнованиями по воркауту");
    subtitle->setProperty("class", "subtitle");
    layout->addWidget(subtitle);

    QHBoxLayout *cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(20);

    int athletesCount = 0, appsCount = 0, judgesCount = 3, compsCount = 0;

    QSqlQuery q;
    if (currentBranchId == 0) {
        if (q.exec("SELECT COUNT(*) FROM athletes") && q.next()) athletesCount = q.value(0).toInt();
        if (q.exec("SELECT COUNT(*) FROM applications WHERE status = 'На рассмотрении'") && q.next()) appsCount = q.value(0).toInt();
        if (q.exec("SELECT COUNT(*) FROM competitions") && q.next()) compsCount = q.value(0).toInt();
    } else {
        q.prepare("SELECT COUNT(*) FROM athletes WHERE branch_id = :b");
        q.bindValue(":b", currentBranchId);
        if (q.exec() && q.next()) athletesCount = q.value(0).toInt();

        q.prepare("SELECT COUNT(*) FROM applications a "
                  "JOIN athletes ath ON a.athlete_name = ath.full_name "
                  "WHERE a.status = 'На рассмотрении' AND ath.branch_id = :b");
        q.bindValue(":b", currentBranchId);
        if (q.exec() && q.next()) appsCount = q.value(0).toInt();

        if (q.exec("SELECT COUNT(*) FROM competitions") && q.next()) compsCount = q.value(0).toInt();
    }


    QStringList cardTitles = {"Всего спортсменов", "Активных заявок", "Судей", "Соревнований"};
    QStringList cardValues = {
        QString::number(athletesCount),
        QString::number(appsCount),
        QString::number(judgesCount),
        QString::number(compsCount)
    };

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
    connect(actionBtn, &QPushButton::clicked, this, &MainWindow::addCompetition);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(actionBtn);
    btnLayout->addStretch();
    layout->addLayout(btnLayout);

    layout->addStretch();
    return page;
}

// athletes page
QWidget* MainWindow::createAthletesPage() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30,30,30,30);
    layout->setSpacing(20);

    QLabel *title = new QLabel("Список спортсменов");
    title->setProperty("class", "title");
    layout->addWidget(title);

    QPushButton *btnAdd = new QPushButton("Добавить спортсмена");
    btnAdd->setProperty("class", "primary-btn");
    btnAdd->setFixedWidth(200);
    btnAdd->setCursor(Qt::PointingHandCursor);
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addAthlete);

    QPushButton *btnDelete = new QPushButton("Удалить спортсмена");
    btnDelete->setProperty("class", "primary-btn");
    btnDelete->setFixedWidth(200);
    btnDelete->setCursor(Qt::PointingHandCursor);
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::deleteAthlete);


    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->addWidget(btnAdd);
    topLayout->addWidget(btnDelete);
    topLayout->addStretch();
    layout->addLayout(topLayout);

    QTableWidget *table = new QTableWidget();
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({"ID", "ФИО", "Клуб", "Разряд", "Тренер", "Возрастная группа", "Филиал"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);

    connect(table, &QTableWidget::doubleClicked, this, &MainWindow::editAthlete);

    layout->addWidget(table);
    // loadAthletesData();
    return page;
}


void MainWindow::switchPage(int index) {
    for (int i = 0; i < menuButtons.size(); ++i) {
        menuButtons[i]->setChecked(i == index);
    }

    if (index == 3) {
        pages->removeWidget(pages->widget(3));
        pages->insertWidget(3, createJudgingPage());
    }

    if (index == 4) {
        pages->removeWidget(pages->widget(4));
        pages->insertWidget(4, createProtocolsPage());
    }

    if (index == 5) {
        pages->removeWidget(pages->widget(5));
        pages->insertWidget(5, createCompetitionsPage());
    }

    QWidget *currentWidget = pages->currentWidget();
    QWidget *nextWidget = pages->widget(index);

    if (currentWidget == nextWidget) {
        return;
    }

    QTableWidget *table = nextWidget->findChild<QTableWidget*>();

    pages->setCurrentIndex(index);

    if (table) {
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(table->viewport());
        table->viewport()->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(1000);
        animation->setStartValue(0.0);
        animation->setEndValue(1.0);
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        connect(animation, &QPropertyAnimation::finished, [table]() {
            table->viewport()->setGraphicsEffect(nullptr);
        });
    } else {
        QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(nextWidget);
        nextWidget->setGraphicsEffect(effect);

        QPropertyAnimation *animation = new QPropertyAnimation(effect, "opacity");
        animation->setDuration(300);
        animation->setStartValue(0.0);
        animation->setEndValue(1.0);
        animation->start(QAbstractAnimation::DeleteWhenStopped);

        connect(animation, &QPropertyAnimation::finished, [nextWidget]() {
            nextWidget->setGraphicsEffect(nullptr);
        });
    }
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



void MainWindow::loadAthletesData() {
    QWidget *athletesPage = pages->widget(1);
    QTableWidget *table = athletesPage->findChild<QTableWidget*>();
    if (!table) {
        return;
    }
    table->setRowCount(0);

    QSqlQuery query;
    if (currentBranchId == 0) {
        query.exec("SELECT a.id, a.full_name, a.club, a.rank, a.trainer, a.age_group, b.name "
                   "FROM athletes a LEFT JOIN branches b ON a.branch_id = b.id");
    } else {
        query.prepare("SELECT a.id, a.full_name, a.club, a.rank, a.trainer, a.age_group, b.name "
                      "FROM athletes a LEFT JOIN branches b ON a.branch_id = b.id "
                      "WHERE a.branch_id = :b");
        query.bindValue(":b", currentBranchId);
        query.exec();
    }

    int row = 0;
    while(query.next()) {
        table->insertRow(row);

        QTableWidgetItem *idItem = new QTableWidgetItem(query.value(0).toString());
        table->setItem(row, 0, idItem);


        table->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        table->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        table->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        table->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
        table->setItem(row, 5, new QTableWidgetItem(query.value(5).toString()));
        table->setItem(row, 6, new QTableWidgetItem(query.value(6).toString()));
        row++;
    }

    table->setColumnHidden(0, true);
}

void MainWindow::addAthlete() {
    QDialog dialog(this);
    dialog.setWindowTitle("Добавление спортсмена");
    dialog.setStyleSheet("QDialog {background-color: #1E1E1E; color: white; }" "QLabel { color: white; } " "QLineEdit {background-color: #2A2A2A; color: white; border: 11px solid #444; padding: 5px; border-radius: 4px; }");

    QFormLayout *formLayout = new QFormLayout(&dialog);


    QLineEdit *nameInput = new QLineEdit(&dialog);
    QLineEdit *clubInput = new QLineEdit(&dialog);
    QLineEdit *rankInput = new QLineEdit(&dialog);
    QLineEdit *trainerInput = new QLineEdit(&dialog);
    QComboBox *ageCombo = new QComboBox(&dialog);
    ageCombo->addItems({"Юноши (13-16)", "Юниоры (16-18)", "Взрослые (18+)"});
    QComboBox *branchCombo = new QComboBox(&dialog);
    QSqlQuery qB;
    qB.exec("SELECT id, name FROM branches");
    while (qB.next()) {
        branchCombo->addItem(qB.value(1).toString(), qB.value(0).toInt());
    }
    formLayout->addRow("Филиал:", branchCombo);

    formLayout->addRow("ФИО:", nameInput);
    formLayout->addRow("Клуб:", clubInput);
    formLayout->addRow("Разряд:", rankInput);
    formLayout->addRow("Тренер:", trainerInput);
    formLayout->addRow("Возрастная группа:", ageCombo);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    formLayout->addRow(buttonBox);


    if(dialog.exec() == QDialog::Accepted) {
        if (nameInput->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Поле 'ФИО' не может быть пустым");
            return;
        }

        QSqlQuery query;
        query.prepare("INSERT INTO athletes (full_name, club, rank, trainer, age_group, branch_id) " "VALUES (:name, :club, :rank, :trainer, :age, :branch)");
        query.bindValue(":name", nameInput->text());
        query.bindValue(":club", clubInput->text());
        query.bindValue(":rank", rankInput->text());
        query.bindValue(":trainer", trainerInput->text());
        query.bindValue(":age", ageCombo->currentText());
        query.bindValue(":branch", branchCombo->currentData().toInt());


        if (query.exec()) {
            qDebug() << "athlete successfully added";
            loadAthletesData();
        } else {
            qDebug() << "Error: error of add athlete: " << query.lastError().text();
        }
    }
}

void MainWindow::deleteAthlete() {
    QWidget  *athletesPage = pages->widget(1);
    QTableWidget *table = athletesPage->findChild<QTableWidget*>();
    if (!table) {
        return;
    }

    int currentRow = table->currentRow();
    if (currentRow < 0) {
        qDebug() << "String is not selected";
        return;
    }


    QString name = table->item(currentRow, 0)->text();
    QSqlQuery query;
    query.prepare("DELETE FROM athletes WHERE id = :id");
    query.bindValue(":id", name);

    if (query.exec()) {
        qDebug() << "Athlete was deleted successfully: " << name;
        loadAthletesData();
    } else {
        qDebug() << "Error: athlete not deleted: " << query.lastError().text();
    }
}

void MainWindow::editAthlete(const QModelIndex &index) {
    if (!index.isValid()) {
        return;
    }

    QWidget *athletesPage = pages->widget(1);
    QTableWidget *table = athletesPage->findChild<QTableWidget*>();
    if (!table) {
        return;
    }

    int row = index.row();

    QString athleteId = table->item(row, 0)->text();

    QString currentName = table->item(row, 1)->text();
    QString currentClub = table->item(row, 2)->text();
    QString currentRank = table->item(row, 3)->text();
    QString currentTrainer = table->item(row, 4)->text();
    QString currentAge = table->item(row, 5)->text();

    QDialog dialog(this);
    dialog.setWindowTitle("Редактирование спортсмена");
    dialog.setStyleSheet("QDialog {background-color: #1E1E1E; color: white; }"
                         "QLabel { color: white; } "
                         "QLineEdit {background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; border-radius: 4px; }");
    QFormLayout *formLayout = new QFormLayout(&dialog);
    QLineEdit *nameInput = new QLineEdit(currentName, &dialog);
    QLineEdit *clubInput = new QLineEdit(currentClub, &dialog);
    QLineEdit *rankInput = new QLineEdit(currentRank, &dialog);
    QLineEdit *trainerInput = new QLineEdit(currentTrainer, &dialog);
    QComboBox *ageCombo = new QComboBox(&dialog);
    ageCombo->addItems({"Юноши (13-16)", "Юниоры (16-18)", "Взрослые (18+)"});
    ageCombo->setCurrentText(currentAge);

    formLayout->addRow("ФИО: ", nameInput);
    formLayout->addRow("Клуб: ", clubInput);
    formLayout->addRow("Разряд: ", rankInput);
    formLayout->addRow("Тренер: ", trainerInput);
    formLayout->addRow("Возрастная группа: ", ageCombo);


    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    formLayout->addRow(buttonBox);

    if (dialog.exec() == QDialog::Accepted) {
        if (nameInput->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Поле 'ФИО' не может быть пустым");
            return;
        }
        QSqlQuery query;
        query.prepare("UPDATE athletes SET full_name = :name, club = :club, rank = :rank, trainer = :trainer, age_group = :age WHERE id = :id");
        query.bindValue(":name", nameInput->text());
        query.bindValue(":club", clubInput->text());
        query.bindValue(":rank", rankInput->text());
        query.bindValue(":trainer", trainerInput->text());
        query.bindValue(":age", ageCombo->currentText());
        query.bindValue(":id", athleteId);

        if (query.exec()) {
            qDebug() << "Athlete updated";
            loadAthletesData();
        } else {
            qDebug() << "Error: athleted failed to update" << query.lastError().text();
        }
    }
}

QWidget* MainWindow::createJudgingPage() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30,30,30,30);
    layout->setSpacing(20);

    QLabel *title = new QLabel("Судейство");
    title->setProperty("class", "title");
    layout->addWidget(title);

    QFrame *card = new QFrame();
    card->setProperty("class", "card");
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(20,20,20,20);
    cardLayout->setSpacing(15);

    // choose comp
    QHBoxLayout *compLayout = new QHBoxLayout();
    QLabel *compLabel = new QLabel("Соревнование: ");
    compLabel->setStyleSheet("color: white; font-size: 14px");
    QComboBox *compCombo = new QComboBox();
    compCombo->setStyleSheet("background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; border-radius: 4px;");

    QSqlQuery qComp;
    qComp.exec("SELECT name FROM competitions");
    while (qComp.next()) {
        compCombo->addItem(qComp.value(0).toString());
    }

    compLayout->addWidget(compLabel);
    compLayout->addWidget(compCombo);
    cardLayout->addLayout(compLayout);

    // choose athlete
    QHBoxLayout *athleteLayout = new QHBoxLayout();
    QLabel *athleteLabel = new QLabel("Спортсмен: ");
    athleteLabel->setStyleSheet("color: white; font-size: 14px");
    QComboBox *athleteCombo = new QComboBox();
    athleteCombo->setObjectName("judgeAthleteCombo");
    athleteCombo->setStyleSheet("background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; border-radius: 4px;");


    athleteLayout->addWidget(athleteLabel);
    athleteLayout->addWidget(athleteCombo);
    cardLayout->addLayout(athleteLayout);

    auto updateAthletes = [this, athleteCombo](const QString &compName) {
        athleteCombo->clear();
        if (compName.isEmpty()) return;

        QSqlQuery q;
        if (currentBranchId == 0) {
            q.prepare("SELECT athlete_name FROM applications WHERE status = 'Допущен' AND competition_name = :comp");
            q.bindValue(":comp", compName);
        } else {
            q.prepare("SELECT a.athlete_name FROM applications a " "JOIN athletes ath ON a.athlete_name = ath.full_name " "WHERE a.status = 'Допущен' AND a.competition_name = :comp AND ath.branch_id = :b");
            q.bindValue(":comp", compName);
            q.bindValue(":b", currentBranchId);
        }
        q.exec();
        while (q.next()) {
            athleteCombo->addItem(q.value(0).toString());
        }
    };
    connect(compCombo, &QComboBox::currentTextChanged, this, updateAthletes);

    // load athletes
    if (compCombo->count() > 0) {
        updateAthletes(compCombo->currentText());
    }


    QHBoxLayout *scoresLayout = new QHBoxLayout();
    QList<QDoubleSpinBox*> spinBoxes;

    for (int i = 1; i <= 3; ++i) {
        QVBoxLayout *vbox = new QVBoxLayout();
        QLabel *lbl = new QLabel(QString("Судья %1:").arg(i));
        lbl->setStyleSheet("color: #A0A0A0;");

        QDoubleSpinBox *spin = new QDoubleSpinBox();
        spin->setRange(0.0, 10.0);
        spin->setSingleStep(0.1);
        spin->setDecimals(1);
        spin->setStyleSheet("background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; border-radius: 4px; font-size: 16px; font-weight: bold;");

        vbox->addWidget(lbl);
        vbox->addWidget(spin);
        scoresLayout->addLayout(vbox);
        spinBoxes.append(spin);
    }

    cardLayout->addLayout(scoresLayout);

    QHBoxLayout *resultLayout = new QHBoxLayout();
    QLabel *resultLabel = new QLabel("Итоговый балл:");
    resultLabel->setStyleSheet("color: white; font-size: 16px; font-weight: bold");

    QLineEdit *resultInput = new QLineEdit();
    resultInput->setObjectName("judgeResultInput");
    resultInput->setReadOnly(true);
    resultInput->setStyleSheet("background-color: #121212; color: #FF5722; border: 1px solid #FF5722; padding: 5px; border-radius: 4px; font-size: 18px; font-weight: bold;");

    resultLayout->addWidget(resultLabel);
    resultLayout->addWidget(resultInput);
    cardLayout->addLayout(resultLayout);

    layout->addWidget(card);

    QPushButton *calcBtn = new QPushButton("Рассчитать итоговый балл");
    calcBtn->setProperty("class", "primary-btn");
    calcBtn->setFixedWidth(250);
    calcBtn->setCursor(Qt::PointingHandCursor);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(calcBtn);
    btnLayout->addStretch();
    layout->addLayout(btnLayout);

    connect(calcBtn, &QPushButton::clicked, this, [this, spinBoxes, resultInput, athleteCombo]() {
        QList<double> scores;
        for (auto spin : spinBoxes) {
            scores.append(spin->value());
        }

        std::sort(scores.begin(), scores.end());
        double finalScore = scores[1];

        resultInput->setText(QString::number(finalScore, 'f', 1));
    });

    QPushButton *saveBtn = new QPushButton("Сохранить результат");
    saveBtn->setProperty("class", "primary-btn");
    saveBtn->setFixedWidth(250);
    saveBtn->setCursor(Qt::PointingHandCursor);
    btnLayout->addWidget(saveBtn);
    btnLayout->addStretch();

    connect(saveBtn, &QPushButton::clicked, this, [this, spinBoxes, resultInput, athleteCombo]() {
        QString athlete = athleteCombo->currentText();
        if (athlete.isEmpty() || resultInput->text().isEmpty()) {
            return;
        }
        QSqlQuery q;
        q.prepare("INSERT INTO performances (athlete_name, score1, score2, score3, final_score) VALUES (:name, :s1, :s2, :s3, :final)");
        q.bindValue(":name", athlete);
        q.bindValue(":s1", spinBoxes[0]->value());
        q.bindValue(":s2", spinBoxes[1]->value());
        q.bindValue(":s3", spinBoxes[2]->value());
        q.bindValue(":final", resultInput->text().toDouble());

        if (q.exec()) {
            qDebug() << "Result saved";
        } else {
            qDebug() << "Error: " << q.lastError().text();
        }
    });

    layout->addStretch();
    return page;
}

QWidget* MainWindow::createApplicationsPage() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(30,30,30,30);
    layout->setSpacing(20);

    QLabel *title = new QLabel("Заявки на участие");
    title->setProperty("class", "title");
    layout->addWidget(title);

    QPushButton *btnAdd = new QPushButton("Подать заявку");
    btnAdd->setProperty("class", "primary-btn");
    btnAdd->setFixedWidth(250);
    btnAdd->setCursor(Qt::PointingHandCursor);

    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addApplication);

    QPushButton *btnApprove = new QPushButton("Допустить");
    btnApprove->setProperty("class", "primary-btn");
    btnApprove->setCursor(Qt::PointingHandCursor);
    btnApprove->setFixedWidth(125);
    btnApprove->setStyleSheet("background-color: #2E7D32;");


    connect(btnApprove, &QPushButton::clicked, this, &MainWindow::updateApplicationStatus);

    QPushButton *btnReject = new QPushButton("Отклонить");
    btnReject->setProperty("class", "primary-btn");
    btnReject->setCursor(Qt::PointingHandCursor);
    btnReject->setFixedWidth(125);
    btnReject->setStyleSheet("background-color: #E53935");

    connect(btnReject, &QPushButton::clicked, this, &MainWindow::rejectApplication);

    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->addWidget(btnAdd);
    topLayout->addSpacing(10);
    topLayout->addWidget(btnApprove);
    topLayout->addSpacing(10);
    topLayout->addWidget(btnReject);
    topLayout->addStretch();
    layout->addLayout(topLayout);

    QTableWidget *table = new QTableWidget();
    table->setObjectName("applicationsTable");
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"ID", "Спортсмен", "Соревнование", "Статус"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->setColumnHidden(0, true);

    QSqlQuery query;
    if (currentBranchId == 0) {
        query.exec("SELECT id, athlete_name, competition_name, status FROM applications");
    } else {
        query.prepare("SELECT a.id, a.athlete_name, a.competition_name, a.status "
                      "FROM applications a "
                      "JOIN athletes ath ON a.athlete_name = ath.full_name "
                      "WHERE ath.branch_id = :b");
        query.bindValue(":b", currentBranchId);
        query.exec();
    }





    int row = 0;
    while (query.next()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        table->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        table->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));

        QTableWidgetItem *statusItem = new QTableWidgetItem(query.value(3).toString());
        if (query.value(3).toString() == "Допущен") {
            statusItem->setForeground(QColor("#2E7D32")); // green
        } else if (query.value(3).toString() == "Отклонён") {
            statusItem->setForeground(QColor("#E53935")); // red
        } else {
            statusItem->setForeground(QColor("#FFA000")); // yellow
        }
        table->setItem(row, 3, statusItem);

        row++;
    }

    layout->addWidget(table);
    return page;
}

QWidget* MainWindow::createProtocolsPage() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30,30,30,30);
    layout->setSpacing(20);


    QLabel *title = new QLabel("Итоговые протоколы");
    title->setProperty("class", "title");
    layout->addWidget(title);

    QPushButton *btnExport = new QPushButton("Экспорт в CSV");
    btnExport->setProperty("class", "primary-btn");
    btnExport->setFixedWidth(250);
    btnExport->setCursor(Qt::PointingHandCursor);

    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->addWidget(btnExport);
    topLayout->addStretch();
    layout->addLayout(topLayout);

    QTableWidget *table = new QTableWidget();
    table->setObjectName("protocolsTable");
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"Спортсмен","Оценка 1", "Оценка 2", "Оценка 3", "Итоговый балл"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);

    QSqlQuery query;
    if (currentBranchId == 0) {
        query.exec("SELECT athlete_name, score1, score2, score3, final_score FROM performances ORDER BY final_score DESC");
    } else {
        query.prepare("SELECT p.athlete_name, p.score1, p.score2, p.score3, p.final_score "
                      "FROM performances p "
                      "JOIN athletes ath ON p.athlete_name = ath.full_name "
                      "WHERE ath.branch_id = :b "
                      "ORDER BY p.final_score DESC");
        query.bindValue(":b", currentBranchId);
        query.exec();
    }
    int row = 0;
    while (query.next()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        table->setItem(row, 1, new QTableWidgetItem(QString::number(query.value(1).toDouble(), 'f', 1)));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(query.value(2).toDouble(), 'f', 1)));
        table->setItem(row, 3, new QTableWidgetItem(QString::number(query.value(3).toDouble(), 'f', 1)));

        QTableWidgetItem *finalItem = new QTableWidgetItem(QString::number(query.value(4).toDouble(), 'f', 1));

        finalItem->setForeground(QColor("#FF5722"));
        QFont font = finalItem->font();
        font.setBold(true);
        finalItem->setFont(font);
        table->setItem(row, 4, finalItem);

        row++;
    }

    // export button
    connect(btnExport, &QPushButton::clicked, this, [this, table]() {
        QString fileName = QFileDialog::getSaveFileName(this, "Сохранить протокол", "protocol.csv", "CSV Files (*.csv)");

        if (fileName.isEmpty()) {
            return;
        }

        QFile file(fileName);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);

            out.setEncoding(QStringConverter::Utf8);
            file.write("\xEF\xBB\xBF");
            out << "Спортсмен;Оценка 1;Оценка 2;Оценка 3;Итоговый балл\n";

            for (int i = 0; i < table->rowCount(); ++i) {
                out << table->item(i, 0)->text() << ";" << table->item(i, 1)->text() << ";" << table->item(i, 2)->text() << ";" << table->item(i, 3)->text() << ";" << table->item(i, 4)->text() << "\n";
            }
            file.close();
            qDebug() << "File saved successfully: " << fileName;
        } else {
            qDebug() << "Error: cannot to open file";
        }
    });

    layout->addWidget(table);
    return page;
}



void MainWindow::addApplication() {
    QDialog dialog(this);
    dialog.setWindowTitle("Новая заявка");
    dialog.setStyleSheet("QDialog {background-color: #1E1E1E; color: white; } QLabel { color: white; } QComboBox, QLineEdit {background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; border-radius: 4px; }");

    QFormLayout *formLayout = new QFormLayout(&dialog);

    QComboBox *athleteCombo = new QComboBox(&dialog);
    QComboBox *compCombo = new QComboBox(&dialog);
    QSqlQuery qComp;
    qComp.exec("SELECT name FROM competitions");
    while (qComp.next()) {
        compCombo->addItem(qComp.value(0).toString());
    }
    QSqlQuery query;
    if (currentBranchId == 0) {
        query.exec("SELECT full_name FROM athletes");
    } else {
        query.prepare("SELECT full_name FROM athletes WHERE branch_id = :b");
        query.bindValue(":b", currentBranchId);
        query.exec();
    }
    while (query.next()) {
        athleteCombo->addItem(query.value(0).toString());
    }


    formLayout->addRow("Спортсмен:", athleteCombo);
    formLayout->addRow("Соревнование", compCombo);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    formLayout->addRow(buttonBox);

    if (dialog.exec() == QDialog::Accepted) {
        QSqlQuery q;
        q.prepare("INSERT INTO applications (athlete_name, competition_name, status) VALUES (:name, :comp, 'На рассмотрении')");
        q.bindValue(":name", athleteCombo->currentText());
        q.bindValue(":comp", compCombo->currentText());

        if (q.exec()) {
            qDebug() << "Application created";
            int currentIndex = pages->currentIndex();
            pages->removeWidget(pages->widget(2));
            pages->insertWidget(2, createApplicationsPage());
            pages->setCurrentIndex(currentIndex);
        } else {
            qDebug() << "Error: " << q.lastError().text();
        }
    }
}

void MainWindow::rejectApplication() {
    QWidget *appsPage = pages->widget(2);
    QTableWidget *table = appsPage->findChild<QTableWidget*>();
    if (!table) {
        return;
    }

    int currentRow = table->currentRow();
    if (currentRow < 0) {
        qDebug() << "choose application";
        return;
    }

    QString appId = table->item(currentRow, 0)->text();

    QSqlQuery query;
    query.prepare("UPDATE applications SET status = 'Отклонён' WHERE id = :id");
    query.bindValue(":id", appId);

    if (query.exec()) {
        qDebug() << "application rejected";
        int currentIndex = pages->currentIndex();
        pages->removeWidget(pages->widget(2));
        pages->insertWidget(2, createApplicationsPage());
        pages->setCurrentIndex(currentIndex);
    } else {
        qDebug() << "error: " << query.lastError().text();
    }
}

void MainWindow::updateApplicationStatus() {
    QWidget *appsPage = pages->widget(2);
    QTableWidget *table = appsPage->findChild<QTableWidget*>();
    if (!table) {
        return;
    }

    int currentRow = table->currentRow();
    if (currentRow < 0) {
        qDebug() << "Choose application";
        return;
    }

    QString appId = table->item(currentRow, 0)->text();
    QString currentStatus = table->item(currentRow, 3)->text();

    QString newStatus = (currentStatus == "Допущен") ? "Отклонён" : "Допущен";

    QSqlQuery query;
    query.prepare("UPDATE applications SET status = :status WHERE id = :id");
    query.bindValue(":status", newStatus);
    query.bindValue(":id", appId);

    if (query.exec()) {
        qDebug() << "Status updated to: " << newStatus;
        int currentIndex = pages->currentIndex();
        pages->removeWidget(pages->widget(2));
        pages->insertWidget(2, createApplicationsPage());
        pages->setCurrentIndex(currentIndex);
    } else {
        qDebug() << "Error: update error: " << query.lastError().text();
    }
}

QWidget* MainWindow::createCompetitionsPage() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30,30,30,30);
    layout->setSpacing(20);

    QLabel *title = new QLabel("Соревнования");
    title->setProperty("class", "title");
    layout->addWidget(title);

    QTableWidget *table = new QTableWidget();
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"ID", "Название", "Дата", "Филиал"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->setColumnHidden(0, true);

    QSqlQuery query;
    if (currentBranchId == 0) {
        query.exec("SELECT c.id, c.name, c.date, b.name "
                   "FROM competitions c LEFT JOIN branches b ON c.branch_id = b.id ORDER BY c.date");
    } else {
        query.prepare("SELECT c.id, c.name, c.date, b.name "
                      "FROM competitions c LEFT JOIN branches b ON c.branch_id = b.id "
                      "WHERE c.branch_id = :b ORDER BY c.date");
        query.bindValue(":b", currentBranchId);
        query.exec();
    }

    int row = 0;
    while (query.next()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        table->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        table->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        table->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        row++;
    }

    layout->addWidget(table); // step 4

    return page;
}


void MainWindow::addCompetition() {
    QDialog dialog(this);
    dialog.setWindowTitle("Создать соревнование");
    dialog.setStyleSheet("QDialog {background-color: #1E1E1E; color: white; } "
                         "QLabel { color: white; } "
                         "QLineEdit, QDateEdit {background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; border-radius: 4px; }");

    QFormLayout *formLayout = new QFormLayout(&dialog);


    QComboBox *branchCombo = new QComboBox(&dialog);
    QSqlQuery qB;
    qB.exec("SELECT id, name FROM branches");
    while (qB.next()) {
        branchCombo->addItem(qB.value(1).toString(), qB.value(0).toInt());
    }
    formLayout->addRow("Филиал:", branchCombo);

    QLineEdit *nameInput = new QLineEdit(&dialog);
    QDateEdit *dateInput = new QDateEdit(QDate::currentDate(), &dialog);
    dateInput->setCalendarPopup(true);
    dateInput->setStyleSheet("QDateEdit { background-color: #2A2A2A; color: white; border: 1px solid #444; padding: 5px; } "
                             "QCalendarWidget QWidget { background-color: #1E1E1E; color: white; }");

    formLayout->addRow("Название:", nameInput);
    formLayout->addRow("Дата:", dateInput);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    formLayout->addRow(buttonBox);

    if (dialog.exec() == QDialog::Accepted) {
        if (nameInput->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Введите название соревнования!");
            return;
        }

        QSqlQuery q;
        q.prepare("INSERT INTO competitions (name, date, branch_id) VALUES (:name, :date, :branch)");
        q.bindValue(":name", nameInput->text());
        q.bindValue(":date", dateInput->date().toString("dd.MM.yyyy"));
        q.bindValue(":branch", branchCombo->currentData().toInt());

        if (q.exec()) {
            QMessageBox::information(this, "Успех", "Соревнование успешно создано!");

            int currentIndex = pages->currentIndex();
            pages->removeWidget(pages->widget(5));
            pages->insertWidget(5, createCompetitionsPage());
            pages->setCurrentIndex(currentIndex);
        } else {
            qDebug() << "Error: " << q.lastError().text();
        }
    }
}

