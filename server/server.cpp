#include "server.h"

string get_IPv4_client_address(int sd)
{
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    getpeername(sd, (struct sockaddr*)&address, (socklen_t*)&addrlen);

    return string(inet_ntoa(address.sin_addr));
}

int get_TCP_client_port(int sd)
{
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    getpeername(sd, (struct sockaddr*)&address, (socklen_t*)&addrlen);

    return (int)ntohs(address.sin_port);
}

int send_message(int sd, const char* buffer, size_t len)
{
    while (len > 0)
    {
        int sent = send(sd, buffer, len, 0);
        if (sent == -1)
        {
            if (errno == EINTR) continue;
            cout << errno << " " << strerror(errno) << endl;
            
            return -1; // Error
        }

        buffer += sent;
        len -= sent;
    }

    return 0; // OK
}

void Server::create_tmp_dir(const char* dir_name)
{
    if (mkdir(dir_name, 0777) == -1 && errno != EEXIST)
    {
        cout << "Failed to create directory for temporary files!" << endl;
        exit(EXIT_FAILURE);
    }
}

void Server::bind_sockets()
{
    struct sockaddr_in command_address, data_address;

    command_address.sin_family = AF_INET;
    command_address.sin_addr.s_addr = INADDR_ANY;
    command_address.sin_port = htons(command_channel_port);

    if (bind(command_socket, (struct sockaddr*)&command_address, sizeof(command_address)) < 0)
    {
        cout << "Binding command socket failed!" << " " << strerror(errno) << endl;
        exit(EXIT_FAILURE);
    }

    data_address.sin_family = AF_INET;
    data_address.sin_addr.s_addr = INADDR_ANY;
    data_address.sin_port = htons(data_channel_port);

    if (bind(data_socket, (struct sockaddr*)&data_address, sizeof(data_address)) < 0)
    {
        cout << "Binding data socket failed!" << " " << strerror(errno) << endl;
        exit(EXIT_FAILURE);
    }
    
    cout << "Sockets_were_bind" << endl;
}

void Server::make_sockets_listen()
{
    if (listen(command_socket, 3) < 0)
    {
        cout << "Listening command socket failed!" << endl;
        exit(EXIT_FAILURE);
    }

    if (listen(data_socket, 3) < 0)
    {
        cout << "Listening data socket failed!" << endl;
        exit(EXIT_FAILURE);
    }
    
    cout << "Sockets_were_listen" << endl;
}

void Server::create_sockets()
{
    int opt = 1;

    command_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (command_socket < 0)
    {
        cout << "Command socket creation failed!" << endl;
        exit(EXIT_FAILURE);
    }

    data_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (data_socket < 0)
    {
        cout << "Data socket creation failed!" << endl;
        exit(EXIT_FAILURE);
    }

    if (setsockopt(command_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt)) < 0)
    {
        cout << "Setsockopt command socket error!" << endl;
        exit(EXIT_FAILURE);
    }

    if (setsockopt(data_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt)) < 0)
    {
        cout << "Setsockopt data socket error!" << endl;
        exit(EXIT_FAILURE);
    }
	
    cout << "Sockets_were_created" << endl;
    bind_sockets();
    make_sockets_listen();
}

void Server::set_sockets(int& max_socket_descriptor, fd_set& readfds)
{

    cout << "Stating_setting_sockets" << endl;
    FD_ZERO(&readfds);
      
    FD_SET(command_socket, &readfds);
    FD_SET(data_socket, &readfds);

    max_socket_descriptor = command_socket > data_socket ? command_socket : data_socket;
    
    cout << "FOR_CICLE" << endl;  
    for (int i = 0; i < clients.size(); i++)
    {
        int sd = clients[i];

        if (sd >= 0)
        {
            FD_SET(sd, &readfds);
            FD_SET(clients_command_data[sd], &readfds);

            if (sd > max_socket_descriptor)
            {
                max_socket_descriptor = sd;
            }

            if (clients_command_data[sd] > max_socket_descriptor)
            {
                max_socket_descriptor = clients_command_data[sd];
            }
        }
    }
    
    cout << "Ending_setting_sockets" << endl;
}

void Server::accept_connections_from_command()
{
    struct sockaddr_in address_command;
    int addrlen_command = sizeof(address_command);

    int new_socket_command = accept(command_socket, (struct sockaddr*)&address_command, (socklen_t*)&addrlen_command);
    if (new_socket_command < 0)
    {  
        cout << "Accept error for command socket!" << endl;
        return;
    }

    cout << endl << "New connection for command socket, socket fd is " << new_socket_command
         << ", IPv4 = " << inet_ntoa(address_command.sin_addr) <<  " port "
         << ntohs(address_command.sin_port) << endl;


    string prompt(PROMPT_STR);
    prompt += to_string(new_socket_command);

    if (send_message(new_socket_command, prompt.c_str(), prompt.size() + 1))
    {
        cout << "Send failed!" << endl;
        close(new_socket_command);
        return;
    }

    if (is_socket != -1)
    {
        close(is_socket);
    }

    is_socket = new_socket_command;
}

void Server::accept_connections_from_data()
{
    if (is_socket == -1) return;

    struct sockaddr_in address_data;
    int addrlen_data = sizeof(address_data);

    int new_socket_data = accept(data_socket, (struct sockaddr*)&address_data, (socklen_t*)&addrlen_data);
    if (new_socket_data < 0)
    {
        cout << "Accept error for data socket!" << endl;
        close(is_socket);
        is_socket = -1;
        return;
    }

    cout << "New connection for data socket,    socket fd is " << new_socket_data
         << ", IPv4 = " << inet_ntoa(address_data.sin_addr) <<  " port "
         << ntohs(address_data.sin_port) << endl;

    bool is_set = false;

    for (int i = 0; i < clients.size(); i++)
    {
        if (clients[i] < 0)
        {
            clients[i] = is_socket;
            is_set = true;
            break;
        }
    }

    if (!is_set)
    {
        clients.push_back(is_socket);
    }

    clients_command_data.insert(make_pair(is_socket, new_socket_data));
    is_socket = -1;
}
void Server::handle_clients_requests(fd_set& readfds)
{
    cout << "Starting_handle_request" << endl;
    // Цикл по всем соединениям (клиентам)
    for (int i = 0; i < clients.size(); i++)  
    {
        int sd = clients[i];
        if (sd < 0) continue;
	
	cout << "ZERO SOCKETS: " << to_string(sd) << " " << to_string(clients_command_data[sd]) << endl;
	
        // Сначала принимаем файл (если есть)...
        if (FD_ISSET(clients_command_data[sd], &readfds))
        {
            char* data_buffer = new char[PACKET_SIZE_DATA];

            int valread = read(clients_command_data[sd], data_buffer, PACKET_SIZE_DATA);
            if (valread > 0) // Если valread <= 0, то это разрыв соединения, который будет обработан ниже
            {
                string data;

                data.append(data_buffer, (size_t)valread);
                system.set_input_data(sd, data);
            }

            delete[] data_buffer;
        }
        
        // ... а затем запрос от клиента
        if (FD_ISSET(sd, &readfds))
        {
            
            char buffer[PACKET_SIZE + 1];

            int valread = read(sd, buffer, PACKET_SIZE);
            if (valread <= 0) // Разрыв соединения со стороны клиента?
            {
                // Если ранее был выполнен корректный exit (или не был выполнен login),
                // IP-адрес будет пустой, т.к. сессии клиента нет
                cout << "User disconnected, IP = " << system.get_user_address(sd) << endl;

                system.remove_session(sd); // Если сессии нет, данный метод ничего не делает

                // Закрываем сокеты клиента
                close(sd);
                close(clients_command_data[sd]);

                clients[i] = -1; // Для оптимизации быстродействия элемент из вектора не удаляем, а только помечаем, что он не используется
                clients_command_data.erase(sd); //
                continue; // Переходим к следующему соединению (клиенту)
            }
            buffer[valread] = '\0';
            send_and_receive_data(buffer, sd);
        }
    }
}

void Server::send_and_receive_data(char* buffer, int sd)
{
    cout << "FIRST SOCKETS: " << to_string(sd) << " " << to_string(clients_command_data[sd]) << endl;

    string response = system.handle_command(buffer, sd);
    
    
    if (fork() == 0)
    {
        if (!response.empty())
        {
            // Передача ответа
            send_message(sd, response.c_str(), response.size() + 1);
        }

        int mess_id, cmd_sock = system.has_user_data(sd);
        if (cmd_sock >= 0)
        {
            int data_sock = clients_command_data[cmd_sock];
            string data_str(system.get_user_data(sd));
            size_t i = 0, len = data_str.size(); // Для блока файла длина может быть меньше 10МБ, если блок последний

            // Цикл передачи файла или блока файла другому клиенту (не тому, которому выше передали ответ)
            while (len > 0)
            {
                size_t n = (len > PACKET_SIZE_DATA ? PACKET_SIZE_DATA : len);

                // Передача файла или блока файла порциями по 1МБ (последняя может быть меньше)
                if (send_message(data_sock, data_str.c_str() + i, n))
                {
                    break; // Выход из цикла передачи файла, если разрыв соединения со стороны клиента
                }

                i += n;
                len -= n;
                usleep(1000); // Задержка 1мс
            }

            // Файл передан полностью и это файл, прикрепленный к сообщению?
            if (len == 0 && response.substr(0, sizeof(MESSAGE_DELIVERED) - 1) == MESSAGE_DELIVERED)
            {
                mess_id = stoi(response.substr(sizeof(MESSAGE_DELIVERED) - 1));
                system.change_mess_status(mess_id);
            }
        }

        usleep(100000); // Задержка 100мс
	
        // Цикл передачи ранее не доставленных сообщений (работает после успешной аутентификации - login)
        string cmd, data;

        mess_id = system.get_awaiting_message(sd, cmd, data); // Выборка 1-го сообщения
        cout << "SOCKETS: " << to_string(sd) << " " << to_string(clients_command_data[sd]) << endl;
        
        cout << "MESS_ID" << to_string(mess_id) << endl;
        while (mess_id > 0)
        {
            // Передача команды на прием сообщения
            if (send_message(sd, cmd.c_str(), cmd.size() + 1))
            {
                cout << "This moment" << endl;
                break; // Прерываем цикл, если разрыв соединения со стороны клиента
            }

            if (data.empty()) // Сообщение без файла?
            {
                system.change_mess_status(mess_id);
            }
            else
            {
                int data_sock = clients_command_data[sd];
                size_t i = 0, len = data.size();
                // Цикл передачи файла, прикрепленного к сообщению
                while (len > 0)
                {
                    
                    size_t n = (len > PACKET_SIZE_DATA ? PACKET_SIZE_DATA : len);
		    cout << to_string(n) << endl;
                    // Передача файла порциями по 1МБ (последняя может быть меньше)
                    if (send_message(data_sock, data.c_str() + i, n))
                    {
                    	cout << "Tis" << endl;
                        break; // Выход из цикла передачи файла, если разрыв соединения со стороны клиента
                    }

                    i += n;
                    len -= n;
                    usleep(1000); // Задержка 1мс
                }
                
		
		cout << to_string(len) << endl;
		 
                if (len == 0) // Файл передан полностью?
                {
                    
                    system.change_mess_status(mess_id);
                    
                }
                else break; // Прерываем цикл, если разрыв соединения со стороны клиента
            }

            usleep(100000); // Задержка 100мс
            mess_id = system.get_awaiting_message(sd, cmd, data); // Выборка следующего сообщения
        }

        exit(EXIT_SUCCESS);
    }
}

void Server::run()
{
    cout << "Running server" << endl;
    create_sockets();

    fd_set readfds;
    int max_socket_descriptor, activity;

    cout << "Prepairing_for_while" << endl;
    while (true) // TODO: выход из цикла при останове демона
    {
        cout << "IM_IN_WHILE" << endl;
        set_sockets(max_socket_descriptor, readfds);

	cout << "Listen_activity" << endl;
        // TODO: для поддержки большого числа соединений заменить select() на poll() или epoll()
        activity = select(max_socket_descriptor + 1, &readfds, nullptr, nullptr, nullptr);

        cout << "End_of_listen" << endl;
        if (activity < 0)
        {
            if (errno == EINTR) continue;
            cout << "Select error!" << endl;
            exit(EXIT_FAILURE);
        }

        if (FD_ISSET(command_socket, &readfds) /*&&FD_ISSET(data_socket, &readfds)*/)
        {
            cout << "Starting_accept_command" << endl;
            accept_connections_from_command();
        }
	
	if (FD_ISSET(data_socket, &readfds))
        {
            cout << "Starting_accept_data" << endl;
            accept_connections_from_data();
         }
 
        handle_clients_requests(readfds);
        cout << "NEW_SECLE" << endl;
    }
}

