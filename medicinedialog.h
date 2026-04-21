#ifndef MEDICINEDIALOG_H
#define MEDICINEDIALOG_H

#include <QDialog>

namespace Ui {
class MedicineDialog;
}

class MedicineDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MedicineDialog(QWidget *parent = nullptr, int medicineId = -1);
    ~MedicineDialog();

private slots:
    void on_saveButton_clicked();

private:
    Ui::MedicineDialog *ui;
    int m_medicineId;
    void loadCategories();
    void loadMedicineData();
};

#endif // MEDICINEDIALOG_H