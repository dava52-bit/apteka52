#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

class Database
{
public:
    static bool connect();
    static void disconnect();
    static QSqlDatabase getDatabase();
};

#endif // DATABASE_H