#ifndef INSERT_FROM_H
#define INSERT_FROM_H

#include "All_signals.h"
#include "qlabel.h"
#include <QLineEdit>
#include <QWidget>
#include <QVariant>

namespace Ui {
class insert_from;
}

class insert_from : public QWidget
{
    Q_OBJECT
private:
    Ui::insert_from *ui_insert;

    all_signals *sig_insert = nullptr;

    std::vector<QLineEdit *> lines_gui;
    std::vector<QLabel *> label_gui;

    std::vector<QStringList> atr_by_tables_insert;
public:
    explicit insert_from(all_signals *sig,QWidget *parent = nullptr);
    ~insert_from();

public slots:

    void set_form(QStringList tables,std::vector<QStringList> atr_by_tables);
    void set_lines(int id);
    void set_state(bool state);

};

#endif // INSERT_FROM_H
