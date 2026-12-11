#include "databasemanager.h"

bool DatabaseManager::init() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");


    db.setHostName("192.168.100.9");
    db.setPort(5432);
    db.setDatabaseName("federation.db");
    db.setUserName("postgres");
    db.setPassword("riffallr");


    if (!db.open()) {
        qDebug() << "Error: not connected to db: " << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS athletes ("
               "id SERIAL PRIMARY KEY, "
               "full_name VARCHAR(255) NOT NULL, "
               "club VARCHAR(255), "
               "rank VARCHAR(255), "
               "trainer VARCHAR(255), "
               "age_group VARCHAR(255))"
    );

    query.exec("CREATE TABLE IF NOT EXISTS users ("
               "id SERIAL PRIMARY KEY, "
               "role VARCHAR(50) NOT NULL, "
               "password VARCHAR(50) NOT NULL)"
    );

    query.exec("SELECT COUNT(*) FROM users");
    if (query.next() && query.value(0).toInt() == 0) {
        query.exec("INSERT INTO users (role, password) VALUES ('Администратор', 'admin')");
        query.exec("INSERT INTO users (role, password) VALUES ('Секретарь', '1234')");
        query.exec("INSERT INTO users (role, password) VALUES ('Судья', '1111')");
        qDebug() << "Пользователи созданы!";
    }

    query.exec("CREATE TABLE IF NOT EXISTS performances ("
               "id SERIAL PRIMARY KEY, "
               "athlete_name VARCHAR(255) NOT NULL, "
               "score1 NUMERIC(3,1), "
               "score2 NUMERIC(3,1), "
               "score3 NUMERIC(3,1), "
               "final_score NUMERIC(3,1))");

    query.exec("CREATE TABLE IF NOT EXISTS applications ("
               "id SERIAL PRIMARY KEY, "
               "athlete_name VARCHAR(255) NOT NULL, "
               "competition_name VARCHAR(255) NOT NULL, "
               "status VARCHAR(50) NOT NULL)");

    query.exec("CREATE TABLE IF NOT EXISTS competitions ("
               "id SERIAL PRIMARY KEY, "
               "name VARCHAR(255) NOT NULL, "
               "date VARCHAR(20) NOT NULL)");

    qDebug() << "Postgre db successfully initialized";
    return true;
}

QSqlDatabase DatabaseManager::getDatabase() {
    return QSqlDatabase::database();
}
