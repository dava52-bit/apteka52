#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "registerwindow.h"
#include "mainwindow.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::on_loginButton_clicked()
{
    QString login = ui->loginEdit->text().trimmed();
    QString password = ui->passwordEdit->text();

    if (login.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите логин и пароль");
        return;
    }

    QSqlQuery query;
    query.prepare("SELECT id, full_name, role FROM employees WHERE login = :login AND password = :password");
    query.bindValue(":login", login);
    query.bindValue(":password", password);
    if (!query.exec()) {
        QMessageBox::critical(this, "Ошибка", "Ошибка базы данных: " + query.lastError().text());
        return;
    }

    if (query.next()) {
        int empId = query.value(0).toInt();
        QString fullName = query.value(1).toString();
        QString role = query.value(2).toString();

        MainWindow *mainWin = new MainWindow(empId, fullName, role);
        mainWin->show();
        this->close();
    } else {
        QMessageBox::warning(this, "Ошибка", "Неверный логин или пароль");
    }
}

void LoginWindow::on_registerButton_clicked()
{
    RegisterWindow regWin;
    regWin.exec();
}