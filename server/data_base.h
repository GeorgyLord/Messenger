// Copyright 2024 BlueBird Team

#pragma once

#include <mysql/mysql.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>

#include "old_logger.h"  // NOLINT(build/include_subdir)

const char kDbName[] = "messenger_db";
const char kUsersLimit[] = "10";
const char kFilesLimit[] = "10";
const char kHistoryLimit[] = "100";

// Message status constants
const int kStatusNone = -1;
const int kStatusAwaiting = 0;
const int kStatusDelivered = 1;
const int kStatusAny = 2;

// Role constants
const int kRoleSender = 0;
const int kRoleReceiver = 1;
const int kRoleAny = 2;

struct FileResult {
  int id;
  uintmax_t size;
  uintmax_t hash;
  std::string description;
};

struct UserResult {
  int id;
  std::string name;
  std::string description;
};

struct MessageResult {
  int id;
  std::string sender;
  std::string receiver;
  std::string context;
  std::string attached_file;
  std::string date_time;
  int status;
};

struct Owner {
  int user_id;
  std::string local_file_name;
};

class DataBase {
 public:
  DataBase();
  ~DataBase();

  bool is_connected() const { return conn_ != nullptr; }

  int new_account(const std::string& name, const std::string& pass,
                  const std::string& desc);
  int del_account(const std::string& name);
  int user_auth(std::string& name, std::string& pass);

  int find_user(const std::string& name, std::vector<UserResult>* result);
  int get_user_id(const std::string& name);
  bool check_user_id(const std::string& id);

  int new_shared_file(const std::string& desc, const std::string& name,
                      uintmax_t size, uintmax_t crc32, int user_id);
  int del_shared_file(int file_id, int user_id);
  int find_shared_file(const std::string& desc,
                       std::vector<FileResult>* result);
  bool check_file_id(int file_id, int user_id);

  int new_message(std::string& sender_name, int receiver_id,
                  const std::string& text,
                  const std::string& attach_file_name, int status);
  int get_message_status(int mess_id);
  int set_message_status(int mess_id);
  int get_history(const std::string& user, int role, int status,
                  std::vector<MessageResult>* result);
  bool check_mess_id(int mess_id);

  int new_log_record(const std::string& str);

  int get_file_owners(int file_id, std::vector<Owner>* result);
  int update_file_counter(int file_id);
  uintmax_t get_file_size(int file_id);

 private:
  MYSQL* conn_;

  int is_shared_file_exists(uintmax_t size, uintmax_t crc32);
  int add_file_binding(int file_id, int user_id,
                       const std::string& local_file_name);
};
