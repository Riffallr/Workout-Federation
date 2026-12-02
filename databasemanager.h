#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "QObject"
#include "QSqlDatabase"

#include "QSqlQuery"
#include "QSqlError"
#include "QDebug"
#include "QDir"

class DatabaseManager
{
public:
    static bool init();
    static QSqlDatabase getDatabase();
};

#endif // DATABASEMANAGER_H
