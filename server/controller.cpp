#include "controller.h"

Controller::Controller(DataBase* pdb)
{
    char cwd[1024];

    db = pdb;
    getcwd(cwd, sizeof(cwd));
    default_directory = string(cwd);
}

vector<string> Controller::split(string& str, char divider = ' ')
{
    stringstream ss(str);
    string word;
    vector<string> result;

    while (getline(ss, word, divider))
    {
        if (word != "")
        {
            result.push_back(word);
        }
    }

    return result;
}

bool Controller::does_file_exist(string& file_name, string& directory)
{
    DIR* dir;
	struct dirent* ent;

	dir = opendir(directory.c_str());
	if (dir != nullptr)
    {
        while ((ent = readdir(dir)) != nullptr)
        {
            if (ent->d_type != DT_REG) continue;

        	if (strcmp(ent->d_name, file_name.c_str()) == 0)  
            {   
                closedir(dir);
                return true;
            }
        }
        closedir(dir);
	}

    return false;
}

long Controller::get_file_size(string& file_name, string& directory)
{
    ifstream in_file(directory + "/" + file_name, ios::binary);

    in_file.seekg(0, ios::end);
    long file_size = in_file.tellg();
    in_file.close();
    return file_size;
}

string Controller::join(vector<string>& vstr, char joiner)
{
    string result;

    for(int i = 0; i < vstr.size(); i++)
    {
        result += vstr[i];
        if (i < (vstr.size() - 1)) result += joiner;
    }

    return result;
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

string Controller::handle_ls(int client_sd) //?
{
    DIR* dir;
	struct dirent* ent;
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);

    if (it == online_users.end())
    {
        return NEED_FOR_ACCOUNT;
    }
    
    it->second->data = "";
    dir = opendir(it->second->current_dir.c_str());

	if (dir != nullptr)
    {
        while ((ent = readdir (dir)) != nullptr)
        {
            if (strcmp(ent->d_name, ".") != 0 && strcmp(ent->d_name, "..") != 0)
            {
                it->second->data += string(ent->d_name) + "\n";
            }
        }
        closedir(dir);
        it->second->has_data = true;
        return LIST_TRANSFER_DONE;
	}

    return INTERNAL_SERVER_ERROR;
}

string Controller::handle_pwd(int client_sd) //?
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);

    if (it == online_users.end())
    {
        return NEED_FOR_ACCOUNT;
    }

    return "257: " + it->second->current_dir + "\n";
}

string Controller::handle_download(string& file_name, int client_sd) //?
{
    map<int, Session*>::iterator it;
    it = online_users.find(client_sd);

    if (it == online_users.end())
    {
        return NEED_FOR_ACCOUNT;
    }

    if (does_file_exist(file_name, it->second->current_dir))
    {
        ifstream ifs(it->second->current_dir + "/" + file_name);
        string content((istreambuf_iterator<char>(ifs)), (istreambuf_iterator<char>()));
        ifs.close();

        it->second->data = content;
        it->second->has_data = true;

        write_log("User with user name «" + it->second->user_name + "» downloaded file «" + file_name + "»" );
        return SUCCESSFUL_DOWNLOAD;
    }

    return INTERNAL_SERVER_ERROR;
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
    result += "history     <userID>\n";
    result += "download    <fileID>\n";
    return result;
}

string Controller::handle_command(char* command, int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it != online_users.end())
    {
        it->second->has_data = false;
        it->second->data = "";
    }

    string cmd(command);
    vector<string> splitted_cmd = split(cmd);

    if (splitted_cmd.size() == 0)
    {
        return SYNTAX_ERROR;
    }

    // Новые команды
    if (splitted_cmd[0] == CMD_REGISTER && splitted_cmd.size() >= 3)
        return handle_new_account(splitted_cmd, client_sd);
    if (splitted_cmd[0] == CMD_GOODBYE && splitted_cmd.size() == 1)
        return handle_del_account(client_sd);
    if (splitted_cmd[0] == CMD_LOGIN && splitted_cmd.size() == 3)
        return handle_login(splitted_cmd, client_sd);
    if (splitted_cmd[0] == CMD_QUIT && splitted_cmd.size() == 1)
        return handle_exit(client_sd);





    // Старые команды (для справки)
    if (splitted_cmd[0] == LS_COMMAND && splitted_cmd.size() == 1)
        return handle_ls(client_sd);
    if (splitted_cmd[0] == PWD_COMMAND && splitted_cmd.size() == 1)
        return handle_pwd(client_sd);
    if (splitted_cmd[0] == DOWNLOAD_COMMAND && splitted_cmd.size() == 2)
        return handle_download(splitted_cmd[1], client_sd);
    if (splitted_cmd[0] == HELP_COMMAND && splitted_cmd.size() == 1)
        return handle_help();

    return SYNTAX_ERROR;
}

Session* Controller::create_session(int client_sd, int user_id, string& user_name)
{
    Session* sess = new Session;

    sess->user_id = user_id;
    sess->user_name = user_name;
    sess->data = "";
    sess->has_data = false;
    sess->current_dir = default_directory; // Временно, потом этого атрибута не будет

    return sess;
}

void Controller::remove_session(int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);

    if (it != online_users.end())
    {
        write_log("User with user name «" + it->second->user_name + "» logged out");
        delete it->second;
        online_users.erase(client_sd);
    }
}

//=============================================================================
// Новые обработчики

string Controller::handle_new_account(vector<string>& args, int client_sd)
{
    string desc;

    for (int i = 3; i < args.size(); i++)
    {
        if (i > 3) desc += " ";
        desc += args[i];
    }

    if (db->NewAccount(args[1], args[2], desc))
    {
        return INTERNAL_SERVER_ERROR;
    }

    return ACCOUNT_CREATED;
}

string Controller::handle_del_account(int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);

    if (it == online_users.end())
    {
        return NEED_FOR_ACCOUNT;
    }

    if (db->DelAccount(it->second->user_name))
    {
        return INTERNAL_SERVER_ERROR;
    }

    remove_session(client_sd); // Exit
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

    online_users.insert(pair<int, Session*>(client_sd, sess));
    write_log("User with user name «" + args[1] + "» logged in");
    return PASSWORD_ACCEPTED;
}

string Controller::handle_exit(int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);

    if (it == online_users.end())
    {
        return NEED_FOR_ACCOUNT;
    }

    remove_session(client_sd);
    return SUCCESSFUL_QUIT;
}
