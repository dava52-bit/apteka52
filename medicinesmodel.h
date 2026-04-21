#ifndef MEDICINESMODEL_H
#define MEDICINESMODEL_H

#include <QSqlQueryModel>

class MedicinesModel : public QSqlQueryModel
{
    Q_OBJECT
public:
    explicit MedicinesModel(QObject *parent = nullptr);

    void refreshData(const QString &searchText = "", const QString &sortField = "name", const QString &order = "ASC");
    int getId(int row) const;

private:
    QString currentSearch;
    QString currentSortField;
    QString currentOrder;
};

#endif // MEDICINESMODEL_H