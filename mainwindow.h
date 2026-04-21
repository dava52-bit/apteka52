#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "medicinesmodel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(int employeeId, const QString &fullName, const QString &role, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_editButton_clicked();
    void on_deleteButton_clicked();
    void on_searchButton_clicked();
    void on_searchFieldCombo_currentIndexChanged(int index);
    void on_sortCombo_currentIndexChanged(const QString &order);
    void on_logoutButton_clicked();
    void on_helpButton_clicked();
    void on_aboutButton_clicked();
    void on_salesButton_clicked();
    void on_sellButton_clicked();

private:
    Ui::MainWindow *ui;
    MedicinesModel *medicinesModel;
    int currentEmployeeId;
    QString currentUserFullName;
    QString currentUserRole;
    void refreshTable();
    void setupSorting();
};

#endif // MAINWINDOW_H