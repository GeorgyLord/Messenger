#pragma once

#include <mysql.h>
#include <algorithm>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>

#define HOST_NAME  "127.0.0.1" // "localhost"
#define DB_NAME    "messenger_db"
#define ADMIN_NAME "sasha"

using namespace std;

class DataBase
{
private:
    MYSQL* conn;

public:
    DataBase();
    ~DataBase();

    bool IsConnect() { return conn ? true : false; }
    int  RawQuery(const string& query);

    int NewAccount(string& name, string& pass, const string& desc);
    int DelAccount(const string& name);
    int UserAuth(string& name, string& pass);
//    int FindUser(const string& name, vector<UserResult>* pRes);
    int GetUserID(const string& name);

    int NewSharedFile(const string& desc, const string& name, size_t size, unsigned int crc32, int userID);
    int DelSharedFile(int fileID);
//    int FindSharedFile(const string& desc, vector<FileResult>* pRes);

    int NewMessage(int srcID, int dstID, const string& text, const string& attach_file_name);
    int GetMessageStatus(int messID);
//    int GetHistory(int srcID, int dstID, vector<HistoryResult>* pRes);

    int NewLogRecord(const string& str);
//    int GetLogRecords(vector<LogResult>* pRes);
    int ClearLog(); // For debug
};
