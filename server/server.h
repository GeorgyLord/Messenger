// Copyright 2024 BlueBird Team

#pragma once

#include <arpa/inet.h>
#include <sys/stat.h>
#include <map>
#include <vector>

#include "controller.h"  // NOLINT(build/include_subdir)

// Constants
const int kDefaultTcpPort = 8002;
const size_t kPacketSize = 4096;
const size_t kPacketSizeData = 1024 * 1024;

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

  int is_socket_;
  std::vector<int> clients_;
  std::map<int, int> clients_command_data_;

  Controller controller_;

  void create_sockets();
  void bind_sockets();
  void make_sockets_listen();
  void set_sockets(int* max_socket_descriptor, fd_set* readfds);
  void accept_connections_from_data();
  void accept_connections_from_command();
  void handle_clients_requests(fd_set* readfds);
  void send_and_receive_data(char* buffer, int sd);
};

// Constructor implementation inline
inline Server::Server(int port, DataBase* database)
    : command_channel_port_(port),
      data_channel_port_(port + 1),
      command_socket_(0),
      data_socket_(0),
      is_socket_(-1),
      controller_(Controller(database)) {}

inline Server::~Server() {
  if (command_socket_ > 0) close(command_socket_);
  if (data_socket_ > 0) close(data_socket_);
}
