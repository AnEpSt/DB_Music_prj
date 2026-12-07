#include "index_form.h"
#include "ui_index_form.h"

index_form::index_form(all_signals *sig, QWidget *parent)
    : QWidget(parent)
    , ui_index(new Ui::index_form)
{
    ui_index->setupUi(this);

    if (nullptr == sig_index)
    {
        sig_index = sig;
    }

    connect(sig_index,&all_signals::info_for_insert,this, &index_form::set_form);
    connect(ui_index->TableBox,&QComboBox::currentIndexChanged,[this](int id)
            {
                ui_index->AtrBox->clear();
                ui_index->AtrBox->addItems(atr_by_tables_ind[id]);
            });

    connect(ui_index->IndexButton,&QPushButton::clicked,[this]()
            {
                QString TableName = ui_index->TableBox->currentText();
                QString Atr = ui_index->AtrBox->currentText();

                emit sig_index->index_bd(TableName,Atr);
            });
}

index_form::~index_form()
{
    delete ui_index;
}


void index_form::set_form(QStringList &tables,std::vector<QStringList> &atr_by_tables)
{
    tables_ind = tables;
    atr_by_tables_ind = atr_by_tables;

    ui_index->TableBox->clear();
    ui_index->AtrBox->clear();

    ui_index->TableBox->addItems(tables);
    ui_index->AtrBox->addItems(atr_by_tables[0]);

}
