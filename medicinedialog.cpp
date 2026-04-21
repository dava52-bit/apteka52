#include "medicinedialog.h"
#include "ui_medicinedialog.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>

MedicineDialog::MedicineDialog(QWidget *parent, int medicineId)
    : QDialog(parent)
    , ui(new Ui::MedicineDialog)
    , m_medicineId(medicineId)
{
    ui->setupUi(this);
    loadCategories();
    if (m_medicineId != -1) {
        setWindowTitle("Редактирование лекарства");
        loadMedicineData();
    } else {
        setWindowTitle("Добавление лекарства");
    }
}

MedicineDialog::~MedicineDialog()
{
    delete ui;
}

void MedicineDialog::loadCategories()
{
    QSqlQuery query("SELECT id, name FROM categories ORDER BY name");
    ui->categoryCombo->clear();
    while (query.next()) {
        ui->categoryCombo->addItem(query.value(1).toString(), query.value(0).toInt());
    }
}

void MedicineDialog::loadMedicineData()
{
    QSqlQuery query;
    query.prepare("SELECT name, category_id, manufacturer, price, stock_quantity, prescription_required, barcode "
                  "FROM medicines WHERE id = :id");
    query.bindValue(":id", m_medicineId);
    if (query.exec() && query.next()) {
        ui->nameEdit->setText(query.value(0).toString());
        int catId = query.value(1).toInt();
        int index = ui->categoryCombo->findData(catId);
        if (index >= 0) ui->categoryCombo->setCurrentIndex(index);
        ui->manufacturerEdit->setText(query.value(2).toString());
        ui->priceSpin->setValue(query.value(3).toDouble());
        ui->stockSpin->setValue(query.value(4).toInt());
        ui->prescriptionCheck->setChecked(query.value(5).toBool());
        ui->barcodeEdit->setText(query.value(6).toString());
    }
}

void MedicineDialog::on_saveButton_clicked()
{
    QString name = ui->nameEdit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите название лекарства");
        return;
    }
    int categoryId = ui->categoryCombo->currentData().toInt();
    double price = ui->priceSpin->value();
    int stock = ui->stockSpin->value();
    bool prescription = ui->prescriptionCheck->isChecked();
    QString manufacturer = ui->manufacturerEdit->text().trimmed();
    QString barcode = ui->barcodeEdit->text().trimmed();

    QSqlQuery query;
    if (m_medicineId == -1) {
        query.prepare("INSERT INTO medicines (name, category_id, manufacturer, price, stock_quantity, prescription_required, barcode) "
                      "VALUES (:name, :cat, :man, :price, :stock, :presc, :barcode)");
    } else {
        query.prepare("UPDATE medicines SET name=:name, category_id=:cat, manufacturer=:man, price=:price, "
                      "stock_quantity=:stock, prescription_required=:presc, barcode=:barcode WHERE id=:id");
        query.bindValue(":id", m_medicineId);
    }
    query.bindValue(":name", name);
    query.bindValue(":cat", categoryId);
    query.bindValue(":man", manufacturer);
    query.bindValue(":price", price);
    query.bindValue(":stock", stock);
    query.bindValue(":presc", prescription);
    query.bindValue(":barcode", barcode);

    if (!query.exec()) {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить: " + query.lastError().text());
    } else {
        accept();
    }
}