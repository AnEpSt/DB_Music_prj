#ifndef SQL_DB_H
#define SQL_DB_H

#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QSqlField>
#include <QObject>
#include <QSettings>
#include <QDir>
#include "All_signals.h"
class SQL_DB:public QObject
{
    Q_OBJECT
private:
    QSqlDatabase *db = nullptr;

    all_signals *sig_db = nullptr;

    QString ini_path = "";

    bool root_access;

    std::vector<QStringList> atributes_by_table;

    bool IS_CONNECT = 0;

public:
    SQL_DB(all_signals *sig);


    int SQL_SELECT_ID(const QString &TableName, const QString& Column_name, QVariant Value);

    QString SQL_SELET_BY_ID(const QString &TableName,const QString& atribute,int ID);

    bool LOAD_DB(const std::vector<int> DATA_TO_DB);

public slots:

    bool get_access();
    void connet_to_data_base();

    void SQL_TABLE_ALL(const QString &TableName);
    bool SQL_INSERT(const QString &TableName, std::vector<QString> atribute,QVariantList Value);
    void SQL_ANY(const QString &SQL_Request);
    void SQL_UPDATE(QString &TableName, QString &New_atr, QString &New_val, QString &Cond_atr, QString &Cond_value);
    void SQL_INDEX(QString &TableName, QString &Atr);
};
#endif // SQL_DB_H
