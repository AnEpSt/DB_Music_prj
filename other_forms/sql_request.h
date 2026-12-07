#ifndef SQL_REQUEST_H
#define SQL_REQUEST_H

#include <QWidget>
#include "All_signals.h"
namespace Ui {
class SQL_Request;
}

class SQL_Request : public QWidget
{
    Q_OBJECT
private:
    Ui::SQL_Request *ui_sql;

    all_signals *sig_sql = nullptr;
public:
    explicit SQL_Request(all_signals *sig,QWidget *parent = nullptr);
    ~SQL_Request();

public slots:

    void set_table_answer_sql(QStringList headers, QStringList rows);

};

#endif // SQL_REQUEST_H
