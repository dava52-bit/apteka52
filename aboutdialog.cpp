#include "aboutdialog.h"
#include "ui_aboutdialog.h"

AboutDialog::AboutDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AboutDialog)
{
    ui->setupUi(this);
    ui->labelVersion->setText("Версия 1.0\nАптечный киоск\nРазработано для учебной практики");
}

AboutDialog::~AboutDialog()
{
    delete ui;
}