#include "databasemanager.h"

bool DatabaseManager::init() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(QDir::currentPath() + "/federation.db");

    if (!db.open()) {
        qDebug() << "Error: not connected to db: " << db.lastError().text();
        return false;
    }

    QSqlQuery query;

    query.exec("CREATE TABLE IF NOT EXISTS branches ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "name TEXT NOT NULL)");

    query.exec("SELECT COUNT(*) FROM branches");
    if (query.next() && query.value(0).toInt() == 0) {
        query.exec("INSERT INTO branches (name) VALUES ('Москва')");
        query.exec("INSERT INTO branches (name) VALUES ('Санкт-Петербург')");
        query.exec("INSERT INTO branches (name) VALUES ('Владивосток')");
        qDebug() << "Филиалы созданы!";
    }

    query.exec("CREATE TABLE IF NOT EXISTS athletes ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "full_name TEXT NOT NULL, "
               "club TEXT, "
               "rank TEXT, "
               "trainer TEXT, "
               "age_group TEXT)");

    query.exec("ALTER TABLE athletes ADD COLUMN branch_id INTEGER DEFAULT 1");

    query.exec("CREATE TABLE IF NOT EXISTS users ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "role TEXT NOT NULL, "
               "password TEXT NOT NULL)");

    query.exec("SELECT COUNT(*) FROM users");
    if (query.next() && query.value(0).toInt() == 0) {
        query.exec("INSERT INTO users (role, password) VALUES ('Администратор', 'admin')");
        query.exec("INSERT INTO users (role, password) VALUES ('Секретарь', '1234')");
        query.exec("INSERT INTO users (role, password) VALUES ('Судья', '1111')");
        qDebug() << "Пользователи созданы!";
    }

    query.exec("CREATE TABLE IF NOT EXISTS performances ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "athlete_name TEXT NOT NULL, "
               "score1 REAL, "
               "score2 REAL, "
               "score3 REAL, "
               "final_score REAL)");

    query.exec("CREATE TABLE IF NOT EXISTS applications ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "athlete_name TEXT NOT NULL, "
               "competition_name TEXT NOT NULL, "
               "status TEXT NOT NULL)");

    query.exec("CREATE TABLE IF NOT EXISTS competitions ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "name TEXT NOT NULL, "
               "date TEXT NOT NULL)");

    query.exec("ALTER TABLE competitions ADD COLUMN branch_id INTEGER DEFAULT 1");

    qDebug() << "database success";
    return true;
}
