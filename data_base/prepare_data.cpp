/*#include "prepare_data.h"
#include "db_watch.h"

prepare_data::prepare_data(All__signals *sig)
{
    if (nullptr == DB)
    {
        DB = new SQL_DB();
    }

    if (nullptr == warn_window)
    {
        warn_window = new bd_show_warn();
        warn_window->hide();
    }

    if (nullptr == sig_bd)
    {
        sig_bd = sig;
    }

    check_same = {};
}


QString prepare_data::cut_des(const QString &des)
{
    int id = -1;
    for (int i =0; i<des.size();i++)
    {
        if (des[i].isDigit())
        {
            id = i;
            break;
        }
    }

    return des.left(id);
}


void prepare_data::open_file(bool checked)
{
    QString fileName = "";
    if (!checked)
    {
        fileName = QFileDialog::getOpenFileName(nullptr, tr("Choose worked file FILE"), QDir::homePath());
        if ("" != fileName)
        {
            std::vector<QString> txt_db = read_file(fileName);
            prepare_file_db(txt_db);
        }
    }
}


std::vector<QString> prepare_data::read_file(const QString& fileName)
{
    std::vector<QString> ret_vec = {};

    if (nullptr == DB)
    {
        DB = new SQL_DB();
    }

    if (nullptr == sig_bd)
    {
        sig_bd = new All__signals();
    }


    bool access = DB->get_access();

    if (access)
    {
        if (fileName.contains("/worked_txt/"))
        {
            QFile file(fileName);
            QTextStream in(&file);
            in.setEncoding(QStringConverter::Utf8);
            if (file.open(QIODevice::ReadOnly | QIODevice::Text))
            {
                while(!in.atEnd())
                {
                    ret_vec.push_back(in.readLine());
                }
            }
        }
        else
        {
            qDebug()<<"not my save";
        }
    }
    else
    {
        qDebug()<<"не достаточно прав на выполнение запроса к БД";
        emit sig_bd->Access_err();

    }
    return ret_vec;
}

void prepare_data::prepare_file_db(std::vector<QString> txt)
{
    if (0 == txt.size()) return ;

    DB_watch *db_watch = new DB_watch();

    if (nullptr == db_watch) return;

    DB_VIEW dv_view;
    std::vector<DB_VIEW> ret_vec = {};

    QStringList line = {};

    bool isWriteDB = 0;
    for (size_t i = 0 ; i < txt.size(); i++)
    {
        line = txt[i].split("%&",Qt::SkipEmptyParts);
        if (1 < line.size())
        {
            dv_view.Type = cut_des(line[0]);
            dv_view.True_String = line[1].trimmed();

            if ("C" == dv_view.Type)
            {
                QStringList C_line = line[1].split(" ", Qt::SkipEmptyParts);
                for (int i = 6; i < C_line.size(); i++)
                {
                    if (C_line[i].contains(QRegularExpression("[A-Z]")) && C_line[i].contains(QRegularExpression("\\d")) && (7 < C_line[i].size()))
                    {
                        dv_view.PartNumber += C_line[i]+ " ";
                    }
                    else if (C_line[i].contains(QRegularExpression("[a-zA-Z]")) && !C_line[i].contains(QRegularExpression("\\d")))
                    {
                        dv_view.Company += C_line[i]+ " ";
                    }
                }
            }
            else if ("R" == dv_view.Type)
            {
                QStringList R_line = line[1].split(" ", Qt::SkipEmptyParts);
                for (int i = 4; i < R_line.size(); i++)
                {
                    if (R_line[i].contains(QRegularExpression("[A-Z]")) && R_line[i].contains(QRegularExpression("\\d")) )
                    {
                        dv_view.PartNumber += R_line[i]+ " ";
                    }
                    else if (R_line[i].contains(QRegularExpression("[a-zA-Z]")) && !R_line[i].contains(QRegularExpression("\\d")))
                    {
                        dv_view.Company += R_line[i]+ " ";
                    }
                }
            }
            else
            {
                QStringList OTH_line = line[1].split(" ", Qt::SkipEmptyParts);
                for (int i = 0; i < OTH_line.size(); i++)
                {
                    if (OTH_line[i].contains(QRegularExpression("[A-Z]")) && OTH_line[i].contains(QRegularExpression("\\d")))
                    {
                        dv_view.PartNumber += OTH_line[i]+ " ";
                    }
                    else if (OTH_line[i].contains(QRegularExpression("[a-zA-Z]")) && !OTH_line[i].contains(QRegularExpression("\\d")))
                    {
                        dv_view.Company += OTH_line[i]+ " ";
                    }
                }
            }
            dv_view.PartNumber.chop(1);
            dv_view.Company.chop(1);

            ret_vec.push_back(dv_view);
        }

        dv_view.Company = "";
        dv_view.PartNumber = "";
        dv_view.True_String = "";
        dv_view.Type = "";
    }

    std::vector<DB_VIEW> db_view;
    db_watch->full_db_table(ret_vec,DB);
    db_watch->show_db_watch();

    if (db_watch->exec_db_watch())
    {
        db_view = db_watch->scan_db_watch();
        isWriteDB = DB->LOAD_DB(db_view);
    }

    if (isWriteDB) emit sig_bd->DB_status("БД Записана");
    else emit sig_bd->DB_status("При записи БД возникли ошибки");
}

void prepare_data::check_by_bd(QString &BOM_name,QString &DES,QString &PartNumber, QString Amount, QString Comment)
{
    if (nullptr == DB || nullptr == warn_window) return;

    QPair<QString,int> elem_check;

    bool isYet = 0;
    int line_add = 0;
    for(int i =0; i < check_same.size(); i++)
    {
        if (check_same[i].first == PartNumber)
        {
            line_add = check_same[i].second;
            isYet = 1;
            break;
        }
    }

    if (isYet)
    {
        warn_window->add_des(line_add,DES.trimmed());
    }
    else
    {
        int id_partNumber = DB->SQL_SELECT_ID("ELEM_BASE","PartNumber",PartNumber.trimmed());
        QString true_String = "";

        if (0 < id_partNumber)
        {
            qDebug()<<"Элемент есть в БД, ID = "<<id_partNumber;
            true_String = DB->SQL_SELET_BY_ID("ELEM_BASE","TRUE_STRING",id_partNumber);
        }

        int line = warn_window->add_versus(true_String,BOM_name,DES,Amount,Comment);

        elem_check.first = PartNumber;
        elem_check.second = line;

        check_same.push_back(elem_check);

        if (BOM_name.trimmed() != true_String.trimmed() && (0 < id_partNumber))
        {
            qDebug()<<"Элемент не совпадает с БД: "<<BOM_name.trimmed()<<"vs"<<true_String;
        }
    }
}

void prepare_data::clear_same_vec()
{
    check_same.clear();
}

void prepare_data::clear_warn()
{
    if (nullptr == warn_window) return;

    warn_window->clear_db_watch();
}

void prepare_data::show_warn()
{
    if (nullptr == warn_window) return;

    warn_window->show();
}

bool prepare_data::exec_warn()
{
    if (nullptr == warn_window) return false;

    if (QDialog::Accepted == warn_window->exec()) return true;

    return false;
}

std::vector<NAME_OF_ELEMENT> prepare_data::get_vec_table()
{
    if (nullptr == warn_window) return {};

    std::vector<NAME_OF_ELEMENT> vec_table = warn_window->scan_matching();
    return vec_table;
}
*/
