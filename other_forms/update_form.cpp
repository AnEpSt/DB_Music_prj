#include "update_form.h"
#include "ui_update_form.h"

update_form::update_form(all_signals *sig, QWidget *parent)
    : QWidget(parent)
    , ui_upd(new Ui::update_form)
{
    ui_upd->setupUi(this);

    if (nullptr == sig_upd)
    {
        sig_upd = sig;
    }

    connect(sig_upd,&all_signals::info_for_update,this, &update_form::set_form);
    connect(ui_upd->TableBox,&QComboBox::currentIndexChanged,[this](int id)
            {
                ui_upd->AtrBox->clear();
                ui_upd->conditionBox->clear();
                ui_upd->AtrBox->addItems(atr_by_tables_upd[id]);
                ui_upd->conditionBox->addItems(atr_by_tables_upd[id]);
            });
    connect(ui_upd->UpdateButton,&QPushButton::clicked,[this]()
            {
                QString TableName = ui_upd->TableBox->currentText();
                QString New_atr = ui_upd->AtrBox->currentText();
                QString New_val = ui_upd->New_lineEdit->text();
                QString Cond_atr = ui_upd->conditionBox->currentText();
                QString Cond_value = ui_upd->condition_lineEdit->text();

                emit sig_upd->update_bd(TableName,New_atr,New_val,Cond_atr,Cond_value);
            });
}

update_form::~update_form()
{
    delete ui_upd;
}

void update_form::set_form(const  QStringList &tables,std::vector<QStringList> &atr_by_tables)
{
    tables_upd = tables;
    atr_by_tables_upd = atr_by_tables;

    if (nullptr != ui_upd->TableBox) ui_upd->TableBox->clear();
    if (nullptr != ui_upd->AtrBox) ui_upd->AtrBox->clear();
    if (nullptr != ui_upd->conditionBox) ui_upd->conditionBox->clear();

    if (nullptr != ui_upd->TableBox) ui_upd->TableBox->addItems(tables);
    /*if (nullptr != ui_upd->AtrBox) ui_upd->AtrBox->addItems(atr_by_tables[0]);
    if (nullptr != ui_upd->conditionBox) ui_upd->conditionBox->addItems(atr_by_tables[0]);*/
}

void update_form::set_state(bool state)
{
    if (state)
    {
        ui_upd->UpdateButton->setStyleSheet("background-color:green;");
    }
    else
    {
        ui_upd->UpdateButton->setStyleSheet("background-color:red;");
    }
}
