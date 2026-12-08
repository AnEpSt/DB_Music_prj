#ifndef UPDATE_FORM_H
#define UPDATE_FORM_H

#include "All_signals.h"
#include <QWidget>

namespace Ui {
class update_form;
}

class update_form : public QWidget
{
    Q_OBJECT
private:
    Ui::update_form *ui_upd;

    all_signals *sig_upd = nullptr;

    QStringList tables_upd;
    std::vector<QStringList> atr_by_tables_upd;

public:
    explicit update_form(all_signals *sig,QWidget *parent = nullptr);
    ~update_form();

public slots:
    void set_form(const QStringList &tables, std::vector<QStringList> &atr_by_tables);
    void set_state(bool state);

};

#endif // UPDATE_FORM_H
