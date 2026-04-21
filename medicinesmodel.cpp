#include "medicinesmodel.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

MedicinesModel::MedicinesModel(QObject *parent) : QSqlQueryModel(parent)
{
    refreshData();
}

void MedicinesModel::refreshData(const QString &searchText, const QString &sortField, const QString &order)
{
    currentSearch = searchText;
    currentSortField = sortField;
    currentOrder = order;

    QString queryStr = "SELECT m.id, m.name, c.name as category, m.manufacturer, m.price, m.stock_quantity, "
                       "CASE WHEN m.prescription_required THEN 'Да' ELSE 'Нет' END as prescription, m.barcode "
                       "FROM medicines m "
                       "LEFT JOIN categories c ON m.category_id = c.id ";

    if (!currentSearch.isEmpty()) {
        queryStr += "WHERE m.name ILIKE :search ";
    }

    queryStr += "ORDER BY " + currentSortField + " " + currentOrder;

    QSqlQuery query;
    if (!currentSearch.isEmpty()) {
        query.prepare(queryStr);
        query.bindValue(":search", "%" + currentSearch + "%");
    } else {
        query.prepare(queryStr);
    }

    if (!query.exec()) {
        qDebug() << "Ошибка запроса:" << query.lastError().text();
        return;
    }

    setQuery(query);
    setHeaderData(0, Qt::Horizontal, "ID");
    setHeaderData(1, Qt::Horizontal, "Название");
    setHeaderData(2, Qt::Horizontal, "Категория");
    setHeaderData(3, Qt::Horizontal, "Производитель");
    setHeaderData(4, Qt::Horizontal, "Цена");
    setHeaderData(5, Qt::Horizontal, "Остаток");
    setHeaderData(6, Qt::Horizontal, "Рецепт");
    setHeaderData(7, Qt::Horizontal, "Штрихкод");
}

int MedicinesModel::getId(int row) const
{
    return QSqlQueryModel::data(index(row, 0)).toInt();
}