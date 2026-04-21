#include <QApplication>
#include <QMessageBox>
#include "database.h"
#include "loginwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    if (!Database::connect()) {
        QMessageBox::critical(nullptr, "Ошибка", "Не удалось подключиться к базе данных.");
        return -1;
    }

    LoginWindow login;
    login.show();

    return app.exec();
}