#include "registerwindow.h"
#include "ui_registerwindow.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>

RegisterWindow::RegisterWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RegisterWindow)
{
    ui->setupUi(this);
}

RegisterWindow::~RegisterWindow()
{
    delete ui;
}

void RegisterWindow::on_registerButton_clicked()
{
    QString login = ui->loginEdit->text().trimmed();
    QString password = ui->passwordEdit->text();
    QString confirm = ui->confirmEdit->text();
    QString fullName = ui->fullNameEdit->text().trimmed();
    QString position = ui->positionEdit->text().trimmed();

    if (login.isEmpty() || password.isEmpty() || fullName.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все обязательные поля (логин, пароль, ФИО)");
        return;
    }
    if (password != confirm) {
        QMessageBox::warning(this, "Ошибка", "Пароли не совпадают");
        return;
    }

    QSqlQuery check;
    check.prepare("SELECT id FROM employees WHERE login = :login");
    check.bindValue(":login", login);
    if (check.exec() && check.next()) {
        QMessageBox::warning(this, "Ошибка", "Пользователь с таким логином уже существует");
        return;
    }

    QSqlQuery insert;
    insert.prepare("INSERT INTO employees (login, password, full_name, position, role) "
                   "VALUES (:login, :password, :full_name, :position, 'cashier')");
    insert.bindValue(":login", login);
    insert.bindValue(":password", password);
    insert.bindValue(":full_name", fullName);
    insert.bindValue(":position", position.isEmpty() ? "Кассир" : position);

    if (!insert.exec()) {
        QMessageBox::critical(this, "Ошибка", "Не удалось зарегистрировать: " + insert.lastError().text());
        return;
    }

    QMessageBox::information(this, "Успех", "Регистрация прошла успешно. Теперь вы можете войти.");
    accept();
}