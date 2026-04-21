#include "database.h"

bool Database::connect()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("apteka");
    db.setUserName("postgres");
    db.setPassword("your_password"); // ЗАМЕНИТЕ НА ВАШ ПАРОЛЬ

    if (!db.open()) {
        qDebug() << "Ошибка подключения:" << db.lastError().text();
        return false;
    }
    return true;
}

void Database::disconnect()
{
    QSqlDatabase::database().close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
}

QSqlDatabase Database::getDatabase()
{
    return QSqlDatabase::database();
}