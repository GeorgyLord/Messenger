#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <sys/types.h> 
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <arpa/inet.h> 
#include <unistd.h> 
#include <sys/time.h>
#include <string.h>
#include <map>
#include <time.h>

#include "controller.h"
#include "old_logger.h"
#include "data_base.h"

#define PACKET_SIZE 2048

#define PROMPT_STR           "Welcome to Messenger. NetID = "
#define DATA_SENDING_MESSAGE "Datas are sending"
#define NO_DATA              "No data"

#define DATA_SENDING_MESSAGE_LEN (sizeof(DATA_SENDING_MESSAGE) - 1)
#define NO_DATA_LEN              (sizeof(NO_DATA) - 1)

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

public:
        Server(int port, DataBase* pdb);

        vector<string> split_to_packets(string data, int packet_size);
        void run();
};
