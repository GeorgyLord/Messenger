#pragma once

#include <mysql/mysql.h>
#include <algorithm>
#include <string>
#include <cstring>
#include <sstream>
#include <vector>
#include <cstdlib>

#include "old_logger.h"

#define DB_NAME "messenger_db"


#define USERS_LIMIT   "10"
#define FILES_LIMIT   "10"
#define HISTORY_LIMIT "100" // This requires some thought. Ideally, the history should fit into a 4KB buffer.

using namespace std;

enum {
    STATUS_NONE = -1,
    STATUS_AWAITING = 0,
    STATUS_DELIVERED = 1,
    STATUS_ANY = 2
};

enum
{
    ROLE_SENDER = 0,
    ROLE_RECEIVER = 1,
    ROLE_ANY = 2
};

struct FileResult {
    int id;
    uintmax_t size; 
    uintmax_t hash;
    string description;
};

struct UserResult {
    int id;
    string name;
    string description;
};

struct MessageResult {
    int id;
    string sender;   
    string receiver; 
    string context;
    string Attached_file;
    string date_time;
    int status;
};

struct Owner {
    int user_id;
    string local_file_name;
};

class DataBase
{
private:
    MYSQL* conn;


    int IsSharedFileExists(uintmax_t size, uintmax_t crc32);
    int AddFileBinding(int fileID, int UserID, string& local_file_name);

public:
    DataBase();
    ~DataBase();

    bool IsConnect() { return conn ? true : false; }

    int NewAccount(string& name, string& pass, const string& desc);
    int DelAccount(string& name);
    int UserAuth(string& name, string& pass);

    int FindUser(string& name, vector<UserResult>* pRes);
    int GetUserID(string& name);
    bool CheckUserID(const string& id);

    pair<int,int> NewSharedFile(string& name,string& desc, uintmax_t size, uintmax_t crc32, int userID);
    int DelSharedFile(int fileID, int UserID);
    int FindSharedFile(string& desc, vector<FileResult>* pRes);
    bool CheckFileID(int FileID, int UserID);

    int NewMessage(string& sender_name, int receiverID, string& text, string& attach_file_name, int status);
    int GetMessageStatus(int messID);
    int SetMessageStatus(int messID);
    int GetHistory(string& user, int role, int status, vector<MessageResult>* pRes);
    bool CheckMessID(int messID);

    int NewLogRecord(const string& str);

    int GetFileOwners(int fileID, vector<Owner>* pRes); 
    int UpdateFileCounter(int fileID);
    uintmax_t GetFileSize(int fileID);
};

