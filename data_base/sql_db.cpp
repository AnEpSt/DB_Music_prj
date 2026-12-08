#include "SQL_DB.h"
#include "structs.h"

#define PASSWD "postgress"
SQL_DB::SQL_DB(all_signals *sig)
{
    qDebug()<<QSqlDatabase::drivers();
    if (nullptr == sig_db)
    {
        sig_db = sig;
    }

    if (nullptr == db)
    {
        db = new QSqlDatabase();
        *db = QSqlDatabase::addDatabase("QPSQL");
    }

    connect(sig_db,&all_signals::data_base_get_connect,this,&SQL_DB::connet_to_data_base);
    connect(sig_db,&all_signals::insert_in_bd,this,&SQL_DB::SQL_INSERT);
    connect(sig_db,&all_signals::read_table_all,this,&SQL_DB::SQL_TABLE_ALL);
    connect(sig_db,&all_signals::any_sql_get,this,&SQL_DB::SQL_ANY);
    connect(sig_db,&all_signals::update_bd,this,&SQL_DB::SQL_UPDATE);
    connect(sig_db,&all_signals::index_bd,this,&SQL_DB::SQL_INDEX);
}



void SQL_DB::connet_to_data_base()
{
    IS_CONNECT = !IS_CONNECT;

    if (IS_CONNECT)
    {
        qDebug()<<"Подключение к БД";
        db->setHostName("localhost");
        db->setDatabaseName("music_db");
        db->setPort(5432);
        db->setUserName("postgres");
        db->setPassword(PASSWD);

        /*ini_path = QDir::currentPath()+"/app_set.ini";

        QFileInfo fileInfo(ini_path);

        QString login = "";
        QString password = "";

        if (fileInfo.exists() && fileInfo.isFile())
        {
            QSettings sett(ini_path, QSettings::IniFormat);

            root_access = sett.value("access/root_bd",false).toBool();

            if (root_access)
            {
                qDebug()<<"mysql под qt_root";
                login = sett.value("qt_root/login").toString();
                password = sett.value("qt_root/password").toString();
            }
            else
            {
                qDebug()<<"mysql под qt_user";
                login = sett.value("qt_user/login").toString();
                password = sett.value("qt_user/password").toString();
            }
        }
        else
        {
            qDebug()<<"mysql под qt_user";
            login = "QTConnect";
            password = "qtAccess";
        }

        db->setUserName(login);
        db->setPassword(password);
        */


        if (db->open())
        {
            QSqlQuery query(*db);
            query.exec("SET client_min_messages TO WARNING;");

            if (!query.exec("CREATE TABLE IF NOT EXISTS Genres ("
                            "genre_id SERIAL PRIMARY KEY, "
                            "genre_name VARCHAR(50) NOT NULL UNIQUE);"))
            {
                qDebug() << "Ошибка Genres:" << query.lastError().text();
            }

            if (!query.exec("CREATE TABLE IF NOT EXISTS Artists ("
                            "artist_id SERIAL PRIMARY KEY, "
                            "artist_name VARCHAR(100) NOT NULL, "
                            "country VARCHAR(50) DEFAULT 'Не указана', "
                            "debut_year INT CHECK (debut_year >= 1948 AND debut_year <= 2026));"))
            {
                qDebug() << "Ошибка Artists:" << query.lastError().text();
            }

            if (!query.exec("CREATE TABLE IF NOT EXISTS Albums ("
                            "album_id SERIAL PRIMARY KEY, "
                            "title VARCHAR(150) NOT NULL, "
                            "release_year INT NOT NULL CHECK (release_year >= 1948), "
                            "artist_id INT NOT NULL, "
                            "total_duration INT NOT NULL DEFAULT 0 CHECK (total_duration >= 0), "
                            "FOREIGN KEY (artist_id) REFERENCES Artists(artist_id));"))
            {
                qDebug() << "Ошибка Albums:" << query.lastError().text();
            }

            if (!query.exec("CREATE TABLE IF NOT EXISTS Tracks ("
                            "track_id SERIAL PRIMARY KEY, "
                            "title VARCHAR(150) NOT NULL, "
                            "duration_sec INT NOT NULL CHECK (duration_sec > 0), "
                            "track_number INT NOT NULL CHECK (track_number > 0), "
                            "album_id INT NOT NULL, "
                            "genre_id INT NOT NULL, "
                            "FOREIGN KEY (album_id) REFERENCES Albums(album_id), "
                            "FOREIGN KEY (genre_id) REFERENCES Genres(genre_id));"))
            {
                qDebug() << "Ошибка Tracks:" << query.lastError().text();
            }

            if (!query.exec("CREATE TABLE IF NOT EXISTS Playlists ("
                            "playlist_id SERIAL PRIMARY KEY, "
                            "playlist_name VARCHAR(100) NOT NULL UNIQUE, "
                            "created_at DATE NOT NULL DEFAULT CURRENT_DATE);"))
            {
                qDebug() << "Ошибка Playlists:" << query.lastError().text();
            }

            if (!query.exec("CREATE TABLE IF NOT EXISTS Playlist_Tracks ("
                            "playlist_id INT, "
                            "track_id INT, "
                            "added_date DATE NOT NULL DEFAULT CURRENT_DATE, "
                            "PRIMARY KEY (playlist_id, track_id), "
                            "FOREIGN KEY (playlist_id) REFERENCES Playlists(playlist_id), "
                            "FOREIGN KEY (track_id) REFERENCES Tracks(track_id));"))
            {
                qDebug() << "Ошибка Playlist_Tracks:" << query.lastError().text();
            }

            QString color = "green";
            emit sig_db->set_color(GUI_OBJ::CONN_BTN, color);

            QStringList tableList = db->tables();

            if (!tableList.isEmpty()) emit sig_db->return_tables(tableList);

            QStringList atributes;
            for (int i = 0; i < tableList.size(); i++)
            {
                QSqlRecord rec = db->record(tableList[i]);
                for (int j = 0; j < rec.count(); j++)
                {
                    atributes.push_back(rec.fieldName(j));
                }
                atributes_by_table.push_back(atributes);
                atributes.clear();
            }

            emit sig_db->return_atributes(atributes_by_table);


        }
        else
        {
            QString color = "red";
            emit sig_db->set_color(GUI_OBJ::CONN_BTN, color);
            qDebug() << "Не подключился к БД:" << db->lastError().text();
        }
    }
    else
    {
        QString color = "red";

        if (db->isOpen())
        {
            db->close();
            qDebug() << "Отключено от БД";
            emit sig_db->set_color(GUI_OBJ::CONN_BTN, color);
        }
    }

}

bool SQL_DB::get_access()
{
    qDebug()<<"ptr db = "<<db;
    return root_access;
}

void SQL_DB::SQL_ANY(const QString &SQL_Request)
{
    QSqlQuery query;
    QStringList rows;
    QString row_table = "";
    QStringList headers;

    if (!query.exec(SQL_Request))
    {
        qDebug() << "Ошибка SQL:" << query.lastError().text();
    }

    QSqlRecord rec = query.record();
    int colCount = rec.count();


    for (int col = 0; col < colCount; ++col)
    {
        headers << rec.fieldName(col);
    }

    while(query.next())
    {


        row_table = "";
        for (int i = 0; i <colCount; i++)
        {
            QVariant field = query.value(i);
            row_table += field.toString()+" | ";
        }
        qDebug() <<row_table;
        rows.push_back(row_table);
    }

    emit sig_db->return_any_sql(headers,rows);


}

void SQL_DB::SQL_INDEX(QString &TableName, QString &Atr)
{
    if (nullptr == db || !db->isOpen() ) return ;
    if (TableName.isEmpty()) return;
    if (Atr.isEmpty()) return;

    QSqlQuery query(*db);

    QString indexName = "idx_" + TableName.trimmed() + "_" + Atr.trimmed();

    if (!query.exec("CREATE INDEX IF NOT EXISTS " + indexName + " ON " + TableName.trimmed() + " (" + Atr.trimmed() + ");"))
    {
        qDebug() << "Ошибка создания индекса:" << query.lastError().text();
        emit sig_db->index_state(false);
        return;
    }

    emit sig_db->index_state(true);
}

void SQL_DB::SQL_TABLE_ALL(const QString &TableName)
{
    if (nullptr == db || !db->isOpen() ) return ;
    if (TableName.isEmpty()) return;

    QStringList rows;
    QSqlQuery query(*db);

    query.exec("SELECT * FROM "+TableName);

    QString row_table = "";

    while(query.next())
    {
        row_table = "";
        for (int i = 0; i < query.record().count(); i++)
        {
            QVariant field = query.value(i);
            row_table += field.toString()+" | ";
        }
        qDebug() <<TableName+ " ID "+ row_table;
        rows.push_back(row_table);
    }

    emit sig_db->return_row_in_table(rows);
}

bool SQL_DB::SQL_INSERT(const QString &TableName, std::vector<QString> atribute,QVariantList Value)
{
    if (nullptr == db || !db->isOpen()) return false;
    if (TableName.isEmpty()) return false;
    if (0 == atribute.size()) return false;

    QSqlQuery query(*db);

    QString parametrs = "";
    QString values_parametrs = "";

    QStringList keys ={};

    for (size_t i = 0; i < atribute.size(); i++)
    {
        if (Value[i].toString().trimmed().isEmpty())
        {
            continue;
        }
        parametrs += atribute[i]+",";
        values_parametrs += ":"+atribute[i]+",";

    }
    parametrs.chop(1);
    values_parametrs.chop(1);
    query.prepare("INSERT INTO " + TableName + " (" + parametrs + ") VALUES (" + values_parametrs + ");");
    for (size_t i = 0; i < atribute.size(); i++)
    {
        query.bindValue(":" + atribute[i],Value[i]);
    }

    if (!query.exec())
    {
        qDebug() << "Ошибка вставки данных:" << query.lastError().text();
        emit sig_db->insert_state(false);
        return false;
    }
    emit sig_db->insert_state(true);
    return true;
}

void SQL_DB::SQL_UPDATE(QString &TableName,QString &New_atr,QString &New_val,QString &Cond_atr,QString &Cond_value)
{
    if (nullptr == db || !db->isOpen()) return ;
    if (TableName.isEmpty()) return;
    if (New_atr.isEmpty()) return;
    if (New_val.isEmpty()) return;
    if (Cond_atr.isEmpty()) return;
    if (Cond_value.isEmpty()) return;


    QSqlQuery query(*db);
    query.prepare("UPDATE " + TableName.trimmed() + " SET " + New_atr.trimmed() + " = :value WHERE " + Cond_atr.trimmed()+ "= :cond_val");

    bool isIntVal = false;
    bool isIntCond = false;

    int intVal = New_val.trimmed().toInt(&isIntVal);
    query.bindValue(":value", isIntVal ? QVariant(intVal) : QVariant(New_val.trimmed()));

    int intCond = Cond_value.trimmed().toInt(&isIntCond);
    query.bindValue(":cond_val", isIntCond ? QVariant(intCond) : QVariant(Cond_value.trimmed()));


    if (!query.exec())
    {
        qDebug() << "Ошибка обновление данных:" << query.lastError().text();
        emit sig_db->update_state(false);
    }
    else
    {
        qDebug() << "Обновлено строк:" << query.numRowsAffected();
        emit sig_db->update_state(true);
    }

}

int SQL_DB::SQL_SELECT_ID(const QString &TableName,const QString& Column_name,QVariant Value)
{
    if (nullptr == db || !db->isOpen()) return -1;
    if (TableName.isEmpty()) return -1;
    if (Column_name.isEmpty()) return -1;

    int ID = 0;
    QSqlQuery query(*db);

    query.prepare("SELECT id FROM " + TableName + " WHERE " + Column_name + " = :value;");

    query.bindValue(":value", Value);
    if (!query.exec()) qDebug() << "Ошибка выбора по ID:" << query.lastError().text();
    else if (query.next()) ID = query.value(0).toInt();

    return ID;
}

QString SQL_DB::SQL_SELET_BY_ID(const QString &TableName,const QString& atribute,int ID)
{
    if (nullptr == db || !db->isOpen()) return "";
    if (TableName.isEmpty()) return "";
    if (atribute.isEmpty()) return "";

    QSqlQuery query(*db);
    QString ret_string = "";
    query.prepare("SELECT "+ atribute +" FROM " + TableName + " WHERE id = :id;");

    query.bindValue(":id", ID);
    if (!query.exec()) qDebug() << "Ошибка выбора по atribute:" << query.lastError().text();
    else if (query.next()) ret_string = query.value(0).toString();

    return ret_string;
}

/*bool SQL_DB::LOAD_DB(const std::vector<DB_VIEW> DATA_TO_DB)
{
    if (0 == DATA_TO_DB.size()) return false;

    std::vector<QString> atribute = {"Type_elem","PartNumber","Company","TRUE_STRING"};
    QVariantList values = {};
    int ID_type = 0;
    int ID_company = 0;
    bool isSQL_INSERT = 1;
    for (size_t i = 0; i < DATA_TO_DB.size(); i++)
    {
        ID_type = SQL_SELECT_ID("TYPE_ELEM","Type",DATA_TO_DB[i].Type);
        if (0 == ID_type) break;
        ID_company = SQL_SELECT_ID("Manufacturer","Name_company",DATA_TO_DB[i].Company);
        if (0 == ID_company)
        {
            SQL_INSERT("Manufacturer",{"Name_company"},{DATA_TO_DB[i].Company});
            ID_company = SQL_SELECT_ID("Manufacturer","Name_company",DATA_TO_DB[i].Company);
        }
        values<<ID_type<<DATA_TO_DB[i].PartNumber<<ID_company<<DATA_TO_DB[i].True_String;
        isSQL_INSERT = isSQL_INSERT & SQL_INSERT("ELEM_BASE",atribute,values);

        ID_type = 0;
        ID_company = 0;
        values ={};
    }

    if (isSQL_INSERT)
    {
        qDebug()<<"БД Записана без ошибок";
        return isSQL_INSERT;
    }
    else
    {
        qDebug()<<"При записи БД возникли ошибки";
        return isSQL_INSERT;
    }
}*/
