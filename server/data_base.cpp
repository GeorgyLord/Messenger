#include "data_base.h"

// Простейшая защита от SQL-инъекций злоумышленников
// (удаление из строки пробелов и кавычек, чтобы нельзя было корректно модифицировать SQL-запрос)
static void sanitize(string& s)
{
    s.erase(remove_if(s.begin(), s.end(), [](unsigned char c)
    {
        return isspace(c) || c == '\'' || c == '\"';
    }), s.end());
}

DataBase::DataBase()
{
    char pass[] = "12345";

    // TODO: pass unmasked

    conn = mysql_init(nullptr);
    if (conn)
    {
        if (!mysql_real_connect(conn, HOST_NAME, ADMIN_NAME, pass, DB_NAME, 0, nullptr, 0))
        {
            mysql_close(conn);
            conn = nullptr;
        }
    }
}

DataBase::~DataBase()
{
    if (conn)
    {
        mysql_close(conn);
    }
}

int DataBase::RawQuery(const string& query)
{
    return mysql_query(conn, query.c_str());
}

int DataBase::NewAccount(string& name, string& pass, const string& desc)
{
    stringstream query;

    sanitize(name);
    sanitize(pass);

    query << "INSERT INTO Users (User, Passwd, Description) VALUES(";
    query << "'" << name << "', ";
    query << "'" << pass << "', ";
    query << "'" << desc << "')";

    return mysql_query(conn, query.str().c_str());
}

int DataBase::DelAccount(const string& name)
{
    stringstream query;

    query << "DELETE FROM Users WHERE User = ";
    query << "'" << name << "'";

    return mysql_query(conn, query.str().c_str());
}

int DataBase::UserAuth(string& name, string& pass)
{
    stringstream query;
    MYSQL_RES* res;
    int userID = 0; // User not found

    sanitize(name);
    sanitize(pass);

    query << "SELECT ID FROM Users WHERE User = ";
    query << "'" << name << "'";
    query << " AND Passwd = ";
    query << "'" << pass << "'";

    if (mysql_query(conn, query.str().c_str())) return -1;

    res = mysql_store_result(conn);
    if (!res) return -1;

    if (mysql_num_rows(res) == 1)
    {
        MYSQL_ROW row = mysql_fetch_row(res);
        userID = atoi(row[0]);
    }

    mysql_free_result(res);
    return userID;
}

//int DataBase::FindUser(const string& name, vector<UserResult>* pRes)
//{
//}

int DataBase::GetUserID(const string& name)
{
    stringstream query;
    MYSQL_RES* res;
    int userID = 0; // User not found

    query << "SELECT ID FROM Users WHERE User = ";
    query << "'" << name << "'";

    if (mysql_query(conn, query.str().c_str())) return -1;

    res = mysql_store_result(conn);
    if (!res) return -1;

    if (mysql_num_rows(res) == 1)
    {
        MYSQL_ROW row = mysql_fetch_row(res);
        userID = atoi(row[0]);
    }

    mysql_free_result(res);
    return userID;
}

int DataBase::NewSharedFile(const string& desc, const string& name, size_t size, unsigned int crc32, int userID)
{
    stringstream query;

    // TODO

    return mysql_query(conn, query.str().c_str());
}

int DataBase::DelSharedFile(int fileID)
{
    stringstream query;

    // TODO

    return mysql_query(conn, query.str().c_str());
}

//int DataBase::FindSharedFile(const string& desc, vector<FileResult>* pRes)
//{
//}

int DataBase::NewMessage(int srcID, int dstID, const string& text, const string& attach_file_name)
{
    stringstream query;

    // TODO

    return mysql_query(conn, query.str().c_str());
}

int DataBase::GetMessageStatus(int messID)
{
    stringstream query;
    int status = -1; // Error

    // TODO

    return status; // 0 - ожидает подключения клиента назначения и передачи, 1 - доставлено
}

//int DataBase::GetHistory(int srcID, int dstID, vector<HistoryResult>* pRes)
//{
//}

int DataBase::NewLogRecord(const string& str)
{
    stringstream query;

    // TODO

    return mysql_query(conn, query.str().c_str());
}

//int DataBase::GetLogRecords(vector<LogResult>* pRes)
//{
//}

int DataBase::ClearLog()
{
    string query("TRUNCATE TABLE Log");

    return mysql_query(conn, query.c_str());
}
