#include "data_base.h"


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

    // Unmask name, password
    r[i] = s[i] ^ s[0];
    for (i--; i >= 0; i--)
    {
        r[i] = s[i] ^ r[i + 1];
    }

    // password
    string tmp((char*)r + r[8] + r[9] - r[5] - r[7]);

    // split name, password two strings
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

    // null memory for not name, password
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
    
    sanitize(name);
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

int DataBase::FindUser(const string& name, vector<UserResult>* pRes)
{
    stringstream query;
    MYSQL_RES* res;
    MYSQL_ROW row;

    sanitize(name);

    query << "SELECT ID, User, Description FROM Users WHERE User LIKE '%" << name << "%' LIMIT " USERS_LIMIT; 

    if (mysql_query(conn, query.str().c_str())) return -1;

    res = mysql_store_result(conn);
    if (!res) return -1;


    while ((row = mysql_fetch_row(res)) != nullptr)
    {
        UserResult ur;

        
        ur.id = stoi(row[0]); 
        ur.name = row[1];
        ur.description = row[2];

        pRes->push_back(ur);
    }

    int count = mysql_num_rows(res);
    mysql_free_result(res);
    
    return count; 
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

int DataBase::GetUserID(const string& name) 
{
    stringstream query;
    MYSQL_RES* res;
    MYSQL_ROW row;
    int userID = 0; 

    sanitize(name);

    query << "SELECT ID FROM Users WHERE User = '" << name << "'"; 

    if (mysql_query(conn, query.str().c_str())) return false;

    res = mysql_store_result(conn);
    if (!res) return -1;

    
    if (mysql_num_rows(res) == 1)
    {
        row = mysql_fetch_row(res);
        userID = stoi(row[0]);
    }


    mysql_free_result(res);
    
    return userID; // if not found return 0
}

int DataBase::NewSharedFile(const string& desc, const string& name, uintmax_t size, uintmax_t crc32, int userID) 
{
    stringstream query;

    sanitize(desc);
    sanitize(name);
    
    int fileID = IsSharedFileExists(size, crc32);
    if (fileID > 0)
    {
        
        if (AddFileBinding(fileID, userID, name)) return -1;
        return fileID;
    }

    query << "INSERT INTO Files (Description, File_size, Hash_sum) VALUES(";
    query << "'" << desc << "', ";
    query << size << ", ";
    query << crc32 << ")";

    if (mysql_query(conn, query.str().c_str())) return -1;

    fileID = (int)mysql_insert_id(conn); 

    
    if (AddFileBinding(fileID, userID, name)) return -1;
    return fileID;

}

int DataBase::DelSharedFile(int fileID, int UserID)
{
    stringstream query;

    query << "DELETE FROM Bindings WHERE User_ID = " << UserID << " AND File_ID = " << fileID;

    if (mysql_query(conn, query.str().c_str())) return -1;

    stringstream query2;

    query2 << "DELETE FROM Files WHERE ID = " << fileID;
    query2 << " AND NOT EXISTS(SELECT 1 FROM Bindings WHERE File_ID = " << fileID << ")";

    return mysql_query(conn, query2.str().c_str());

}

int DataBase::FindSharedFile(const string& desc, vector<FileResult>* pRes)
{
    stringstream query;
    MYSQL_RES* res;
    MYSQL_ROW row;

    sanitize(desc);

    query << "SELECT ID, File_size, Hash_sum, Description "
          << "FROM Files WHERE Description LIKE '%" << desc << "%' LIMIT " FILES_LIMIT;

    if (mysql_query(conn, query.str().c_str())) return -1;

    res = mysql_store_result(conn);
    if (!res) return -1;


    while ((row = mysql_fetch_row(res)) != nullptr)
    {
        FileResult fr;

        
        fr.id = stoi(row[0]); 
        fr.size = stoull(row[1]);
        fr.hash = stoull(row[2]);
        fr.description = row[3];

        pRes->push_back(fr);
    }

    int count = mysql_num_rows(res);
    mysql_free_result(res);
    
    return count;
    
}

bool DataBase::CheckFileID(int FileID, int UserID)
{
    stringstream query;
    MYSQL_RES* res;
    bool found = false;

    query << "SELECT ID FROM Bindings WHERE User_ID = " << UserID << " AND File_ID = " << FileID; 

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

int DataBase::NewMessage(string& sender_name, int receiverID, const string& text, const string& attach_file_name, int status)
{
    stringstream query;
    
    sanitize(sender_name);
    sanitize(text);
    sanitize(attach_file_name);

    query << "INSERT INTO Messages (Sender, Receiver, Context, Attached_file, Status) VALUES(";
    query << "'" << sender_name << "', "; 
    query << "(SELECT User FROM Users WHERE ID = " << receiverID << "), "; 



    query << "'" << text << "', ";
    query << "'" << attach_file_name << "', ";
    query << status << ")"; //+++

   if (mysql_query(conn, query.str().c_str())) return -1;

    return (int)mysql_insert_id(conn); 

}

int DataBase::GetMessageStatus(int messID)
{
    stringstream query; 
    MYSQL_RES* res;
    MYSQL_ROW row;
    int status = STATUS_NONE; 

    query << "SELECT Status FROM Messages WHERE ID = " << messID; 

    if (mysql_query(conn, query.str().c_str())) return STATUS_NONE; 

    res = mysql_store_result(conn);
    if (!res) return STATUS_NONE; 

    
    if (mysql_num_rows(res) == 1)
    {
        row = mysql_fetch_row(res);
        status = stoi(row[0]); // Set real status
    }

    
    mysql_free_result(res);
    
    return status; 
}

int DataBase::SetMessageStatus(int messID)
{
    stringstream query;

    query << "UPDATE Messages SET Status = " << STATUS_DELIVERED << " WHERE ID = " << messID; 

    return mysql_query(conn, query.str().c_str()); 

}

int DataBase::GetHistory(string& user, int role, int status, vector<MessageResult>* pRes)
{
    stringstream query;
    MYSQL_RES* res;
    MYSQL_ROW row;

    sanitize(user);

    query << "SELECT ID, Sender, Receiver, Context, Attached_file, Created_at, Status FROM Messages WHERE ";

    if (role == ROLE_SENDER)
    {
        query << "Sender = '" << user << "'";
    }
    else if (role == ROLE_RECEIVER)
    {
        query << "Receiver = '" << user << "'";
    }
    else
    {
        query << "(Sender = '" << user << "' OR Receiver = '" << user << "')";
    }

    if (status != STATUS_ANY)
    {
        query << " AND Status = " << status;
    }

    query << " LIMIT " HISTORY_LIMIT; 

    
    if (mysql_query(conn, query.str().c_str())) return -1;

    res = mysql_store_result(conn);
    if (!res) return -1;

    while ((row = mysql_fetch_row(res)) != nullptr)
    {
        MessageResult mr;

        mr.id = stoi(row[0]);
        mr.sender = row[1];
        mr.receiver = row[2];
        mr.context = row[3];
        mr.Attached_file = row[4];
        mr.date_time = row[5];    
        mr.status = stoi(row[6]);

        pRes->push_back(mr);
    }

    int count = mysql_num_rows(res);
    mysql_free_result(res);
    return count;
}

int DataBase::NewLogRecord(const string& str)
{
    stringstream query;

// query << "INSERT INTO Logs SET Text = '" << str << "'";

    query << "INSERT INTO Logs (Text) VALUES(";
        query << "'" << str << "')";

    int rc = mysql_query(conn, query.str().c_str());
    
        if (rc)
        {
            write_log(str);
        }
        return rc;

    return 0; //+++ OK
}

int DataBase::IsSharedFileExists(uintmax_t size, uintmax_t crc32)
{
    stringstream query;
    MYSQL_RES* res;
    int fileID = 0; // Shared file is not exists

    query << "SELECT ID FROM Files WHERE File_size = " << size << " AND Hash_sum = " << crc32;

    if (mysql_query(conn, query.str().c_str())) return -1;

    res = mysql_store_result(conn);
    if (!res) return -1;

    if (mysql_num_rows(res) == 1)
    {
        MYSQL_ROW row = mysql_fetch_row(res);
        fileID = stoi(row[0]);
    }

    mysql_free_result(res);
    return fileID;
}

int DataBase::AddFileBinding(int fileID, int userID, const string& local_file_name)
{
    stringstream query;

    sanitize(local_file_name);

    query << "INSERT INTO Bindings (User_ID, File_ID, File_name) VALUES(";
    query << userID << ", ";
    query << fileID << ", ";
    query << "'" << local_file_name << "')";

    return mysql_query(conn, query.str().c_str());
}

//for "download"

//Getting a list of owners of a shared file (binding list)
int DataBase::GetFileOwners(int fileID, vector<Owner>* pRes)
{
    stringstream query;
    MYSQL_RES* res;
    int i, n;

    query << "SELECT User_ID, File_name FROM Bindings WHERE File_ID = " << fileID;

    if (mysql_query(conn, query.str().c_str())) return -1;

    res = mysql_store_result(conn);
    if (!res) return -1;

    n = mysql_num_rows(res);

    for (i = 0; i < n; i++)
    {
        MYSQL_ROW row = mysql_fetch_row(res);
        Owner br;

        br.user_id = stoi(row[0]);
        br.local_file_name = row[1];

        pRes->push_back(br);
    }

    mysql_free_result(res);
    return n;
}

// Increment the counter of shared file downloads (for viewing statistics - for future reference)
int DataBase::UpdateFileCounter(int fileID)
{
    stringstream query;

    query << "UPDATE Files SET Counter = LAST_INSERT_ID(Counter + 1) WHERE ID = " << fileID;

    if (mysql_query(conn, query.str().c_str())) return -1;

    return (int)mysql_insert_id(conn); // new value
}

// Get the size of the shared file to check the validity of the block number in the "download" request
uintmax_t DataBase::GetFileSize(int fileID)
{
    stringstream query;
    MYSQL_RES* res;
    uintmax_t f_size = 0; // Shared file is not exists

    query << "SELECT File_size FROM Files WHERE ID = " << fileID;

    if (mysql_query(conn, query.str().c_str())) return 0;

    res = mysql_store_result(conn);
    if (!res) return 0;

    if (mysql_num_rows(res) == 1)
    {
        MYSQL_ROW row = mysql_fetch_row(res);
        f_size = stoull(row[0]);
    }

    mysql_free_result(res);
    return f_size;
}

bool DataBase::CheckMessID(int messID)
{
    stringstream query;
    MYSQL_RES* res;
    bool found = false;

    query << "SELECT ID FROM Messages WHERE ID = " << messID; 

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

