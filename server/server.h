#pragma once

#include <arpa/inet.h>
#include "controller.h"

#define DEFAULT_TCP_PORT 8000
#define PACKET_SIZE      2048

#define PROMPT_STR           "Welcome to Messenger. NetID = "
#define DATA_SENDING_MESSAGE "DATA="

using namespace std;

class Server
{
private:
        map<int, int> clients_command_data;
        int           command_channel_port;
        int           data_channel_port;
        vector<int>   clients;
        int           command_socket;
        int           data_socket;
        Controller    system;

        void bind_sockets();
        void make_sockets_listen();
        void create_sockets();
        void set_sockets(int& max_socket_descriptor, fd_set& readfds);
        void accept_connections();
        void handle_clients_requests(fd_set& readfds);
        void send_and_receive_data(int valread, char* buffer, int sd);
        vector<string> split_to_packets(string data, int packet_size);

public:
        Server(int port, DataBase* pdb);
        void run();
};
