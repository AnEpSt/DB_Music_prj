#ifndef ALL_SIGNALS_H
#define ALL_SIGNALS_H

#include "structs.h"
#include <QObject>
#include <QVariant>

class all_signals : public QObject
{   Q_OBJECT
signals:

    void data_base_get_connect();

    void set_color(GUI_OBJ OBJ, const QString &color);

    void return_tables(QStringList &tables);
    void return_atributes(std::vector<QStringList> &atr_by_tables);


    void info_for_insert(QStringList &tables, std::vector<QStringList> &atr_by_tables);
    void info_for_update(QStringList &tables, std::vector<QStringList> &atr_by_tables);
    void info_for_index(QStringList &tables, std::vector<QStringList> &atr_by_tables);

    void insert_in_bd(const QString &TableName, std::vector<QString> &atribute,QVariantList &Value);
    void read_table_all(const  QString &Table);

    void return_row_in_table(QStringList &rows);

    void any_sql_get(const QString &sql);

    void return_any_sql(QStringList &headers,QStringList &rows);

    void update_bd(QString &TableName,QString &New_atr,QString &New_val,QString &Cond_atr,QString &Cond_value);

    void index_bd(QString &TableName,QString &Atr);

    void insert_state(bool state);
    void index_state(bool state);
    void update_state(bool state);
};


#endif // ALL_SIGNALS_H
