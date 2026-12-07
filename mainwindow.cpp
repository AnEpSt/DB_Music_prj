#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    if (nullptr == tables_in_tabs)
    {
        tables_in_tabs = new std::vector<QTableWidget*>;
    }

    if (nullptr == sig_mw)
    {
        sig_mw = new all_signals();
    }


    if (nullptr == INSERT_FROM)
    {
        INSERT_FROM = new insert_from(sig_mw);
    }

    if (nullptr == SQL_REQUEST)
    {
        SQL_REQUEST = new SQL_Request(sig_mw);
    }

    if (nullptr == UPDATE_FORM)
    {
        UPDATE_FORM = new update_form(sig_mw);
    }

    if (nullptr == INDEX_FORM)
    {
        INDEX_FORM = new index_form(sig_mw);
    }


    if (nullptr == sql_db)
    {
        sql_db = new SQL_DB(sig_mw);
    }

    if (nullptr == sql_db)
    {
        sql_db = new SQL_DB(sig_mw);
    }

    QSizePolicy sp = ui->tabWidget->sizePolicy();
    sp.setRetainSizeWhenHidden(true);
    ui->tabWidget->setSizePolicy(sp);
    ui->tabWidget->hide();

    connect(ui->connect_Button, &QPushButton::clicked,[this]()
            {
                emit sig_mw->data_base_get_connect();
            });
    connect(sig_mw,&all_signals::set_color,this, &MainWindow::set_obj_color);
    connect(sig_mw,&all_signals::return_tables,this, &MainWindow::full_tables_space);
    connect(sig_mw,&all_signals::return_atributes,this, &MainWindow::set_atributes);
    connect(sig_mw,&all_signals::return_row_in_table,this, &MainWindow::set_table);

    connect(ui->InsertButton, &QPushButton::clicked,[this]()
            {
                if (IS_BD_CONNECT)
                {
                    INSERT_FROM->show();
                    emit sig_mw->info_for_insert(tables_gui,atr_by_tables_gui);
                }
            });
    connect(ui->SQLButton, &QPushButton::clicked,[this]()
            {
                if (IS_BD_CONNECT)
                {
                    SQL_REQUEST->show();
                }
            });
    connect(ui->F5Button, &QPushButton::clicked,[this]()
            {
                if (IS_BD_CONNECT)
                {
                    emit sig_mw->read_table_all(ui->comboBox->currentText());
                }
            });
    connect(ui->UpdateButton, &QPushButton::clicked,[this]()
            {
                if (IS_BD_CONNECT)
                {
                    UPDATE_FORM->show();
                    emit sig_mw->info_for_insert(tables_gui,atr_by_tables_gui);
                }
            });
    connect(ui->indexButton, &QPushButton::clicked,[this]()
            {
                if (IS_BD_CONNECT)
                {
                    INDEX_FORM->show();
                    emit sig_mw->info_for_insert(tables_gui,atr_by_tables_gui);
                }
            });
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::set_obj_color(GUI_OBJ OBJ, QString color)
{
    switch(OBJ)
    {
        case CONN_BTN:
        {
            IS_BD_CONNECT = 1;
            ui->connect_Button->setStyleSheet("background-color:"+color+";");
            if ("green" == color)
            {
                ui->tabWidget->clear();
                ui->tabWidget->show();
            }
        }break;
    }
}

void MainWindow::full_tables_space(QStringList tables)
{
    tables_gui = tables;
    ui->comboBox->addItems(tables);

    for(int i = 0; i < tables.size(); i++)
    {
        QTableWidget *Table = new QTableWidget();
        tables_in_tabs->push_back(Table);
        ui->tabWidget->addTab(Table,tables[i]);
    }

}

void MainWindow::set_atributes(std::vector<QStringList> atr_by_tables)
{
    atr_by_tables_gui = atr_by_tables;
    for(size_t i = 0; i < tables_in_tabs->size(); i++)
    {
        tables_in_tabs->at(i)->setColumnCount(atr_by_tables[i].size());
        tables_in_tabs->at(i)->setHorizontalHeaderLabels(atr_by_tables[i]);

    }

    emit sig_mw->read_table_all(ui->comboBox->itemText(0));
}

void MainWindow::set_table(QStringList rows)
{
    QStringList atribut;
    tables_in_tabs->at(ui->comboBox->currentIndex())->setRowCount(0);
    for (int i =0; i < rows.size(); i++)
    {
        atribut = rows[i].split("|");
        tables_in_tabs->at(ui->comboBox->currentIndex())->insertRow(i);
        for (int j = 0; j < atribut.size(); j++)
        {
            tables_in_tabs->at(ui->comboBox->currentIndex())->setItem(i,j,new QTableWidgetItem(atribut[j].trimmed()));
        }
    }
}
