#include "controller.h"



#define CHECK_SESSION() \
do { \
    map<int, Session*>::iterator it = online_users.find(client_sd); \
    if (it == online_users.end()) return NEED_FOR_ACCOUNT; \
} while (false)

void send_bytes(int receiver_sd, const char* text, size_t len);

Controller::Controller(DataBase* pdb) : db(pdb)
{

/*
    char cwd[1024];

    db = pdb;
    getcwd(cwd, sizeof(cwd));
    default_directory = string(cwd);
*/
}

vector<string> Controller::split(string& str, char separ = PARAM_SEPARATOR)
{
    stringstream ss(str);
    string word;
    vector<string> result;

    while (getline(ss, word, separ))
    {
        if (!word.empty())
        {
            result.push_back(word);
        }
    }

    return result;
}


long Controller::get_file_size(string& file_name)
{
    ifstream in_file(file_name, ios::binary);

    
    if (!in_file.is_open()) return 0;

    in_file.seekg(0, ios::end);
    return in_file.tellg();

}

bool Controller::has_user_data(int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it != online_users.end())
    {
        return it->second->has_data;
    }

    return false;
}

string Controller::get_user_data(int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it != online_users.end())
    {
        return it->second->data;
    }

    return "";
}

string Controller::handle_help()
{
    string result = "214:\n\n";
    result += "register    <username> <password> <description>\n";
    result += "unreg\n";
    result += "login       <username> <password>\n";
    result += "exit\n";
    result += "find_user   <username>\n";
    result += "find_file   <description>\n";
    result += "status_user <userID>\n";
    result += "status_mess <messageID>\n";
    result += "file_share  <filename> <description> <filesize> <CRC32>\n";
    result += "file_del    <fileID>\n";
    result += "mess        <userID> <text>\n";
    result += "mess_file   <userID> <text> <filename> <filesize> <CRC32>\n";
    result += "history     <username>\n";
    result += "download    <fileID> <block>\n";
    return result;
}

string Controller::handle_command(char* command, int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it != online_users.end())
    {
        it->second->has_data = -1;
        it->second->data.clear();
        it->second->mess_awaiting.clear(); 
    }

    string cmd(command);
    vector<string> splitted_cmd = split(cmd);

// === Debug ===
    cout << splitted_cmd.size() << endl;
    cout << splitted_cmd[0] << endl;
    cout << "Params" << endl;
    for(int i = 0; i < splitted_cmd.size(); i++){
    	cout << i << " " << splitted_cmd[i] << endl;
    }
//==============

    if (splitted_cmd.size() == 0)
    {
        return SYNTAX_ERROR;
    }

    
    // Новые команды
    
    if (splitted_cmd[0] == CMD_REGISTER && splitted_cmd.size() >= 3)
        return handle_new_account(splitted_cmd, client_sd);

    if (splitted_cmd[0] == CMD_GOODBYE)
        return handle_del_account(client_sd);

    if (splitted_cmd[0] == CMD_LOGIN && splitted_cmd.size() == 3)
        return handle_login(splitted_cmd, client_sd);

    if (splitted_cmd[0] == CMD_QUIT)
        return handle_exit(client_sd);

    if (splitted_cmd[0] == CMD_FIND_USER && splitted_cmd.size() == 2)
        return handle_find_user(splitted_cmd[1], client_sd);

    if (splitted_cmd[0] == CMD_GET_USER_STATUS && splitted_cmd.size() == 2)
        return handle_status_user(splitted_cmd[1], client_sd);

    if (splitted_cmd[0] == CMD_FIND_FILE && splitted_cmd.size() == 2)
        return handle_find_file(splitted_cmd[1], client_sd);

    if (splitted_cmd[0] == CMD_GET_HISTORY)
    {
        string user;
        if (splitted_cmd.size() > 1) user = splitted_cmd[1];
        return handle_mess_history(user, client_sd);
    }

    if (splitted_cmd[0] == CMD_SEND_MESS && splitted_cmd.size() == 3)
        return handle_mess(splitted_cmd, client_sd);




  
    if (splitted_cmd[0] == HELP_COMMAND)
        return handle_help();

    return SYNTAX_ERROR;
}

Session* Controller::create_session(int client_sd, int user_id, string& user_name)
{
    Session* sess = new Session;

    if (sess== nullptr) return nullptr;

    sess->user_id = user_id;
    sess->user_name = user_name;
    sess->has_data = -1;
    sess->has_input_data = false;

    return sess;
}

void Controller::remove_session(int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it != online_users.end())
    {
        db->NewLogRecord("User \"" + it->second->user_name + "\" logged out");
        delete it->second;
        online_users.erase(client_sd);
    }
}

//=============================================================================
// Новые обработчики

string Controller::handle_new_account(vector<string>& args, int client_sd)
{
    if (db->NewAccount(args[1], args[2], args.size() > 3 ? args[3] : string()))
    {
        return INTERNAL_SERVER_ERROR;
    }

    db->NewLogRecord("A new account named \"" + args[1] + "\" has been created");

    return ACCOUNT_CREATED;
}

string Controller::handle_del_account(int client_sd)
{
    CHECK_SESSION();

    if (db->DelAccount(online_users[client_sd]->user_name))
    {
        return INTERNAL_SERVER_ERROR;
    }

    db->NewLogRecord("User \"" + online_users[client_sd]->user_name + "\" deleted his account"); 

    remove_session(client_sd);
    return ACCOUNT_DELETED;
}

string Controller::handle_login(vector<string>& args, int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it != online_users.end())
    {
        remove_session(client_sd);
    }

    int u_id = db->UserAuth(args[1], args[2]);

    if (u_id <= 0)
    {
        return INVALID_USERNAME_OR_PASSWORD;
    }

    Session* sess = create_session(client_sd, u_id, args[1]);
   if (sess == nullptr)
    {
        return INTERNAL_SERVER_ERROR;
    }

    online_users.insert(pair<int, Session*>(client_sd, sess));
    db->NewLogRecord("User \"" + args[1] + "\" logged in");

    //Fill the vector of undelivered messages for this client
    int rc = db->GetHistory(args[1], ROLE_RECEIVER, STATUS_AWAITING, &(sess->mess_awaiting));
    
    return SUCCESSFULL_LOGIN + to_string(u_id) + " logged in";
}

string Controller::handle_exit(int client_sd)
{

    CHECK_SESSION();
    remove_session(client_sd);
    return SUCCESSFUL_QUIT;
}

string Controller::handle_find_user(string& user_name, int client_sd)
{
    CHECK_SESSION(); 

    vector <UserResult> results;

    int found = db->FindUser(user_name, &results);

    if (found <= 0) {
        return "404: Page not found";
    }

    string response = SUCCESSFULL_FIND_USER + to_string(found) + " users:\n"; 

    for (const auto& f : results) {

        response += to_string(f.id);
        response += PARAM_SEPARATOR;
        response += f.name;
        response += PARAM_SEPARATOR;
        response += f.description;
        response += '\n';

    }

    return response;
}

string Controller::handle_status_user(string& user_id, int client_sd)
{
    CHECK_SESSION(); 
    if (db->CheckUserID(user_id) == false)
    {
        return INVALID_USER_ID;
    }

    for (auto const& pair : online_users)
    {
        if (pair.second->user_id == stoi(user_id)) 
        {
            return "200: online userID=" + user_id; 
        }
    }

    return "200: offline userID=" + user_id; 
}

string Controller::handle_find_file(string& desc, int client_sd) 
{

    CHECK_SESSION(); 

    vector<FileResult> results;

    int found = db->FindSharedFile(desc, &results);

    if (found <= 0) {
        return "404: Page not found";
    }

    string response = SUCCESSFULL_FIND_FILES + to_string(found) + " files:\n"; 

    for (const auto& f : results) {

        response += to_string(f.id);
        response += PARAM_SEPARATOR;
        response += f.description;
        response += PARAM_SEPARATOR;
        response += to_string(f.size);
        response += PARAM_SEPARATOR;
        response += to_string(f.hash);
        response += '\n';

    }

    return response;
}

string Controller::handle_mess_history(string& user, int client_sd) 
{

    CHECK_SESSION();

    vector<MessageResult> results;
    int found = db->GetHistory(online_users[client_sd]->user_name, ROLE_ANY, STATUS_ANY, &results); 

    if (found <= 0) {
        return "404: Page not found"; 
    }

    string response = SUCCESSFULL_MESS_FIND; 



    int count = 0; 

    for (const auto& f : results) {
        bool dir;       // Direction flag
        string partner; // Partner name

        if (f.sender == online_users[client_sd]->user_name)
        {
            dir = true; // I send
            partner = f.receiver;
        }
        else
        {
            dir = false; // I accept
            partner = f.sender;
        }

        if (!user.empty() && partner != user) continue; // A filter has been set for a partner, and the partner does not match it.

        response += to_string(f.id);
        response += PARAM_SEPARATOR;
        response += f.date_time;
        response += PARAM_SEPARATOR;
        response += (dir ? "Output" : "Input");
        response += PARAM_SEPARATOR;
        response += partner;
        response += PARAM_SEPARATOR;
        response += f.context;
        response += PARAM_SEPARATOR;
        response += f.Attached_file;
        response += PARAM_SEPARATOR;
        response += (f.status ? "Delivered" : "Awaiting");
        response += '\n';

        count++;

    }

    if (count == 0)
    {
        return "404: Page not found"; //There are no records matching the filter.
    }

    return response;
}

string Controller::handle_mess(vector<string>& args, int client_sd) 
{
    CHECK_SESSION();
    
    int receiver_sd = -1;
    string username = online_users[client_sd]->user_name;
    int status = STATUS_NONE;
    int mess_id;
    string response;
    
    for(auto& pair : online_users)
    {
        if(online_users[client_sd]->user_id == stoi(args[1]))
        {
            return INVALID_USER_ID;
        }
         
         if(pair.second->user_id == stoi(args[1]))
         {
             receiver_sd = pair.first;
             break;
         }
    }
    
    mess_id = db->NewMessage(username, online_users[receiver_sd]->user_id, args[2], string(), status);
    
    if (receiver_sd != -1)
    {
        string new_text = "MESS\t" + to_string(mess_id) + "\t" + username + "\t" + args[2];
        status = STATUS_DELIVERED;
        
        send_bytes(receiver_sd, new_text.c_str(), new_text.size() + 1);
        response = "200: delivered messID=";
    }
    else
    {
        status = STATUS_AWAITING;
        response = "301: awaiting messID=";
    }
    

    return response + to_string(mess_id);
}
