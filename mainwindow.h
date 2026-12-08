#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <All_signals.h>
#include "SQL_DB.h"
#include "index_form.h"
#include "insert_from.h"
#include "sql_request.h"
#include "update_form.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    Ui::MainWindow *ui;

    all_signals *sig_mw = nullptr;

    SQL_DB *sql_db = nullptr;

    insert_from *INSERT_FROM = nullptr;
    SQL_Request *SQL_REQUEST = nullptr;
    update_form *UPDATE_FORM = nullptr;
    index_form  *INDEX_FORM  = nullptr;

    std::vector<QTableWidget*> *tables_in_tabs = nullptr;

    QStringList tables_gui;
    std::vector<QStringList> atr_by_tables_gui;

    bool IS_BD_CONNECT = 0 ;

    bool TAB_ROWS =  0;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:

    void set_obj_color(GUI_OBJ OBJ, QString color);
    void full_tables_space(QStringList tables);
    void set_atributes(std::vector<QStringList> atr_by_tables);
    void set_table(QStringList rows);


};
#endif // MAINWINDOW_H
