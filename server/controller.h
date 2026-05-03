#pragma once

#include <map>
#include <iostream>
#include <dirent.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <vector>

#include "data_base.h"
#include "old_logger.h"


#define PARAM_SEPARATOR '\t'

#define CMD_REGISTER            "register"    
#define CMD_GOODBYE             "unreg"       
#define CMD_LOGIN               "login"       
#define CMD_QUIT                "exit"        

#define CMD_FIND_USER           "find_user"   
#define CMD_FIND_FILE           "find_file"   

#define CMD_GET_USER_STATUS     "status_user" 
#define CMD_GET_MESS_STATUS     "status_mess" 

#define CMD_FILE_SHARE          "file_share"  
#define CMD_FILE_DEL            "file_del"    

#define CMD_SEND_MESS           "mess"        
#define CMD_SEND_MESS_AND_FILE  "mess_file"   

#define CMD_GET_HISTORY         "history"     
#define CMD_DOWNLOAD            "download"    


#define CMD_RECV_MESS           "recv_mess"      
                                                 

#define CMD_RECV_MESS_AND_FILE  "recv_mess_file" 
                                                 

#define CMD_UPLOAD              "upload"         
                                                 
#define HELP_COMMAND     "help"


#define RESP_SUCCESSFUL              "200: "
#define ACCOUNT_CREATED              "201: Created\n"
#define ACCOUNT_DELETED              "204: No content\n"
#define SUCCESSFUL_QUIT              "221: Successful exit\n"
#define LIST_TRANSFER_DONE           "226: List transfer done\n"
#define SUCCESSFUL_DOWNLOAD          "226: Successful download\n"

#define SUCCESSFULL_LOGIN            "230: userID="
#define SUCCESSFULL_FIND_USER        "226: Found "
#define SUCCESSFULL_FIND_FILES       "227: Found "
#define SUCCESSFULL_MESS_FIND        "228: List of messages has been received\n"
#define MESSAGE_DELIVERED            "200: delivered messID="

#define NEED_FOR_ACCOUNT             "332: Need account for login\n"
#define INVALID_USERNAME             "430: Invalid username\n"
#define INVALID_USERNAME_OR_PASSWORD "430: Invalid username or password\n"
#define INVALID_USER_ID              "430: Invalid user ID\n"
#define INVALID_MESS_ID              "430: Invalid mess ID\n"
#define INTERNAL_SERVER_ERROR        "500: Internal error\n"
#define SYNTAX_ERROR                 "501: Syntax error in parameters or arguments\n"
#define FILE_UNAVAILABLE             "550: File unavailable\n"



using namespace std;

struct Session
{
    int     user_id;
    string  user_name;
    string  data;
    int     has_data; //socket togo komy otpravlyaem
    bool    has_input_data; //est li data dlya samogo polzovatelya
    string  input_data;
    vector<MessageResult> mess_awaiting;
    string  IPv4_address;
    int     src_tcp_port;
};

class Controller
{
private:
        string             default_directory;
        map<int, Session*> online_users;
        DataBase*          db;

        vector<string> split(string& str, char separ);

        
        string handle_new_account(vector<string>& args, int client_sd);
        string handle_del_account(int client_sd);
        string handle_login(vector<string>& args, int client_sd);
        string handle_exit(int client_sd);
        string handle_find_user(string& user_name, int client_sd);
        string handle_status_user(string& user_id, int client_sd);
	
	string handle_find_file(string& desc, int client_sd);
	string handle_mess_history(string& user, int client_sd);
        string handle_mess(vector<string>& args, int client_sd);
        string handle_status_mess(string& mess_id, int client_sd);


        string handle_help();

        long     get_file_size(string& file_name);
        Session* create_session(int client_sd, int user_id, string& user_name, string ip4, int port);

public:
        Controller(DataBase* pdb);
        Controller() = default;

        void   remove_session(int client_sd);
        string handle_command(char* command, int client_sd);
        bool   has_user_data(int client_sd);
        string get_user_data(int client_sd);
        string get_user_address(int sd);
        void change_mess_status(int mess_id);
        int get_awaiting_message(int sd, string& cmd, string& data);
};
