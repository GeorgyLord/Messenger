// Copyright 2024 BlueBird Team

#include "controller.h"  // NOLINT(build/include_subdir)

#include <glob.h>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#define CHECK_SESSION() \
  do { \
    std::map<int, Session*>::iterator it = online_users_.find(client_sd); \
    if (it == online_users_.end()) return kNeedForAccount; \
  } while (false)

int send_message(int sd, const char* buffer, size_t len);

Controller::Controller(DataBase* database) : db_(database) {}

std::vector<std::string> Controller::split(const std::string& str, char separ) {
  std::stringstream ss(str);
  std::string word;
  std::vector<std::string> result;

  while (std::getline(ss, word, separ)) {
    if (!word.empty()) {
      result.push_back(word);
    }
  }

  return result;
}

int64_t Controller::get_file_size(const std::string& file_name) {
  std::ifstream in_file(file_name, std::ios::binary);

  if (!in_file.is_open()) return 0;

  in_file.seekg(0, std::ios::end);
  return in_file.tellg();
}

int Controller::has_user_data(int client_sd) {
  std::map<int, Session*>::iterator it;

  it = online_users_.find(client_sd);
  if (it != online_users_.end()) {
    return it->second->has_data;
  }

  return -1;
}

std::string Controller::get_user_data(int client_sd) {
  std::map<int, Session*>::iterator it;

  it = online_users_.find(client_sd);
  if (it != online_users_.end()) {
    return it->second->data;
  }

  return "";
}

std::string Controller::handle_help() {
  std::string result = "214:\n\n";
  result += "register    <username> <password> <description>\n";
  result += "unreg\n";
  result += "login       <username> <password>\n";
  result += "exit\n";
  result += "find_user   <username>\n";
  result += "find_file   <description>\n";
  result += "status_user <userID>\n";
  result += "status_mess <messageID>\n";
  result += "file_share  <filename> <description> <filesize> <CRC32>\n";
  result += "file_del    <fileID>\n";
  result += "mess        <userID> <text>\n";
  result += "mess_file   <userID> <text> <filename> <filesize> <CRC32>\n";
  result += "history     <username>\n";
  result += "download    <fileID> <block>\n";
  return result;
}

std::string Controller::handle_command(char* command, int client_sd) {
  std::map<int, Session*>::iterator it;

  it = online_users_.find(client_sd);
  if (it != online_users_.end()) {
    it->second->has_data = -1;
    it->second->data.clear();
    it->second->mess_awaiting.clear();
  }

  std::string cmd(command);
  std::vector<std::string> splitted_cmd = split(cmd, kParamSeparator);

  if (splitted_cmd.empty()) {
    return kSyntaxError;
  }

  if (splitted_cmd[0] == kCmdRegister && splitted_cmd.size() >= 3) {
    return handle_new_account(splitted_cmd, client_sd);
  }

  if (splitted_cmd[0] == kCmdGoodbye) {
    return handle_del_account(client_sd);
  }

  if (splitted_cmd[0] == kCmdLogin && splitted_cmd.size() == 3) {
    return handle_login(splitted_cmd, client_sd);
  }

  if (splitted_cmd[0] == kCmdQuit) {
    return handle_exit(client_sd);
  }

  if (splitted_cmd[0] == kCmdFindUser && splitted_cmd.size() == 2) {
    return handle_find_user(splitted_cmd[1], client_sd);
  }

  if (splitted_cmd[0] == kCmdGetUserStatus && splitted_cmd.size() == 2) {
    return handle_status_user(splitted_cmd[1], client_sd);
  }

  if (splitted_cmd[0] == kCmdFindFile && splitted_cmd.size() == 2) {
    return handle_find_file(splitted_cmd[1], client_sd);
  }

  if (splitted_cmd[0] == kCmdGetHistory) {
    std::string user;
    if (splitted_cmd.size() > 1) user = splitted_cmd[1];
    return handle_mess_history(user, client_sd);
  }

  if (splitted_cmd[0] == kCmdSendMess && splitted_cmd.size() == 3) {
    return handle_mess(splitted_cmd, client_sd);
  }

  if (splitted_cmd[0] == kCmdGetMessStatus && splitted_cmd.size() == 2) {
    return handle_status_mess(splitted_cmd[1], client_sd);
  }

  if (splitted_cmd[0] == kCmdSendMessAndFile && splitted_cmd.size() == 5) {
    return handle_mess_file(splitted_cmd, client_sd);
  }

  if (splitted_cmd[0] == kCmdDownload && splitted_cmd.size() == 3) {
    return handle_download(splitted_cmd, client_sd);
  }

  if (splitted_cmd[0] == kHelpCommand) {
    return handle_help();
  }

  return kSyntaxError;
}

Session* Controller::create_session(int client_sd, int user_id,
                                    const std::string& user_name,
                                    const std::string& ipv4, int port) {
  Session* sess = new Session;

  if (sess == nullptr) return nullptr;

  sess->user_id = user_id;
  sess->user_name = user_name;
  sess->has_data = -1;
  sess->has_input_data = false;
  sess->ipv4_address = ipv4;
  sess->src_tcp_port = port;

  return sess;
}

void Controller::remove_session(int client_sd) {
  std::map<int, Session*>::iterator it;

  it = online_users_.find(client_sd);
  if (it != online_users_.end()) {
    db_->new_log_record("User \"" + it->second->user_name + "\" logged out");
    delete it->second;
    online_users_.erase(client_sd);
  }
}

std::string Controller::handle_new_account(
    const std::vector<std::string>& args, int client_sd) {
  if (db_->new_account(args[1], args[2],
                       args.size() > 3 ? args[3] : std::string())) {
    return kInternalServerError;
  }

  db_->new_log_record("A new account named \"" + args[1] +
                      "\" has been created");

  return kAccountCreated;
}

std::string Controller::handle_del_account(int client_sd) {
  CHECK_SESSION();

  if (db_->del_account(online_users_[client_sd]->user_name)) {
    return kInternalServerError;
  }

  db_->new_log_record("User \"" + online_users_[client_sd]->user_name +
                      "\" deleted his account");

  remove_session(client_sd);
  return kAccountDeleted;
}

std::string Controller::handle_login(const std::vector<std::string>& args,
                                     int client_sd) {
  std::map<int, Session*>::iterator it;

  it = online_users_.find(client_sd);
  if (it != online_users_.end()) {
    remove_session(client_sd);
  }

  std::string name = args[1];
  std::string pass = args[2];
  int u_id = db_->user_auth(name, pass);

  if (u_id <= 0) {
    return kInvalidUsernameOrPassword;
  }

  struct sockaddr_in addr;
  socklen_t addr_len = sizeof(addr);
  std::string ip4;
  int port = 0;

  if (getpeername(client_sd, reinterpret_cast<struct sockaddr*>(&addr),
                  &addr_len) == 0) {
    ip4 = std::string(inet_ntoa(addr.sin_addr));
    port = ntohs(addr.sin_port);
  }

  Session* sess = create_session(client_sd, u_id, args[1], ip4, port);
  if (sess == nullptr) {
    return kInternalServerError;
  }

  online_users_.insert(std::pair<int, Session*>(client_sd, sess));
  db_->new_log_record("User \"" + args[1] + "\" logged in");

  db_->get_history(args[1], kRoleReceiver, kStatusAwaiting,
                   &(sess->mess_awaiting));

  return std::string(kSuccessfulLogin) + std::to_string(u_id) + " logged in";
}

std::string Controller::handle_exit(int client_sd) {
  CHECK_SESSION();
  remove_session(client_sd);
  return kSuccessfulQuit;
}

std::string Controller::handle_find_user(const std::string& user_name,
                                         int client_sd) {
  CHECK_SESSION();

  std::vector<UserResult> results;

  int found = db_->find_user(user_name, &results);

  if (found <= 0) {
    return "404: Page not found";
  }

  std::string response = std::string(kSuccessfulFindUser) +
                         std::to_string(found) + " users:\n";

  for (const auto& f : results) {
    response += std::to_string(f.id);
    response += kParamSeparator;
    response += f.name;
    response += kParamSeparator;
    response += f.description;
    response += '\n';
  }

  return response;
}

std::string Controller::handle_status_user(const std::string& user_id,
                                           int client_sd) {
  CHECK_SESSION();

  if (db_->check_user_id(user_id) == false) {
    return kInvalidUserId;
  }

  for (const auto& pair : online_users_) {
    if (pair.second->user_id == std::stoi(user_id)) {
      return "200: online userID=" + user_id;
    }
  }

  return "200: offline userID=" + user_id;
}

std::string Controller::handle_find_file(const std::string& desc,
                                         int client_sd) {
  CHECK_SESSION();

  std::vector<FileResult> results;

  int found = db_->find_shared_file(desc, &results);

  if (found <= 0) {
    return "404: Page not found";
  }

  std::string response = std::string(kSuccessfulFindFiles) +
                         std::to_string(found) + " files:\n";

  for (const auto& f : results) {
    response += std::to_string(f.id);
    response += kParamSeparator;
    response += f.description;
    response += kParamSeparator;
    response += std::to_string(f.size);
    response += kParamSeparator;
    response += std::to_string(f.hash);
    response += '\n';
  }

  return response;
}

std::string Controller::handle_mess_history(const std::string& user,
                                            int client_sd) {
  CHECK_SESSION();

  std::vector<MessageResult> results;
  int found = db_->get_history(online_users_[client_sd]->user_name,
                               kRoleAny, kStatusAny, &results);

  if (found <= 0) {
    return "404: Page not found";
  }

  std::string response = kSuccessfulMessFind;
  int count = 0;

  for (const auto& f : results) {
    bool dir;
    std::string partner;

    if (f.sender == online_users_[client_sd]->user_name) {
      dir = true;
      partner = f.receiver;
    } else {
      dir = false;
      partner = f.sender;
    }

    if (!user.empty() && partner != user) continue;

    response += std::to_string(f.id);
    response += kParamSeparator;
    response += f.date_time;
    response += kParamSeparator;
    response += (dir ? "Output" : "Input");
    response += kParamSeparator;
    response += partner;
    response += kParamSeparator;
    response += f.context;
    response += kParamSeparator;
    response += f.attached_file;
    response += kParamSeparator;
    response += (f.status ? "Delivered" : "Awaiting");
    response += '\n';

    count++;
  }

  if (count == 0) {
    return "404: Page not found";
  }

  return response;
}

std::string Controller::handle_mess(const std::vector<std::string>& args,
                                    int client_sd) {
  CHECK_SESSION();

  int receiver_sd = -1;
  std::string username = online_users_[client_sd]->user_name;
  int status = kStatusNone;
  int mess_id;
  std::string response;

  if (!db_->check_user_id(args[1])) return kInvalidUserId;

  if (online_users_[client_sd]->user_id == std::stoi(args[1])) {
    return kInvalidUserId;
  }

  for (const auto& pair : online_users_) {
    if (pair.second->user_id == std::stoi(args[1])) {
      receiver_sd = pair.first;
      break;
    }
  }

  if (receiver_sd != -1) {
    status = kStatusDelivered;
    response = kMessageDelivered;
  } else {
    status = kStatusAwaiting;
    response = kMessageAwaiting;
  }

  mess_id = db_->new_message(username, std::stoi(args[1]), args[2],
                             std::string(), status);

  if (receiver_sd != -1) {
    std::string new_text = std::string(kCmdRecvMess) + kParamSeparator +
                           std::to_string(mess_id) + kParamSeparator +
                           username + kParamSeparator +
                           std::to_string(online_users_[client_sd]->user_id) +
                           kParamSeparator + args[2];

    int res = send_message(receiver_sd, new_text.c_str(),
                           new_text.size() + 1);

    if (res == -1) return kInternalServerError;
  }

  return response + std::to_string(mess_id);
}

std::string Controller::handle_status_mess(const std::string& mess_id,
                                           int client_sd) {
  CHECK_SESSION();

  int status = db_->get_message_status(std::stoi(mess_id));

  if (status == kStatusNone) {
    return kInvalidMessId;
  }

  if (status == kStatusAwaiting) {
    return std::string(kMessageAwaiting) + mess_id;
  }

  return std::string(kMessageDelivered) + mess_id;
}

void Controller::change_mess_status(int mess_id) {
  db_->set_message_status(mess_id);
  delete_tmp_file(mess_id);
}

int Controller::get_awaiting_message(int client_sd, std::string* cmd,
                                     std::string* data) {
  MessageResult mesr;
  std::map<int, Session*>::iterator it;

  it = online_users_.find(client_sd);
  if (it == online_users_.end()) return 0;

  if (it->second->mess_awaiting.empty()) return 0;

  mesr = it->second->mess_awaiting[0];
  int user_id;
  data->clear();

  user_id = db_->get_user_id(mesr.sender);

  *cmd = (mesr.attached_file.empty() ? kCmdRecvMess : kCmdRecvMessAndFile);
  *cmd += kParamSeparator;
  *cmd += std::to_string(mesr.id);
  *cmd += kParamSeparator;
  *cmd += mesr.sender;
  *cmd += kParamSeparator;
  *cmd += std::to_string(user_id);
  *cmd += kParamSeparator;
  *cmd += mesr.context;

  if (!mesr.attached_file.empty()) {
    std::string f_name = std::string(kTempDirName) + "/";

    f_name += std::to_string(mesr.id);
    f_name += "_";
    f_name += mesr.attached_file;

    int64_t len = get_file_size(f_name);
    if (len > 0) {
      *cmd += kParamSeparator;
      *cmd += mesr.attached_file;
      *cmd += kParamSeparator;
      *cmd += std::to_string(len);

      std::ifstream ifs(f_name, std::ios::binary);

      if (ifs.is_open()) {
        data->assign(std::istreambuf_iterator<char>(ifs), {});
      } else {
        *cmd = kCmdRecvMess;
        *cmd += kParamSeparator;
        *cmd += std::to_string(mesr.id);
        *cmd += kParamSeparator;
        *cmd += mesr.sender;
        *cmd += kParamSeparator;
        *cmd += std::to_string(user_id);
        *cmd += kParamSeparator;
        *cmd += mesr.context;
      }
    } else {
      *cmd = kCmdRecvMess;
      *cmd += kParamSeparator;
      *cmd += std::to_string(mesr.id);
      *cmd += kParamSeparator;
      *cmd += mesr.sender;
      *cmd += kParamSeparator;
      *cmd += std::to_string(user_id);
      *cmd += kParamSeparator;
      *cmd += mesr.context;
    }
  }

  it->second->mess_awaiting.erase(it->second->mess_awaiting.begin());

  return mesr.id;
}

std::string Controller::get_user_address(int sd) {
  std::map<int, Session*>::iterator it;

  it = online_users_.find(sd);

  if (it != online_users_.end()) {
    return it->second->ipv4_address;
  }

  return "NOT FOUND";
}

void Controller::set_input_data(int sd, const std::string& data) {
  for (auto& pair : online_users_) {
    if (pair.first == sd) {
      if (!pair.second->has_input_data) {
        pair.second->input_data = data;
        pair.second->has_input_data = true;
        break;
      }

      pair.second->input_data += data;
      break;
    }
  }
}

int Controller::delete_tmp_file(int id) {
  std::string pattern = std::string(kTempDirName) + "/";
  glob_t glob_result;

  pattern += std::to_string(id);
  pattern += "_*";

  int rc = glob(pattern.c_str(), GLOB_NOSORT | GLOB_TILDE, nullptr,
                &glob_result);
  if (rc == 0) {
    for (size_t i = 0; i < glob_result.gl_pathc; i++) {
      std::string file_path(glob_result.gl_pathv[i]);

      int rc2 = remove(file_path.c_str());
      if (rc2) rc = rc2;
    }
  }

  globfree(&glob_result);
  return rc;
}

std::string Controller::handle_mess_file(const std::vector<std::string>& args,
                                         int client_sd) {
  CHECK_SESSION();

  int receiver_sd = -1;
  std::string username = online_users_[client_sd]->user_name;
  int status = kStatusNone;
  int mess_id;
  std::string response;

  if (!db_->check_user_id(args[1])) return kInvalidUserId;

  if (online_users_[client_sd]->user_id == std::stoi(args[1])) {
    return kInvalidUserId;
  }

  if (!online_users_[client_sd]->has_input_data) {
    return std::string(kFileUnavailable) + " 1";
  }

  if (args[4] != std::to_string(
      online_users_[client_sd]->input_data.size())) {
    return std::string(kFileUnavailable) + " 2";
  }

  for (const auto& pair : online_users_) {
    if (pair.second->user_id == std::stoi(args[1])) {
      receiver_sd = pair.first;
      break;
    }
  }

  if (receiver_sd != -1) {
    online_users_[client_sd]->has_data = receiver_sd;
    online_users_[client_sd]->data = online_users_[client_sd]->input_data;
    response = kMessageDelivered;
  } else {
    response = kMessageAwaiting;
  }

  mess_id = db_->new_message(username, std::stoi(args[1]), args[2], args[3],
                             kStatusAwaiting);

  std::string file_name = "/" + std::to_string(mess_id) + "_" + args[3];

  std::ofstream ofs(std::string(kTempDirName) + file_name, std::ios::binary);

  ofs << online_users_[client_sd]->input_data;

  ofs.close();

  if (receiver_sd != -1) {
    std::string cmd;

    cmd = kCmdRecvMessAndFile;
    cmd += kParamSeparator;
    cmd += std::to_string(mess_id);
    cmd += kParamSeparator;
    cmd += online_users_[client_sd]->user_name;
    cmd += kParamSeparator;
    cmd += std::to_string(online_users_[client_sd]->user_id);
    cmd += kParamSeparator;
    cmd += args[2];
    cmd += kParamSeparator;
    cmd += args[3];
    cmd += kParamSeparator;
    cmd += args[4];

    send_message(receiver_sd, cmd.c_str(), cmd.size() + 1);
  }

  online_users_[client_sd]->input_data.clear();
  online_users_[client_sd]->has_input_data = false;

  return response + std::to_string(mess_id);
}

std::string Controller::handle_download(const std::vector<std::string>& args,
                                        int client_sd) {
  CHECK_SESSION();

  uintmax_t file_size = db_->get_file_size(std::atoi(args[1].c_str()));

  if (std::atoi(args[2].c_str()) * kPacketSizeData * 10 >= file_size) {
    return kInvalidBlockNumber;
  }

  std::vector<Owner> owners;
  int owners_count = db_->get_file_owners(std::atoi(args[1].c_str()), &owners);

  if (owners_count == 0) return kFileUnavailable;

  int value;

  for (size_t i = 0; i < owners.size(); i++) {
    if (owners[i].user_id == online_users_[client_sd]->user_id) continue;

    for (const auto& pair : online_users_) {
      if (pair.second->user_id == owners[i].user_id) {
        std::string cmd;

        cmd = kCmdUpload;
        cmd += kParamSeparator;
        cmd += std::to_string(online_users_[client_sd]->user_id);
        cmd += kParamSeparator;
        cmd += args[1];
        cmd += kParamSeparator;
        cmd += owners[i].local_file_name;
        cmd += kParamSeparator;
        cmd += args[2];

        value = send_message(pair.first, cmd.c_str(), cmd.size() + 1);

        if (!value) return std::string(kDownloadAwaiting) + args[1];

        break;
      }
    }
  }

  return kFileUnavailable;
}
