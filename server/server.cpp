// Copyright 2024 BlueBird Team

#include "server.h"  // NOLINT(build/include_subdir)

#include <cstring>
#include <iostream>
#include <string>
#include <utility>

std::string get_IPv4_client_address(int sd) {
  struct sockaddr_in address;
  int addrlen = sizeof(address);

  getpeername(sd, reinterpret_cast<struct sockaddr*>(&address),
              reinterpret_cast<socklen_t*>(&addrlen));

  return std::string(inet_ntoa(address.sin_addr));
}

int get_TCP_client_port(int sd) {
  struct sockaddr_in address;
  int addrlen = sizeof(address);

  getpeername(sd, reinterpret_cast<struct sockaddr*>(&address),
              reinterpret_cast<socklen_t*>(&addrlen));

  return static_cast<int>(ntohs(address.sin_port));
}

int send_message(int sd, const char* buffer, size_t len) {
  while (len > 0) {
    int sent = send(sd, buffer, len, 0);
    if (sent == -1) {
      if (errno == EINTR) continue;
      std::cout << errno << " " << strerror(errno) << std::endl;
      return -1;  // Error
    }

    buffer += sent;
    len -= sent;
  }

  return 0;  // OK
}

void Server::create_tmp_dir(const char* dir_name) {
  if (mkdir(dir_name, 0777) == -1 && errno != EEXIST) {
    std::cout << "Failed to create directory for temporary files!"
              << std::endl;
    exit(EXIT_FAILURE);
  }
}

void Server::bind_sockets() {
  struct sockaddr_in command_address, data_address;

  command_address.sin_family = AF_INET;
  command_address.sin_addr.s_addr = INADDR_ANY;
  command_address.sin_port = htons(command_channel_port_);

  if (bind(command_socket_,
           reinterpret_cast<struct sockaddr*>(&command_address),
           sizeof(command_address)) < 0) {
    std::cout << "Binding command socket failed!" << " "
              << strerror(errno) << std::endl;
    exit(EXIT_FAILURE);
  }

  data_address.sin_family = AF_INET;
  data_address.sin_addr.s_addr = INADDR_ANY;
  data_address.sin_port = htons(data_channel_port_);

  if (bind(data_socket_,
           reinterpret_cast<struct sockaddr*>(&data_address),
           sizeof(data_address)) < 0) {
    std::cout << "Binding data socket failed!" << " "
              << strerror(errno) << std::endl;
    exit(EXIT_FAILURE);
  }

  std::cout << "Sockets_were_bind" << std::endl;
}

void Server::make_sockets_listen() {
  if (listen(command_socket_, 3) < 0) {
    std::cout << "Listening command socket failed!" << std::endl;
    exit(EXIT_FAILURE);
  }

  if (listen(data_socket_, 3) < 0) {
    std::cout << "Listening data socket failed!" << std::endl;
    exit(EXIT_FAILURE);
  }

  std::cout << "Sockets_were_listen" << std::endl;
}

void Server::create_sockets() {
  int opt = 1;

  command_socket_ = socket(AF_INET, SOCK_STREAM, 0);
  if (command_socket_ < 0) {
    std::cout << "Command socket creation failed!" << std::endl;
    exit(EXIT_FAILURE);
  }

  data_socket_ = socket(AF_INET, SOCK_STREAM, 0);
  if (data_socket_ < 0) {
    std::cout << "Data socket creation failed!" << std::endl;
    exit(EXIT_FAILURE);
  }

  if (setsockopt(command_socket_, SOL_SOCKET, SO_REUSEADDR,
                 reinterpret_cast<char*>(&opt), sizeof(opt)) < 0) {
    std::cout << "Setsockopt command socket error!" << std::endl;
    exit(EXIT_FAILURE);
  }

  if (setsockopt(data_socket_, SOL_SOCKET, SO_REUSEADDR,
                 reinterpret_cast<char*>(&opt), sizeof(opt)) < 0) {
    std::cout << "Setsockopt data socket error!" << std::endl;
    exit(EXIT_FAILURE);
  }

  std::cout << "Sockets_were_created" << std::endl;
  bind_sockets();
  make_sockets_listen();
}

void Server::set_sockets(int& max_socket_descriptor, fd_set& readfds) {
  std::cout << "Stating_setting_sockets" << std::endl;
  FD_ZERO(&readfds);

  FD_SET(command_socket_, &readfds);
  FD_SET(data_socket_, &readfds);

  max_socket_descriptor = command_socket_ > data_socket_ ?
                          command_socket_ : data_socket_;

  std::cout << "FOR_CICLE" << std::endl;
  for (size_t i = 0; i < clients_.size(); i++) {
    int sd = clients_[i];

    if (sd >= 0) {
      FD_SET(sd, &readfds);
      FD_SET(clients_command_data_[sd], &readfds);

      if (sd > max_socket_descriptor) {
        max_socket_descriptor = sd;
      }

      if (clients_command_data_[sd] > max_socket_descriptor) {
        max_socket_descriptor = clients_command_data_[sd];
      }
    }
  }

  std::cout << "Ending_setting_sockets" << std::endl;
}

void Server::accept_connections_from_command() {
  struct sockaddr_in address_command;
  int addrlen_command = sizeof(address_command);

  int new_socket_command = accept(command_socket_,
      reinterpret_cast<struct sockaddr*>(&address_command),
      reinterpret_cast<socklen_t*>(&addrlen_command));
  if (new_socket_command < 0) {
    std::cout << "Accept error for command socket!" << std::endl;
    return;
  }

  std::cout << std::endl
            << "New connection for command socket, socket fd is "
            << new_socket_command
            << ", IPv4 = " << inet_ntoa(address_command.sin_addr)
            << " port " << ntohs(address_command.sin_port) << std::endl;

  std::string prompt(kPromptStr);
  prompt += std::to_string(new_socket_command);

  if (send_message(new_socket_command, prompt.c_str(),
                   prompt.size() + 1)) {
    std::cout << "Send failed!" << std::endl;
    close(new_socket_command);
    return;
  }

  if (is_socket_ != -1) {
    close(is_socket_);
  }

  is_socket_ = new_socket_command;
}

void Server::accept_connections_from_data() {
  if (is_socket_ == -1) return;

  struct sockaddr_in address_data;
  int addrlen_data = sizeof(address_data);

  int new_socket_data = accept(data_socket_,
      reinterpret_cast<struct sockaddr*>(&address_data),
      reinterpret_cast<socklen_t*>(&addrlen_data));
  if (new_socket_data < 0) {
    std::cout << "Accept error for data socket!" << std::endl;
    close(is_socket_);
    is_socket_ = -1;
    return;
  }

  std::cout << "New connection for data socket, socket fd is "
            << new_socket_data
            << ", IPv4 = " << inet_ntoa(address_data.sin_addr)
            << " port " << ntohs(address_data.sin_port) << std::endl;

  bool is_set = false;

  for (size_t i = 0; i < clients_.size(); i++) {
    if (clients_[i] < 0) {
      clients_[i] = is_socket_;
      is_set = true;
      break;
    }
  }

  if (!is_set) {
    clients_.push_back(is_socket_);
  }

  clients_command_data_.insert(
      std::make_pair(is_socket_, new_socket_data));
  is_socket_ = -1;
}

void Server::handle_clients_requests(fd_set& readfds) {
  std::cout << "Starting_handle_request" << std::endl;
  for (size_t i = 0; i < clients_.size(); i++) {
    int sd = clients_[i];
    if (sd < 0) continue;

    std::cout << "ZERO SOCKETS: " << std::to_string(sd) << " "
              << std::to_string(clients_command_data_[sd]) << std::endl;

    if (FD_ISSET(clients_command_data_[sd], &readfds)) {
      char* data_buffer = new char[kPacketSizeData];

      int valread = read(clients_command_data_[sd], data_buffer,
                         kPacketSizeData);
      if (valread > 0) {
        std::string data;
        data.append(data_buffer, static_cast<size_t>(valread));
        controller_.set_input_data(sd, data);
      }

      delete[] data_buffer;
    }

    if (FD_ISSET(sd, &readfds)) {
      char buffer[kPacketSize + 1];

      int valread = read(sd, buffer, kPacketSize);
      if (valread <= 0) {
        std::cout << "User disconnected, IP = "
                  << controller_.get_user_address(sd) << std::endl;

        controller_.remove_session(sd);

        close(sd);
        close(clients_command_data_[sd]);

        clients_[i] = -1;
        clients_command_data_.erase(sd);
        continue;
      }
      buffer[valread] = '\0';
      send_and_receive_data(buffer, sd);
    }
  }
}

void Server::send_and_receive_data(char* buffer, int sd) {
  std::cout << "FIRST SOCKETS: " << std::to_string(sd) << " "
            << std::to_string(clients_command_data_[sd]) << std::endl;

  std::string response = controller_.handle_command(buffer, sd);

  if (fork() == 0) {
    if (!response.empty()) {
      send_message(sd, response.c_str(), response.size() + 1);
    }

    int mess_id;
    int cmd_sock = controller_.has_user_data(sd);
    if (cmd_sock >= 0) {
      int data_sock = clients_command_data_[cmd_sock];
      std::string data_str(controller_.get_user_data(sd));
      size_t i = 0;
      size_t len = data_str.size();

      while (len > 0) {
        size_t n = (len > kPacketSizeData ? kPacketSizeData : len);

        if (send_message(data_sock, data_str.c_str() + i, n)) {
          break;
        }

        i += n;
        len -= n;
        usleep(1000);
      }

      if (len == 0 &&
          response.substr(0, sizeof(kMessageDelivered) - 1) ==
              kMessageDelivered) {
        mess_id = std::stoi(
            response.substr(sizeof(kMessageDelivered) - 1));
        controller_.change_mess_status(mess_id);
      }
    }

    usleep(100000);

    std::string cmd, data;

    mess_id = controller_.get_awaiting_message(sd, cmd, data);
    std::cout << "SOCKETS: " << std::to_string(sd) << " "
              << std::to_string(clients_command_data_[sd]) << std::endl;

    std::cout << "MESS_ID" << std::to_string(mess_id) << std::endl;
    while (mess_id > 0) {
      if (send_message(sd, cmd.c_str(), cmd.size() + 1)) {
        std::cout << "This moment" << std::endl;
        break;
      }

      if (data.empty()) {
        controller_.change_mess_status(mess_id);
      } else {
        int data_sock = clients_command_data_[sd];
        size_t i = 0;
        size_t len = data.size();

        while (len > 0) {
          size_t n = (len > kPacketSizeData ? kPacketSizeData : len);
          std::cout << std::to_string(n) << std::endl;

          if (send_message(data_sock, data.c_str() + i, n)) {
            std::cout << "Tis" << std::endl;
            break;
          }

          i += n;
          len -= n;
          usleep(1000);
        }

        std::cout << std::to_string(len) << std::endl;

        if (len == 0) {
          controller_.change_mess_status(mess_id);
        } else {
          break;
        }
      }

      usleep(100000);
      mess_id = controller_.get_awaiting_message(sd, cmd, data);
    }

    exit(EXIT_SUCCESS);
  }
}

void Server::run() {
  std::cout << "Running server" << std::endl;
  create_sockets();

  fd_set readfds;
  int max_socket_descriptor;
  int activity;

  std::cout << "Prepairing_for_while" << std::endl;
  while (true) {
    std::cout << "IM_IN_WHILE" << std::endl;
    set_sockets(max_socket_descriptor, readfds);

    std::cout << "Listen_activity" << std::endl;
    activity = select(max_socket_descriptor + 1, &readfds,
                      nullptr, nullptr, nullptr);

    std::cout << "End_of_listen" << std::endl;
    if (activity < 0) {
      if (errno == EINTR) continue;
      std::cout << "Select error!" << std::endl;
      exit(EXIT_FAILURE);
    }

    if (FD_ISSET(command_socket_, &readfds)) {
      std::cout << "Starting_accept_command" << std::endl;
      accept_connections_from_command();
    }

    if (FD_ISSET(data_socket_, &readfds)) {
      std::cout << "Starting_accept_data" << std::endl;
      accept_connections_from_data();
    }

    handle_clients_requests(readfds);
    std::cout << "NEW_SECLE" << std::endl;
  }
}
