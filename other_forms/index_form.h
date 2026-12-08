#ifndef INDEX_FORM_H
#define INDEX_FORM_H

#include "All_signals.h"
#include <QWidget>

namespace Ui {
class index_form;
}

class index_form : public QWidget
{
    Q_OBJECT
private:
    Ui::index_form *ui_index;

    all_signals *sig_index = nullptr;

    QStringList tables_ind;
    std::vector<QStringList> atr_by_tables_ind;

    void closeEvent(QCloseEvent *event) override;

public:
    explicit index_form(all_signals *sig, QWidget *parent = nullptr);
    ~index_form();

public slots:
    void set_form(QStringList &tables,std::vector<QStringList> &atr_by_tables);
    void set_state(bool state);
};

#endif // INDEX_FORM_H
