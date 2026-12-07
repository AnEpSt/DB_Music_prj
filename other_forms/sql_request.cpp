#include "sql_request.h"
#include "ui_sql_request.h"

SQL_Request::SQL_Request(all_signals *sig,QWidget *parent)
    : QWidget(parent)
    , ui_sql(new Ui::SQL_Request)
{
    ui_sql->setupUi(this);

    if (nullptr == sig_sql)
    {
        sig_sql = sig;
    }

    connect(ui_sql->SQLButton, &QPushButton::clicked,[this]()
            {
                QString text_sql = ui_sql->plainTextEdit->toPlainText();
                QStringList list_sql = text_sql.split(';',Qt::SkipEmptyParts);

                QString lastQuery;
                for (int i = list_sql.size() - 1; i >= 0; --i)
                {
                    if (!list_sql[i].trimmed().isEmpty())
                    {
                        lastQuery = list_sql[i].trimmed() + ";";
                        break;
                    }
                }

                if (!lastQuery.isEmpty())
                {
                    emit sig_sql->any_sql_get(lastQuery);
                }

            });
    connect(sig_sql,&all_signals::return_any_sql,this, &SQL_Request::set_table_answer_sql);

}

SQL_Request::~SQL_Request()
{
    delete ui_sql;
}


void SQL_Request::set_table_answer_sql(QStringList headers,QStringList rows)
{
    ui_sql->QueryTable->setRowCount(0);
    ui_sql->QueryTable->setColumnCount(headers.size());
    ui_sql->QueryTable->setHorizontalHeaderLabels(headers);

    QStringList atribut;
    for (int i = 0; i < rows.size(); i++)
    {
        atribut = rows[i].split("|");
        ui_sql->QueryTable->insertRow(i);
        for (int j = 0; j < atribut.size(); j++)
        {
            ui_sql->QueryTable->setItem(i,j,new QTableWidgetItem(atribut[j].trimmed()));
        }
    }


}
