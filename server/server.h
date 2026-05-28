#pragma once

#include <arpa/inet.h>
#include <sys/stat.h>

#include "controller.h"

#define DEFAULT_TCP_PORT 8002
#define PACKET_SIZE      4096               // Размер буфера для приема запросов от клиента по командному сокету
#define PACKET_SIZE_DATA (1024 * 1024)      // Размер буфера для передачи или приема блока файла по сокету данных


#define PROMPT_STR "Welcome to Messenger. NetID = "

using namespace std;

class Server
{
private:
    int command_channel_port;
    int data_channel_port;

    int command_socket;
    int data_socket;
    int is_socket = -1;
    
    vector<int>   clients;
    map<int, int> clients_command_data;

    Controller system;

    void create_sockets();
    void bind_sockets();
    void make_sockets_listen();
    void set_sockets(int& max_socket_descriptor, fd_set& readfds);
    void accept_connections_from_data();
    void accept_connections_from_command();
    void handle_clients_requests(fd_set& readfds);
    void send_and_receive_data(char* buffer, int sd);

public:
    Server(int port, DataBase* pdb) :
        command_channel_port(port),
        data_channel_port(port + 1),
        command_socket(0),
        data_socket(0),
        system(Controller(pdb)) {}

    ~Server()
    {
        if (command_socket > 0) close(command_socket);
        if (data_socket > 0) close(data_socket);
    }

    void create_tmp_dir(const char* dir_name);
    void run();
};

