// Copyright 2024 BlueBird Team

#include "data_base.h"  // NOLINT(build/include_subdir)

#include <fstream>
#include <iterator>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

static void sanitize(std::string* s) {
  s->erase(std::remove_if(s->begin(), s->end(),
                          [](unsigned char c) {
                            return std::isspace(c) || c == '\'' || c == '\"';
                          }),
           s->end());
}

DataBase::DataBase() {
  unsigned char s[] = {18, 18, 27, 9, 80, 3, 1, 7, 1, 39};
  unsigned char r[sizeof(s) + 1] = {};

  int i = sizeof(s) - 1;

  // Unmask name, password
  r[i] = s[i] ^ s[0];
  for (i--; i >= 0; i--) {
    r[i] = s[i] ^ r[i + 1];
  }

  // password
  std::string tmp(reinterpret_cast<char*>(r) + r[8] + r[9] - r[5] - r[7]);

  // split name, password two strings
  r[r[8] + r[9] - r[5] - r[7]] = 0;

  conn_ = mysql_init(nullptr);
  if (conn_) {
    if (!mysql_real_connect(conn_, nullptr,
                            reinterpret_cast<const char*>(r),
                            "12345ABC77VLKVaslKa<cl*", kDbName, 0,
                            nullptr, 0)) {
      mysql_close(conn_);
      conn_ = nullptr;
    }
  }

  // null memory for not name, password
  memset(s, 0, sizeof(s));
  memset(r, 0, sizeof(r));
  std::fill(tmp.begin(), tmp.end(), 0);
}

DataBase::~DataBase() {
  if (conn_) {
    mysql_close(conn_);
  }
}

int DataBase::new_account(const std::string& name, const std::string& pass,
                          const std::string& desc) {
  std::stringstream query;
  std::string name_copy = name;
  std::string pass_copy = pass;

  sanitize(&name_copy);
  sanitize(&pass_copy);

  query << "INSERT INTO Users (User, Passwd, Description) VALUES(";
  query << "'" << name_copy << "', ";
  query << "'" << pass_copy << "', ";
  query << "'" << desc << "')";

  return mysql_query(conn_, query.str().c_str());
}

int DataBase::del_account(const std::string& name) {
  std::stringstream query;

  query << "DELETE FROM Users WHERE User = ";
  query << "'" << name << "'";

  return mysql_query(conn_, query.str().c_str());
}

int DataBase::user_auth(std::string& name, std::string& pass) {
  std::stringstream query;
  MYSQL_RES* res;
  int user_id = 0;

  sanitize(&name);
  sanitize(&pass);

  query << "SELECT ID FROM Users WHERE User = ";
  query << "'" << name << "'";
  query << " AND Passwd = ";
  query << "'" << pass << "'";

  if (mysql_query(conn_, query.str().c_str())) return -1;

  res = mysql_store_result(conn_);
  if (!res) return -1;

  if (mysql_num_rows(res) == 1) {
    MYSQL_ROW row = mysql_fetch_row(res);
    user_id = atoi(row[0]);
  }

  mysql_free_result(res);
  return user_id;
}

int DataBase::find_user(const std::string& name,
                        std::vector<UserResult>* result) {
  std::stringstream query;
  MYSQL_RES* res;
  MYSQL_ROW row;

  query << "SELECT ID, User, Description FROM Users WHERE User LIKE '%"
        << name << "%' LIMIT " << kUsersLimit;

  if (mysql_query(conn_, query.str().c_str())) return -1;

  res = mysql_store_result(conn_);
  if (!res) return -1;

  while ((row = mysql_fetch_row(res)) != nullptr) {
    UserResult ur;

    ur.id = std::stoi(row[0]);
    ur.name = row[1];
    ur.description = row[2];

    result->push_back(ur);
  }

  int count = mysql_num_rows(res);
  mysql_free_result(res);

  return count;
}

bool DataBase::check_user_id(const std::string& id) {
  std::stringstream query;
  MYSQL_RES* res;
  bool found = false;

  query << "SELECT ID FROM Users WHERE ID = " << id;

  if (mysql_query(conn_, query.str().c_str())) return false;

  res = mysql_store_result(conn_);
  if (!res) return false;

  if (mysql_num_rows(res) == 1) {
    found = true;
  }

  mysql_free_result(res);
  return found;
}

int DataBase::get_user_id(const std::string& name) {
  std::stringstream query;
  MYSQL_RES* res;
  MYSQL_ROW row;
  int user_id = 0;

  query << "SELECT ID FROM Users WHERE User = '" << name << "'";

  if (mysql_query(conn_, query.str().c_str())) return false;

  res = mysql_store_result(conn_);
  if (!res) return -1;

  if (mysql_num_rows(res) == 1) {
    row = mysql_fetch_row(res);
    user_id = std::stoi(row[0]);
  }

  mysql_free_result(res);

  return user_id;
}

int DataBase::new_shared_file(const std::string& desc, const std::string& name,
                              uintmax_t size, uintmax_t crc32, int user_id) {
  std::stringstream query;

  int file_id = is_shared_file_exists(size, crc32);
  if (file_id > 0) {
    if (add_file_binding(file_id, user_id, name)) return -1;
    return file_id;
  }

  query << "INSERT INTO Files (Description, File_size, Hash_sum) VALUES(";
  query << "'" << desc << "', ";
  query << size << ", ";
  query << crc32 << ")";

  if (mysql_query(conn_, query.str().c_str())) return -1;

  file_id = static_cast<int>(mysql_insert_id(conn_));

  if (add_file_binding(file_id, user_id, name)) return -1;
  return file_id;
}

int DataBase::del_shared_file(int file_id, int user_id) {
  std::stringstream query;

  query << "DELETE FROM Bindings WHERE User_ID = " << user_id
        << " AND File_ID = " << file_id;

  if (mysql_query(conn_, query.str().c_str())) return -1;

  std::stringstream query2;

  query2 << "DELETE FROM Files WHERE ID = " << file_id;
  query2 << " AND NOT EXISTS(SELECT 1 FROM Bindings WHERE File_ID = "
         << file_id << ")";

  return mysql_query(conn_, query2.str().c_str());
}

int DataBase::find_shared_file(const std::string& desc,
                               std::vector<FileResult>* result) {
  std::stringstream query;
  MYSQL_RES* res;
  MYSQL_ROW row;

  query << "SELECT ID, File_size, Hash_sum, Description "
        << "FROM Files WHERE Description LIKE '%" << desc
        << "%' LIMIT " << kFilesLimit;

  if (mysql_query(conn_, query.str().c_str())) return -1;

  res = mysql_store_result(conn_);
  if (!res) return -1;

  while ((row = mysql_fetch_row(res)) != nullptr) {
    FileResult fr;

    fr.id = std::stoi(row[0]);
    fr.size = std::stoull(row[1]);
    fr.hash = std::stoull(row[2]);
    fr.description = row[3];

    result->push_back(fr);
  }

  int count = mysql_num_rows(res);
  mysql_free_result(res);

  return count;
}

bool DataBase::check_file_id(int file_id, int user_id) {
  std::stringstream query;
  MYSQL_RES* res;
  bool found = false;

  query << "SELECT ID FROM Bindings WHERE User_ID = " << user_id
        << " AND File_ID = " << file_id;

  if (mysql_query(conn_, query.str().c_str())) return false;

  res = mysql_store_result(conn_);
  if (!res) return false;

  if (mysql_num_rows(res) == 1) {
    found = true;
  }

  mysql_free_result(res);
  return found;
}

int DataBase::new_message(std::string& sender_name, int receiver_id,
                          const std::string& text,
                          const std::string& attach_file_name, int status) {
  std::stringstream query;

  query << "INSERT INTO Messages (Sender, Receiver, Context, "
        << "Attached_file, Status) VALUES(";
  query << "'" << sender_name << "', ";
  query << "(SELECT User FROM Users WHERE ID = " << receiver_id << "), ";
  query << "'" << text << "', ";
  query << "'" << attach_file_name << "', ";
  query << status << ")";

  if (mysql_query(conn_, query.str().c_str())) return -1;

  return static_cast<int>(mysql_insert_id(conn_));
}

int DataBase::get_message_status(int mess_id) {
  std::stringstream query;
  MYSQL_RES* res;
  MYSQL_ROW row;
  int status = kStatusNone;

  query << "SELECT Status FROM Messages WHERE ID = " << mess_id;

  if (mysql_query(conn_, query.str().c_str())) return kStatusNone;

  res = mysql_store_result(conn_);
  if (!res) return kStatusNone;

  if (mysql_num_rows(res) == 1) {
    row = mysql_fetch_row(res);
    status = std::stoi(row[0]);
  }

  mysql_free_result(res);

  return status;
}

int DataBase::set_message_status(int mess_id) {
  std::stringstream query;

  query << "UPDATE Messages SET Status = " << kStatusDelivered
        << " WHERE ID = " << mess_id;

  return mysql_query(conn_, query.str().c_str());
}

int DataBase::get_history(const std::string& user, int role, int status,
                          std::vector<MessageResult>* result) {
  std::stringstream query;
  MYSQL_RES* res;
  MYSQL_ROW row;

  query << "SELECT ID, Sender, Receiver, Context, Attached_file, "
        << "Created_at, Status FROM Messages WHERE ";

  if (role == kRoleSender) {
    query << "Sender = '" << user << "'";
  } else if (role == kRoleReceiver) {
    query << "Receiver = '" << user << "'";
  } else {
    query << "(Sender = '" << user << "' OR Receiver = '" << user << "')";
  }

  if (status != kStatusAny) {
    query << " AND Status = " << status;
  }

  query << " LIMIT " << kHistoryLimit;

  if (mysql_query(conn_, query.str().c_str())) return -1;

  res = mysql_store_result(conn_);
  if (!res) return -1;

  while ((row = mysql_fetch_row(res)) != nullptr) {
    MessageResult mr;

    mr.id = std::stoi(row[0]);
    mr.sender = row[1];
    mr.receiver = row[2];
    mr.context = row[3];
    mr.attached_file = row[4];
    mr.date_time = row[5];
    mr.status = std::stoi(row[6]);

    result->push_back(mr);
  }

  int count = mysql_num_rows(res);
  mysql_free_result(res);
  return count;
}

int DataBase::new_log_record(const std::string& str) {
  std::stringstream query;

  query << "INSERT INTO Logs (Text) VALUES(";
  query << "'" << str << "')";

  int rc = mysql_query(conn_, query.str().c_str());

  if (rc) {
    write_log(str);
  }
  return rc;
}

int DataBase::is_shared_file_exists(uintmax_t size, uintmax_t crc32) {
  std::stringstream query;
  MYSQL_RES* res;
  int file_id = 0;

  query << "SELECT ID FROM Files WHERE File_size = " << size
        << " AND Hash_sum = " << crc32;

  if (mysql_query(conn_, query.str().c_str())) return -1;

  res = mysql_store_result(conn_);
  if (!res) return -1;

  if (mysql_num_rows(res) == 1) {
    MYSQL_ROW row = mysql_fetch_row(res);
    file_id = std::stoi(row[0]);
  }

  mysql_free_result(res);
  return file_id;
}

int DataBase::add_file_binding(int file_id, int user_id,
                               const std::string& local_file_name) {
  std::stringstream query;

  query << "INSERT INTO Bindings (User_ID, File_ID, File_name) VALUES(";
  query << user_id << ", ";
  query << file_id << ", ";
  query << "'" << local_file_name << "')";

  return mysql_query(conn_, query.str().c_str());
}

int DataBase::get_file_owners(int file_id, std::vector<Owner>* result) {
  std::stringstream query;
  MYSQL_RES* res;

  query << "SELECT User_ID, File_name FROM Bindings WHERE File_ID = "
        << file_id;

  if (mysql_query(conn_, query.str().c_str())) return -1;

  res = mysql_store_result(conn_);
  if (!res) return -1;

  int n = mysql_num_rows(res);

  for (int i = 0; i < n; i++) {
    MYSQL_ROW row = mysql_fetch_row(res);
    Owner br;

    br.user_id = std::stoi(row[0]);
    br.local_file_name = row[1];

    result->push_back(br);
  }

  mysql_free_result(res);
  return n;
}

int DataBase::update_file_counter(int file_id) {
  std::stringstream query;

  query << "UPDATE Files SET Counter = LAST_INSERT_ID(Counter + 1) "
        << "WHERE ID = " << file_id;

  if (mysql_query(conn_, query.str().c_str())) return -1;

  return static_cast<int>(mysql_insert_id(conn_));
}

uintmax_t DataBase::get_file_size(int file_id) {
  std::stringstream query;
  MYSQL_RES* res;
  uintmax_t f_size = 0;

  query << "SELECT File_size FROM Files WHERE ID = " << file_id;

  if (mysql_query(conn_, query.str().c_str())) return 0;

  res = mysql_store_result(conn_);
  if (!res) return 0;

  if (mysql_num_rows(res) == 1) {
    MYSQL_ROW row = mysql_fetch_row(res);
    f_size = std::stoull(row[0]);
  }

  mysql_free_result(res);
  return f_size;
}

bool DataBase::check_mess_id(int mess_id) {
  std::stringstream query;
  MYSQL_RES* res;
  bool found = false;

  query << "SELECT ID FROM Messages WHERE ID = " << mess_id;

  if (mysql_query(conn_, query.str().c_str())) return false;

  res = mysql_store_result(conn_);
  if (!res) return false;

  if (mysql_num_rows(res) == 1) {
    found = true;
  }

  mysql_free_result(res);
  return found;
}
