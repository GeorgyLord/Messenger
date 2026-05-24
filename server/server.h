// Copyright 2024 BlueBird Team

#pragma once

#include <arpa/inet.h>
#include <sys/stat.h>
#include <map>
#include <vector>

#include "controller.h"  // NOLINT(build/include_subdir)

// Constants
const int kDefaultTcpPort = 8002;
const size_t kPacketSize = 4096;               // Buffer size
const size_t kPacketSizeData = 1024 * 1024;    // Buffer size for file transfers

const char kPromptStr[] = "Welcome to Messenger. NetID = ";

class Server {
 public:
  Server(int port, DataBase* database);
  ~Server();

  void create_tmp_dir(const char* dir_name);
  void run();

 private:
  int command_channel_port_;
  int data_channel_port_;

  int command_socket_;
  int data_socket_;

  std::vector<int> clients_;
  std::map<int, int> clients_command_data_;

  Controller controller_;

  void create_sockets();
  void bind_sockets();
  void make_sockets_listen();
  void set_sockets(int* max_socket_descriptor, fd_set* readfds);
  void accept_connections();
  void handle_clients_requests(fd_set* readfds);
  void send_and_receive_data(char* buffer, int sd);
};
