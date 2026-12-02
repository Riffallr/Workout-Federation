#include "databasemanager.h"

bool DatabaseManager::init() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(QDir::currentPath() + "/federation.db");

    if (!db.open()) {
        qDebug() << "Error: not connected to db: " << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS athletes(" "id INTEGER PRIMARY KEY AUTOINCREMENT, " "full_name TEXT NOT NULL, " "club TEXT, " "rank TEXT, " "trainer TEXT, " "age_group TEXT)");

    qDebug() << "database success";
    return true;
}

QSqlDatabase DatabaseManager::getDatabase() {
    return QSqlDatabase::database();
}
