#include "insert_from.h"
#include "ui_insert_from.h"

insert_from::insert_from(all_signals *sig, QWidget *parent)
    : QWidget(parent)
    , ui_insert(new Ui::insert_from)
{
    ui_insert->setupUi(this);
    if (nullptr == sig_insert)
    {
        sig_insert = sig;
    }

    connect(sig_insert,&all_signals::info_for_insert,this, &insert_from::set_form);
    connect(ui_insert->comboBox,&QComboBox::currentIndexChanged,this,&insert_from::set_lines);
    connect(ui_insert->TableButton,&QPushButton::clicked,[this]
            {
                QString TableName = ui_insert->comboBox->currentText();
                const QStringList &list = atr_by_tables_insert[ui_insert->comboBox->currentIndex()];
                std::vector<QString> atribute(list.begin(), list.end());
                QVariantList Value;
                for (size_t i = 0; i < lines_gui.size(); i++)
                {
                    if (lines_gui[i]->isVisible())
                    {
                        Value<<lines_gui[i]->text();
                    }
                }

                emit sig_insert->insert_in_bd(TableName,atribute,Value);
            });
    connect(sig_insert,&all_signals::insert_state,this, &insert_from::set_state);
}

insert_from::~insert_from()
{
    delete ui_insert;
}

void insert_from::set_form(QStringList tables,std::vector<QStringList> atr_by_tables)
{
    atr_by_tables_insert = atr_by_tables;
    ui_insert->comboBox->addItems(tables);

    if (!atr_by_tables_insert.empty())
    {
        set_lines(0);
    }
}

void insert_from::set_lines(int id)
{
    if (id < 0 || id >= atr_by_tables_insert.size()) return;

    if (lines_gui.size() < atr_by_tables_insert[id].size())
    {
        while (lines_gui.size() != atr_by_tables_insert[id].size())
        {
            QLineEdit *line = new QLineEdit(this);
            QLabel *label = new QLabel();
            lines_gui.push_back(line);
            label_gui.push_back(label);
            ui_insert->Atributes_Layout->addWidget(label);
            ui_insert->Atributes_Layout->addWidget(line);
        }
    }

    for (size_t i = 0; i < lines_gui.size(); i++)
    {
        lines_gui[i]->hide();
        label_gui[i]->hide();
    }

    for(size_t i = 0; i < atr_by_tables_insert[id].size();i++)
    {
        lines_gui[i]->show();
        label_gui[i]->show();
        label_gui[i]->setText(atr_by_tables_insert[id][i]);
    }
}

void insert_from::set_state(bool state)
{
    if (state)
    {
        ui_insert->TableButton->setStyleSheet("background-color:green;");
    }
    else
    {
        ui_insert->TableButton->setStyleSheet("background-color:red;");
    }
}
