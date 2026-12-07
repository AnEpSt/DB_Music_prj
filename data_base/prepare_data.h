#ifndef PREPARE_DATA_H
#define PREPARE_DATA_H

#include "sql_db.h"
#include <QObject>
#include <QFileDialog>
#include <QDir>
#include <QMessageBox>
class prepare_data : public QObject
{    Q_OBJECT
private:
    /*std::vector<ELEMENT> elements = {};

    std::vector<DB_VIEW> db_elements = {};*/

    SQL_DB *DB = nullptr;

    std::vector<QPair<QString,int>> check_same = {};
public:
    //prepare_data(All__signals *sig);
    void prepare_file_db(std::vector<QString> txt);
    std::vector<QString> read_file(const QString& fileName);

    QString cut_des(const QString &des);

    void check_by_bd(QString &BOM_name, QString &DES, QString &PartNumber, QString Amount, QString Comment);
    //std::vector<NAME_OF_ELEMENT> get_vec_table();
    bool exec_warn();
    void show_warn();
    void clear_warn();
    void clear_same_vec();

signals:
    //void send_to_db(const std::vector<DB_VIEW>& db);

public slots:

    //void open_file(bool checked);
};

#endif // PREPARE_DATA_H
