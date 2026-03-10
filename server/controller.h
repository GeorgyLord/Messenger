#pragma once

#include <string>
#include <map>
#include <iostream>
#include <vector>
#include <sstream>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <bits/stdc++.h>
#include <netinet/in.h> 
#include <arpa/inet.h> 
#include <unistd.h> 
#include <filesystem>

#include "old_logger.h"
#include "data_base.h"

// Команды от клиента серверу
#define CMD_REGISTER            "register"    // Созать новую учетную запись
#define CMD_GOODBYE             "unreg"       // Удалить учетную запись
#define CMD_LOGIN               "login"       // Запрос аутентификации (name password)
#define CMD_QUIT                "exit"        // Закрытие сессии (пользователь стал Offline)

#define CMD_FIND_USER           "find_user"   // Поиск пользователя, чтобы добавить его в локальные контакты
#define CMD_FIND_FILE           "find_file"   // Поиск общегодоступного файла по описанию

#define CMD_GET_USER_STATUS     "status_user" // Запрос текущего состояния пользователя (Online/Offline)
#define CMD_GET_MESS_STATUS     "status_mess" // Запрос статуса сообщения по его ID (доставлено или нет)

#define CMD_FILE_SHARE          "file_share"  // Файл выкладывается в общий доступ
#define CMD_FILE_DEL            "file_del"    // Файл удаляется из общего доступа

#define CMD_SEND_MESS           "mess"        // Передаю текстовое сообщение другому пользователю
#define CMD_SEND_MESS_AND_FILE  "mess_file"   // Передаю текстовое сообщение с прикрепленным файлом другому пользователю

#define CMD_GET_HISTORY         "history"     // Запрос на получение истории переписки с конкретным пользователем
#define CMD_DOWNLOAD            "download"    // Запрос на скачивание общего файла

// Команды от сервера клиенту
#define CMD_RECV_MESS           "recv_mess"      // Принять текстовое сообщение от другого пользователя
#define CMD_RECV_MESS_AND_FILE  "recv_mess_file" // Принять текстовое сообщение с прикрепленным файлом от другого пользователя
#define CMD_UPLOAD              "upload"         // Передать общий файл (или его часть, блок) по запросу другого пользователя



// Старые команды (для справки)
#define LS_COMMAND       "ls"
#define PWD_COMMAND      "pwd"
#define DOWNLOAD_COMMAND "retr"
#define HELP_COMMAND     "help"

// Ответы от сервера клиенту ('\n' в конце строки потом можно убрать, т.к. для GUI клиента он не нужен)
#define ACCOUNT_CREATED              "201: Created\n"
#define ACCOUNT_DELETED              "204: No content\n"
#define SUCCESSFUL_QUIT              "221: Successful exit\n"
#define LIST_TRANSFER_DONE           "226: List transfer done\n"
#define SUCCESSFUL_DOWNLOAD          "226: Successful download\n"
#define PASSWORD_ACCEPTED            "230: User logged in, proceed. Logged out if appropriate\n"
#define SUCCESSFUL_CHANGE            "250: Successful change\n"
#define NEED_FOR_ACCOUNT             "332: Need account for login\n"
#define CANT_OPEN_DATA_CONNECTION    "425: Can\'t open data connection\n"
#define INVALID_USERNAME_OR_PASSWORD "430: Invalid username or password\n"
#define INTERNAL_SERVER_ERROR        "500: Internal error\n"
#define SYNTAX_ERROR                 "501: Syntax error in parameters or arguments\n"
#define BAD_SEQUENCE_OF_COMMANDS     "503: Bad sequence of commands\n"
#define FILE_UNAVAILABLE             "550: File unavailable\n"



using namespace std;

// 
struct Session
{
    int     user_id;
    string  user_name;

    string  current_dir;
    string  data;
    bool    has_data;
};

class Controller
{
private:
        string             default_directory;
        map<int, Session*> online_users;
        DataBase*          db;

        vector<string> split(string& str, char divider);
        string         join(vector<string>& vstr, char joiner);

        // Новые обработчики
        string handle_new_account(vector<string>& args, int client_sd);
        string handle_del_account(int client_sd);
        string handle_login(vector<string>& args, int client_sd);
        string handle_exit(int client_sd);




        // Старые обработчики (для справки)
        string handle_ls(int client_sd);
        string handle_pwd(int client_sd);
        string handle_download(string& file_name, int client_sd);
        string handle_help();

        bool     does_file_exist(string& file_name, string& directory);
        long     get_file_size(string& file_name, string& directory);
        Session* create_session(int client_sd, int user_id, string& user_name);

public:
        Controller(DataBase* pdb);
        Controller() = default;

        void   remove_session(int client_sd);
        string handle_command(char* command, int client_sd);
        bool   has_user_data(int client_sd);
        string get_user_data(int client_sd);
};
