#pragma once

#include <map>
#include <iostream>
#include <dirent.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <vector>
#include <glob.h>

#include "data_base.h"
#include "old_logger.h"


#define PARAM_SEPARATOR '\t'
#define TEMP_DIR_NAME   "/home/sasha/Continue_p2p/server/build"
#define FILE_BLOCK_SIZE (10 * 1024 * 1024) // 10 МБайт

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
#define CMD_RECV_DATA           "data"


#define CMD_RECV_MESS           "MESS"
#define CMD_RECV_MESS_AND_FILE  "MESS_FILE"
                                                 

#define CMD_UPLOAD              "UPLOAD" 
#define CMD_DATA                "DATA"        
                                                 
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
#define MESSAGE_DELIVERED            "202: delivered messID="
#define MESSAGE_AWAITING 	     "301: awaiting messID="
#define DOWNLOAD_AWAITING            "302: awaiting fileID="
#define SUCCESFULL_SHARE             "201: shared fileID="
#define SUCCESFULL_DUPLICATE         "201: duplicated fileID="
#define SUCCESFULL_REMOVE            "204: removed fileID="

#define NEED_FOR_ACCOUNT             "332: Need account for login\n"
#define INVALID_USERNAME             "430: Invalid username\n"
#define INVALID_USERNAME_OR_PASSWORD "430: Invalid username or password\n"
#define INVALID_USER_ID              "430: Invalid user ID\n"
#define INVALID_MESS_ID              "430: Invalid mess ID\n"
#define INTERNAL_SERVER_ERROR        "500: Internal error\n"
#define SYNTAX_ERROR                 "501: Syntax error in parameters or arguments\n"
#define FILE_UNAVAILABLE             "550: File unavailable\n"
#define INVALID_BLOCK_NUMBER         "430: Invalid block number\n"
#define INVALID_FILE_SIZE            "413: Invalid file size\n"
#define INVALID_FILE_CRC32           "422: Invalid file crc32\n"
#define INVALID_FILE_ID              "422: Invalide file ID\n"



using namespace std;

struct Session
{
    int     user_id;
    string  user_name;
    string  data; // esli polychatel v seti, to zapolnyaem is input data v data i ustanavlivaem has data v slot polychatelya
    int     has_data; //esli poluchatel v seti to zapolnyaem has data ego soketom, esli ne v seti to prosto soxranyaem fayl, potom cheres get awaiting message cheres id soo naydem po id fayla ego i dostavim
    bool    has_input_data; //esli chto to ect v input data
    string  input_data; //to chto prishlo na server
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
        string handle_mess_file(vector<string>& args, int client_sd);
        string handle_file_share(vector<string>& args, int client_sd);
        string handle_file_del(string& fileID, int client_sd);
        string handle_data(vector<string>& args, int client_sd);

        string handle_help();

        long long get_file_size(string& file_name);
        Session* create_session(int client_sd, int user_id, string& user_name, string ip4, int port);

public:
        Controller(DataBase* pdb);
        Controller() = default;

        void   remove_session(int client_sd);
        string handle_command(char* command, int client_sd);
        int has_user_data(int client_sd);
        string get_user_data(int client_sd);
        string get_user_address(int sd);
        void change_mess_status(int mess_id);
        int get_awaiting_message(int sd, string& cmd, string& data);
        void set_input_data(int sd, string data);
        int delete_tmp_file(int id);
        string handle_download(vector<string>& args, int client_sd);
        
};
