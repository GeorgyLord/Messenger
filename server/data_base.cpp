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
    unsigned char s[] = {18, 18, 27, 9, 80, 3, 1, 7, 1, 39};
    unsigned char r[sizeof(s) + 1] = {};

    int i = sizeof(s) - 1;

    r[i] = s[i] ^ s[0];
    for (i--; i >= 0; i--)
    {
        r[i] = s[i] ^ r[i + 1];
    }

    string tmp((char*)r + r[8] + r[9] - r[5] - r[7]);

    r[r[8] + r[9] - r[5] - r[7]] = 0;

    conn = mysql_init(nullptr);
    if (conn)
    {
        if (!mysql_real_connect(conn, nullptr, (const char*)r, "12345ABC77VLKVaslKa<cl*"/*tmp.c_str()*/, DB_NAME, 0, nullptr, 0))
        {
            mysql_close(conn);
            conn = nullptr;
        }
    }

    memset(s, 0, sizeof(s));
    memset(r, 0, sizeof(r));
    fill(tmp.begin(), tmp.end(), 0);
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

bool DataBase::CheckUserID(const string& id)
{
    stringstream query;
    MYSQL_RES* res;
    bool found = false;

    query << "SELECT ID FROM Users WHERE ID = " << id;

    if (mysql_query(conn, query.str().c_str())) return false;

    res = mysql_store_result(conn);
    if (!res) return false;

    if (mysql_num_rows(res) == 1)
    {
        found = true;
    }

    mysql_free_result(res);
    return found;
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

    return status; // 0 - ожидает подключения клиента-получателя и передачи, 1 - доставлено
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
