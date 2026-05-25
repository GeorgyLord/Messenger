// Copyright 2024 BlueBird Team

#pragma once

#include <arpa/inet.h>
#include <dirent.h>
#include <glob.h>
#include <sys/stat.h>
#include <unistd.h>

#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "data_base.h"      // NOLINT(build/include_subdir)
#include "old_logger.h"     // NOLINT(build/include_subdir)

// Constants
const char kParamSeparator = '\t';
const char kTempDirName[] = "/home/site2/app/TEMP";
const size_t kPacketSizeData = 1024 * 1024;

// Command strings
constexpr char kCmdRegister[] = "register";
constexpr char kCmdGoodbye[] = "unreg";
constexpr char kCmdLogin[] = "login";
constexpr char kCmdQuit[] = "exit";
constexpr char kCmdFindUser[] = "find_user";
constexpr char kCmdFindFile[] = "find_file";
constexpr char kCmdGetUserStatus[] = "status_user";
constexpr char kCmdGetMessStatus[] = "status_mess";
constexpr char kCmdFileShare[] = "file_share";
constexpr char kCmdFileDel[] = "file_del";
constexpr char kCmdSendMess[] = "mess";
constexpr char kCmdSendMessAndFile[] = "mess_file";
constexpr char kCmdGetHistory[] = "history";
constexpr char kCmdDownload[] = "download";
constexpr char kCmdRecvMess[] = "MESS";
constexpr char kCmdRecvMessAndFile[] = "MESS_FILE";
constexpr char kCmdUpload[] = "UPLOAD";
constexpr char kHelpCommand[] = "help";

// Response strings
constexpr char kRespSuccessful[] = "200: ";
constexpr char kAccountCreated[] = "201: Created\n";
constexpr char kAccountDeleted[] = "204: No content\n";
constexpr char kSuccessfulQuit[] = "221: Successful exit\n";
constexpr char kListTransferDone[] = "226: List transfer done\n";
constexpr char kSuccessfulDownload[] = "226: Successful download\n";
constexpr char kSuccessfulLogin[] = "230: userID=";
constexpr char kSuccessfulFindUser[] = "226: Found ";
constexpr char kSuccessfulFindFiles[] = "227: Found ";
constexpr char kSuccessfulMessFind[] =
    "228: List of messages has been received\n";
constexpr char kMessageDelivered[] = "202: delivered messID=";
constexpr char kMessageAwaiting[] = "301: awaiting messID=";
constexpr char kDownloadAwaiting[] = "302: awaiting fileID=";
constexpr char kNeedForAccount[] = "332: Need account for login\n";
constexpr char kInvalidUsername[] = "430: Invalid username\n";
constexpr char kInvalidUsernameOrPassword[] =
    "430: Invalid username or password\n";
constexpr char kInvalidUserId[] = "430: Invalid user ID\n";
constexpr char kInvalidMessId[] = "430: Invalid mess ID\n";
constexpr char kInternalServerError[] = "500: Internal error\n";
constexpr char kSyntaxError[] =
    "501: Syntax error in parameters or arguments\n";
constexpr char kFileUnavailable[] = "550: File unavailable\n";
constexpr char kInvalidBlockNumber[] = "430: Invalid block number\n";

#define CHECK_SESSION() \
  do { \
    std::map<int, Session*>::iterator it = online_users_.find(client_sd); \
    if (it == online_users_.end()) return kNeedForAccount; \
  } while (false)


struct Session {
  int user_id;
  std::string user_name;
  std::string data;
  int has_data;
  bool has_input_data;
  std::string input_data;
  std::vector<MessageResult> mess_awaiting;
  std::string ipv4_address;
  int src_tcp_port;
};

class Controller {
 public:
  explicit Controller(DataBase* database);
  Controller() = default;

  void remove_session(int client_sd);
  std::string handle_command(char* command, int client_sd);
  int has_user_data(int client_sd);
  std::string get_user_data(int client_sd);
  std::string get_user_address(int sd);
  void change_mess_status(int mess_id);
  int get_awaiting_message(int sd, std::string* cmd, std::string* data);
  void set_input_data(int sd, const std::string& data);
  int delete_tmp_file(int id);
  std::string handle_download(const std::vector<std::string>& args,
                              int client_sd);

 private:
  std::string default_directory_;
  std::map<int, Session*> online_users_;
  DataBase* db_;

  std::vector<std::string> split(const std::string& str, char separ);

  std::string handle_new_account(const std::vector<std::string>& args,
                                 int client_sd);
  std::string handle_del_account(int client_sd);
  std::string handle_login(const std::vector<std::string>& args,
                           int client_sd);
  std::string handle_exit(int client_sd);
  std::string handle_find_user(const std::string& user_name, int client_sd);
  std::string handle_status_user(const std::string& user_id, int client_sd);
  std::string handle_find_file(const std::string& desc, int client_sd);
  std::string handle_mess_history(const std::string& user, int client_sd);
  std::string handle_mess(const std::vector<std::string>& args, int client_sd);
  std::string handle_status_mess(const std::string& mess_id, int client_sd);
  std::string handle_mess_file(const std::vector<std::string>& args,
                               int client_sd);
  std::string handle_help();

  int64_t Controller::get_file_size(const std::string& file_name) {
  std::ifstream in_file(file_name, std::ios::binary);

  if (!in_file.is_open()) return 0;

  in_file.seekg(0, std::ios::end);
  return in_file.tellg();
}
  Session* create_session(int client_sd, int user_id,
                          const std::string& user_name,
                          const std::string& ipv4, int port);
};
