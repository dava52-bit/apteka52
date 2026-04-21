#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "medicinedialog.h"
#include "helpdialog.h"
#include "aboutdialog.h"
#include "loginwindow.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QHeaderView>
#include <QInputDialog>
#include <QTableWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(int employeeId, const QString &fullName, const QString &role, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentEmployeeId(employeeId)
    , currentUserFullName(fullName)
    , currentUserRole(role)
{
    ui->setupUi(this);
    setWindowTitle("Аптечный киоск - " + fullName + " (" + role + ")");

    medicinesModel = new MedicinesModel(this);
    ui->tableView->setModel(medicinesModel);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    setupSorting();

    ui->searchFieldCombo->addItem("Название", "name");
    ui->searchFieldCombo->addItem("Производитель", "manufacturer");
    ui->searchFieldCombo->addItem("Штрихкод", "barcode");

    ui->sortCombo->addItem("По возрастанию", "ASC");
    ui->sortCombo->addItem("По убыванию", "DESC");

    refreshTable();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete medicinesModel;
}

void MainWindow::setupSorting()
{
    connect(ui->tableView->horizontalHeader(), &QHeaderView::sectionClicked, [this](int logicalIndex) {
        QString field;
        switch (logicalIndex) {
            case 1: field = "name"; break;
            case 2: field = "category"; break;
            case 3: field = "manufacturer"; break;
            case 4: field = "price"; break;
            case 5: field = "stock_quantity"; break;
            default: field = "name";
        }
        QString order = (ui->sortCombo->currentData().toString() == "ASC") ? "ASC" : "DESC";
        medicinesModel->refreshData(ui->searchEdit->text(), field, order);
    });
}

void MainWindow::refreshTable()
{
    QString searchField = ui->searchFieldCombo->currentData().toString();
    QString searchText = ui->searchEdit->text();
    QString order = ui->sortCombo->currentData().toString();
    QString sortField = "name";
    medicinesModel->refreshData(searchText, sortField, order);
}

void MainWindow::on_addButton_clicked()
{
    MedicineDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        refreshTable();
    }
}

void MainWindow::on_editButton_clicked()
{
    QModelIndex current = ui->tableView->currentIndex();
    if (!current.isValid()) {
        QMessageBox::warning(this, "Ошибка", "Выберите лекарство для редактирования");
        return;
    }
    int row = current.row();
    int medicineId = medicinesModel->getId(row);
    MedicineDialog dlg(this, medicineId);
    if (dlg.exec() == QDialog::Accepted) {
        refreshTable();
    }
}

void MainWindow::on_deleteButton_clicked()
{
    QModelIndex current = ui->tableView->currentIndex();
    if (!current.isValid()) {
        QMessageBox::warning(this, "Ошибка", "Выберите лекарство для удаления");
        return;
    }
    int row = current.row();
    int medicineId = medicinesModel->getId(row);
    QString name = medicinesModel->data(medicinesModel->index(row, 1)).toString();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение",
        "Удалить лекарство \"" + name + "\"?",
        QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;

    QSqlQuery query;
    query.prepare("DELETE FROM medicines WHERE id = :id");
    query.bindValue(":id", medicineId);
    if (!query.exec()) {
        QMessageBox::critical(this, "Ошибка", "Не удалось удалить: " + query.lastError().text());
    } else {
        refreshTable();
    }
}

void MainWindow::on_searchButton_clicked()
{
    refreshTable();
}

void MainWindow::on_searchFieldCombo_currentIndexChanged(int)
{
    refreshTable();
}

void MainWindow::on_sortCombo_currentIndexChanged(const QString &)
{
    refreshTable();
}

void MainWindow::on_logoutButton_clicked()
{
    this->close();
    LoginWindow *loginWin = new LoginWindow();
    loginWin->show();
}

void MainWindow::on_helpButton_clicked()
{
    HelpDialog dlg(this);
    dlg.exec();
}

void MainWindow::on_aboutButton_clicked()
{
    AboutDialog dlg(this);
    dlg.exec();
}

void MainWindow::on_salesButton_clicked()
{
    QDialog dlg(this);
    dlg.setWindowTitle("Журнал продаж");
    QVBoxLayout *layout = new QVBoxLayout(&dlg);
    QTableWidget *table = new QTableWidget(&dlg);
    layout->addWidget(table);
    QSqlQuery query("SELECT s.id, s.sale_datetime, e.full_name, c.full_name, s.total_amount "
                    "FROM sales s "
                    "JOIN employees e ON s.employee_id = e.id "
                    "LEFT JOIN customers c ON s.customer_id = c.id "
                    "ORDER BY s.sale_datetime DESC");
    int row = 0;
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"ID", "Дата", "Кассир", "Покупатель", "Сумма"});
    while (query.next()) {
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        table->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        table->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        table->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
        table->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
        row++;
    }
    table->resizeColumnsToContents();
    QPushButton *closeBtn = new QPushButton("Закрыть", &dlg);
    layout->addWidget(closeBtn);
    connect(closeBtn, &QPushButton::clicked, &dlg, &QDialog::accept);
    dlg.resize(800, 400);
    dlg.exec();
}

void MainWindow::on_sellButton_clicked()
{
    bool ok;
    QStringList meds;
    QSqlQuery q("SELECT name FROM medicines ORDER BY name");
    while (q.next()) meds << q.value(0).toString();
    if (meds.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Нет лекарств в базе");
        return;
    }
    QString medicineName = QInputDialog::getItem(this, "Продажа", "Выберите лекарство:", meds, 0, false, &ok);
    if (!ok) return;

    int quantity = QInputDialog::getInt(this, "Количество", "Введите количество:", 1, 1, 1000, 1, &ok);
    if (!ok) return;

    QSqlQuery medQuery;
    medQuery.prepare("SELECT id, price FROM medicines WHERE name = :name");
    medQuery.bindValue(":name", medicineName);
    if (!medQuery.exec() || !medQuery.next()) {
        QMessageBox::critical(this, "Ошибка", "Лекарство не найдено");
        return;
    }
    int medId = medQuery.value(0).toInt();
    double price = medQuery.value(1).toDouble();

    QSqlDatabase::database().transaction();
    QSqlQuery saleQuery;
    saleQuery.prepare("INSERT INTO sales (employee_id, total_amount) VALUES (:emp, 0) RETURNING id");
    saleQuery.bindValue(":emp", currentEmployeeId);
    if (!saleQuery.exec() || !saleQuery.next()) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, "Ошибка", "Не удалось создать продажу");
        return;
    }
    int saleId = saleQuery.value(0).toInt();

    QSqlQuery itemQuery;
    itemQuery.prepare("INSERT INTO sale_items (sale_id, medicine_id, quantity, price_at_sale) "
                      "VALUES (:sale, :med, :qty, :price)");
    itemQuery.bindValue(":sale", saleId);
    itemQuery.bindValue(":med", medId);
    itemQuery.bindValue(":qty", quantity);
    itemQuery.bindValue(":price", price);
    if (!itemQuery.exec()) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, "Ошибка", "Ошибка добавления товара: " + itemQuery.lastError().text());
        return;
    }

    double total = price * quantity;
    QSqlQuery updateSale;
    updateSale.prepare("UPDATE sales SET total_amount = :total WHERE id = :id");
    updateSale.bindValue(":total", total);
    updateSale.bindValue(":id", saleId);
    if (!updateSale.exec()) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, "Ошибка", "Не удалось обновить сумму продажи");
        return;
    }

    QSqlQuery updateStock;
    updateStock.prepare("UPDATE medicines SET stock_quantity = stock_quantity - :qty WHERE id = :id");
    updateStock.bindValue(":qty", quantity);
    updateStock.bindValue(":id", medId);
    if (!updateStock.exec()) {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, "Ошибка", "Не удалось обновить остаток");
        return;
    }

    QSqlDatabase::database().commit();
    QMessageBox::information(this, "Успех", "Продажа оформлена на сумму " + QString::number(total) + " руб.");
    refreshTable();
}