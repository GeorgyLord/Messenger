#include "controller.h"



#define CHECK_SESSION() \
do { \
    map<int, Session*>::iterator it = online_users.find(client_sd); \
    if (it == online_users.end()) return NEED_FOR_ACCOUNT; \
} while (false)

//void send_bytes(int receiver_sd, const char* text, size_t len);

int send_message(int sd, const char* buffer, size_t len);

/*int check_user_mess(int client_sd)
{
    CHECK_SESSION();

    vector<MessageResult> results;
    int found = db->GetHistory(online_users[client_sd]->user_name, ROLE_RECEIVER, STATUS_AWAITING, &results); 

    if (found <= 0) {
        return -1;
    }


    for (const auto& f : results) {
        if (f.status == STATUS_AWAITING)
        {
            int mess_id = f.id;
            string new_text = "MESS\t" + to_string(mess_id) + "\t" + online_users[client_sd]->user_name + "\t" + f.context;
            send_bytes(client_sd, new_text.c_str(), new_text.size() + 1);
            int res = db->SetMessageStatus(int mess_id);
            if(res != 0) return -1;
            
        }
    }
    
    return 0;
}*/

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


long long int Controller::get_file_size(string& file_name)
{
    ifstream in_file(file_name, ios::binary);

    
    if (!in_file.is_open()) return 0;

    in_file.seekg(0, ios::end);
    return in_file.tellg();

}

int Controller::has_user_data(int client_sd)
{
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it != online_users.end())
    {
        return it->second->has_data;
    }

    return -1;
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
        
    if (splitted_cmd[0] == CMD_GET_MESS_STATUS && splitted_cmd.size() == 2)
        return handle_status_mess(splitted_cmd[1], client_sd);
    
    if (splitted_cmd[0] == CMD_SEND_MESS_AND_FILE && splitted_cmd.size() == 5)
    {
        return handle_mess_file(splitted_cmd, client_sd);
    }

    if (splitted_cmd[0] == CMD_DOWNLOAD && splitted_cmd.size() == 3)
    {
        return handle_download(splitted_cmd, client_sd);
    }
    
    if (splitted_cmd[0] == CMD_FILE_SHARE && splitted_cmd.size() == 5)
    {
        return handle_file_share(splitted_cmd, client_sd);
    }
    
    if (splitted_cmd[0] == CMD_FILE_DEL && splitted_cmd.size() == 2)
    {
        return handle_file_del(splitted_cmd[1], client_sd);
    }
    
    if (splitted_cmd[0] == CMD_RECV_DATA && splitted_cmd.size() == 6)
    {
        return handle_data(splitted_cmd, client_sd);
    }
  
    if (splitted_cmd[0] == HELP_COMMAND)
        return handle_help();

    return SYNTAX_ERROR;
}

Session* Controller::create_session(int client_sd, int user_id, string& user_name, string ipv, int port)
{
    Session* sess = new Session;

    if (sess== nullptr) return nullptr;

    sess->user_id = user_id;
    sess->user_name = user_name;
    sess->has_data = -1;
    sess->has_input_data = false;
    sess->IPv4_address = ipv;
    sess->src_tcp_port = port;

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
    
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    string ip4;
    int port;
    
    if(getpeername(client_sd, (struct sockaddr*)&addr, &addr_len) == 0)
        ip4 = string(inet_ntoa(addr.sin_addr));
        port = ntohs(addr.sin_port);
        
    Session* sess = create_session(client_sd, u_id, args[1], ip4, port);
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
    
    if(!db->CheckUserID(args[1])) return INVALID_USER_ID;
    
    if(online_users[client_sd]->user_id == stoi(args[1]))
        {
            return INVALID_USER_ID;
        }
    
    for(auto& pair : online_users)
    {
         
         if(pair.second->user_id == stoi(args[1]))
         {
             receiver_sd = pair.first;
             break;
         }
    }
    
    if (receiver_sd != -1)
    {
        status = STATUS_DELIVERED;
        response = MESSAGE_DELIVERED;
    }
    else
    {
        status = STATUS_AWAITING;
        response = MESSAGE_AWAITING;
    }
    string empty_file;
    mess_id = db->NewMessage(username, stoi(args[1]), args[2], empty_file, status);
    
    
    if (receiver_sd != -1)
    {
        string new_text = "MESS\t" + to_string(mess_id) + "\t" + username + "\t" + to_string(online_users[client_sd]->user_id) + "\t" + args[2];
        
        int res = send_message(receiver_sd, new_text.c_str(), new_text.size() + 1);
        
        if(res == -1) return INTERNAL_SERVER_ERROR;
    }
    
    
    return response + to_string(mess_id);
}

void Controller::change_mess_status(int mess_id)
{
    db->SetMessageStatus(mess_id);
    delete_tmp_file(mess_id); 
}

int Controller::get_awaiting_message(int client_sd, string& cmd, string& data)
{
    MessageResult mesr;
    map<int, Session*>::iterator it;

    it = online_users.find(client_sd);
    if (it == online_users.end()) return 0;

    if (it->second->mess_awaiting.empty()) return 0;

    mesr = it->second->mess_awaiting[0];
    cout << mesr.id << endl;
    int user_id;
    data.clear(); // Ќа всЯкий случай очистим строку с файлом на выход, если сервер внутри цикла этого не делает
    
    user_id = db->GetUserID(mesr.sender);
    
    cmd = (mesr.Attached_file.empty() ? CMD_RECV_MESS : CMD_RECV_MESS_AND_FILE);
    cmd += PARAM_SEPARATOR;
    cmd += to_string(mesr.id);
    cmd += PARAM_SEPARATOR;
    cmd += mesr.sender;
    cmd += PARAM_SEPARATOR;
    cmd += to_string(user_id);
    cmd += PARAM_SEPARATOR;
    cmd += mesr.context;

    if (!mesr.Attached_file.empty())
    {
        string f_name(TEMP_DIR_NAME "/");

        f_name += to_string(mesr.id);
        f_name += "_";
        f_name += mesr.Attached_file;

        long long len = get_file_size(f_name);
        if (len > 0)
        {
            cmd += PARAM_SEPARATOR;
            cmd += mesr.Attached_file;
            cmd += PARAM_SEPARATOR;
            cmd += to_string(len);

            ifstream ifs(f_name, ios::binary);

            if (ifs.is_open())
            {
                data.assign(istreambuf_iterator<char>(ifs), {});
            }
            else // Т’акого быть не может, но даже в этом случае передаем сообщение (без файла)
            {
                cmd = CMD_RECV_MESS;
                cmd += PARAM_SEPARATOR;
                cmd += to_string(mesr.id);
                cmd += PARAM_SEPARATOR;
                cmd += mesr.sender;
                cmd += PARAM_SEPARATOR;
                cmd += to_string(user_id);
                cmd += PARAM_SEPARATOR;
                cmd += mesr.context;
            }
        }
        else // …сли временный файл на сервере куда-то исчез, передаем сообщение без файла
        {
            cmd = CMD_RECV_MESS;
            cmd += PARAM_SEPARATOR;
            cmd += to_string(mesr.id);
            cmd += PARAM_SEPARATOR;
            cmd += mesr.sender;
            cmd += PARAM_SEPARATOR;
    	    cmd += to_string(user_id);
            cmd += PARAM_SEPARATOR;
            cmd += mesr.context;
        }
    }

    // “далим из вектора 1-е сообщение
    it->second->mess_awaiting.erase(it->second->mess_awaiting.begin());

    return mesr.id;
}

string Controller::get_user_address(int sd)
{
    
    map<int, Session*>::iterator it;

    it = online_users.find(sd);
    
    if (it != online_users.end())
    {
        return it->second->IPv4_address;
    }

    return "NOT FOUND";
}

string Controller::handle_status_mess(string& mess_id, int client_sd)
{
    CHECK_SESSION(); 
    
    int status = db->GetMessageStatus(stoi(mess_id));
    
    if (status == STATUS_NONE)
    {
        return INVALID_MESS_ID;
    }

    if (status == STATUS_AWAITING)
    {
        return MESSAGE_AWAITING + mess_id;
    }

    return MESSAGE_DELIVERED + mess_id;
}

void Controller::set_input_data(int sd, string data)
{
    MessageResult data_res;
    
    for(auto& pair : online_users)
    {
         if(pair.first == sd)
         {             
             
             if(pair.second->has_input_data == false) {
                 pair.second->input_data = data;
                 pair.second->has_input_data = true;
                 break;
             }
             
             pair.second->input_data += data;
             break;
         }
    }

}

int Controller::delete_tmp_file(int id)
{
    string pattern(TEMP_DIR_NAME "/");
    glob_t glob_result;

    pattern += to_string(id);
    pattern += "_*";

    int rc = glob(pattern.c_str(), GLOB_NOSORT | GLOB_TILDE, nullptr, &glob_result);
    if (rc == 0)
    {
        // Џроходим по всем найденным путЯм и удалЯем файлы
        for (size_t i = 0; i < glob_result.gl_pathc; i++)
        {
            string filePath(glob_result.gl_pathv[i]);

            int rc2 = remove(filePath.c_str());
            if (rc2) rc = rc2;
        }
    }

    globfree(&glob_result);
    return rc;
}

string Controller::handle_mess_file(vector<string>& args, int client_sd) 
{
    CHECK_SESSION();
    cout << "Mess_file_activated" << endl;
    int receiver_sd = -1;
    string username = online_users[client_sd]->user_name;
    int status = STATUS_NONE;
    int mess_id;
    string response;
    cout << "P1" << endl;
    
    if(!db->CheckUserID(args[1])) return INVALID_USER_ID;
    
    if(online_users[client_sd]->user_id == stoi(args[1])) return INVALID_USER_ID;
    
    if(online_users[client_sd]->has_input_data == false) return FILE_UNAVAILABLE + string(" 1");
    
    if(args[4] != to_string((online_users[client_sd]->input_data).size())) return FILE_UNAVAILABLE + string(" 2");
    
    cout << "P2" << endl;
    for(auto& pair : online_users)
    {
         
         if(pair.second->user_id == stoi(args[1]))
         {
             receiver_sd = pair.first;
             break;
         }
    }
    
    cout << "P3" << endl;
    if (receiver_sd != -1)
    {
    	
        online_users[client_sd]->has_data = receiver_sd;
        online_users[client_sd]->data = online_users[client_sd]->input_data;
        
        response = MESSAGE_DELIVERED;
    }
    else
    {
                
        response = MESSAGE_AWAITING;
    }
    
    
    cout << "P4" << endl;
    mess_id = db->NewMessage(username, stoi(args[1]), args[2], args[3], STATUS_AWAITING);
        
    string file_name = "/" + to_string(mess_id) + "_" + args[3];
         
    ofstream ofs(TEMP_DIR_NAME + file_name, ios::binary);
        
    ofs << online_users[client_sd]->input_data;
        
    ofs.close();
    
    if(receiver_sd != -1)
    {
        string cmd;
    
        cmd = CMD_RECV_MESS_AND_FILE;
        cmd += PARAM_SEPARATOR;
        cmd += to_string(mess_id);
        cmd += PARAM_SEPARATOR;
        cmd += online_users[client_sd]->user_name;
        cmd += PARAM_SEPARATOR;
        cmd += to_string(online_users[client_sd]->user_id);
        cmd += PARAM_SEPARATOR;
        cmd += args[2];
        cmd += PARAM_SEPARATOR;
        cmd += args[3];
        cmd += PARAM_SEPARATOR;
        cmd += args[4];
    
        send_message(receiver_sd, cmd.c_str(), cmd.size() + 1);
    }
    
    (online_users[client_sd]->input_data).clear();
    online_users[client_sd]->has_input_data = false;
        
    return response + to_string(mess_id);
}

string Controller::handle_download(vector<string>& args, int client_sd)
{
    CHECK_SESSION();
    

    uintmax_t file_size = db->GetFileSize(atoi(args[1].c_str()));
    

    if(atoi(args[2].c_str()) * PACKET_SIZE_DATA * 10>= file_size)  return INVALID_BLOCK_NUMBER;
    


    vector<Owner> Owners;
    int ownerss = 0;
    ownerss = db->GetFileOwners(atoi(args[1].c_str()), &Owners);
    

    if(ownerss == 0) return FILE_UNAVAILABLE;
    

    int receiver_sd = -1, value;
    
    for(int i = 0; i < Owners.size(); i++) 
    {
        if(Owners[i].user_id == online_users[client_sd]->user_id) continue;
        
        for(auto& pair : online_users)
    	{
         
         if(pair.second->user_id == Owners[i].user_id)
         {
             
             string cmd;
    
             cmd = CMD_UPLOAD;
             cmd += PARAM_SEPARATOR;
             cmd += to_string(online_users[client_sd]->user_id);
             cmd += PARAM_SEPARATOR;
             cmd += args[1];
             cmd += PARAM_SEPARATOR;
             cmd += Owners[i].local_file_name;
             cmd += PARAM_SEPARATOR;
             cmd += args[2];
    
             value = send_message(pair.first, cmd.c_str(), cmd.size() + 1);
             
             if(!value) return DOWNLOAD_AWAITING + args[1];
             
             break;
         }
    	}
    	
        
    }
    
    return FILE_UNAVAILABLE;
}


string Controller::handle_data(vector<string>& args, int client_sd)
{
    
    // Цикл по текущим сессиям, чтобы найти клиента (инициатора), приславшего ранее запрос "download".
    // Если он свалил, не дождавшись блока файла (прошли весь цикл и не нашли), ничего не делаем - его проблемы.
        
    for(auto& pair : online_users)
    {
         
        if(pair.second->user_id == stoi(args[1]))

         {
             
             // Когда нашли инициатора, формируем для него команду "DATA" с нужными параметрами.
             string cmd;
    
             cmd = CMD_DATA;
             cmd += PARAM_SEPARATOR;
             cmd += args[2];
             cmd += PARAM_SEPARATOR;
             cmd += args[3];
             cmd += PARAM_SEPARATOR;
             cmd += args[4];
             cmd += PARAM_SEPARATOR;
             cmd += args[5];
    
             // Но перед тем как посылать ему команду, надо проверить:
             //    1) есть ли у нас блок файла на входе по второму сокету (online_users[client_sd]->has_input_data) ?
             //    2) не равны ли нулю параметры длины и/или CRC32 в ответнм запросе "data" от владельца файла ?
             
             // Нулевая длина или нулевая CRC32 - признак ошибки на стороне клиента - владельца файла общего доступа.
             // В этом случае с помощью вызова функции send_message() передаем инициатору сообщение FILE_UNAVAILABLE.
             
             int value;
             if(!online_users[client_sd]->has_input_data) return "";
             
             if(stoi(args[5]) == 0 || stoi(args[3]) == 0){ 
                 value = send_message(pair.first, FILE_UNAVAILABLE, cmd.size() + 1);
             
                 if(!value) return "";
             
             }
             
             else{
                 // Если все ОК, передаем команду "DATA" инициатору, вызвав функцию send_message(). Проверяем ее код возврата.
             
                 value = send_message(pair.first, cmd.c_str(), cmd.size() + 1);
             
                 if(!value) return "";
             
                 // В случае ошибки ничего не делаем, а если ОК, копируем блок файла со входа на выход и устанавливаем сокет инициатора:
             
                 online_users[client_sd]->data = online_users[client_sd]->input_data;
                 online_users[client_sd]->has_data = pair.first;
             
                 // Инкремент счетчика скачиваний с помощью db->UpdateFileCounter(), хотя пока это поле в таблице файлов никак не используется.
                 db->UpdateFileCounter(stoi(args[2]));
             
                 //TODO
                 // Число скачиваний файла можно посмотреть вручную через утилиту mysql, введя запрос. Можно для этого на сервере сделать скрипт.
             
                 // В конце метода очищаем флаг налачия данных на входе: 
                 online_users[client_sd]->has_input_data = false;
             }
             
             break;
         }
    }
    	
    // Так как ответ владельцу файла общего доступа не нужен, последней строкой в методе будет:

    return "";
}



string Controller::handle_file_share(vector<string>& args, int client_sd) 
{
    CHECK_SESSION(); 
    
    pair<int,int> file = db->NewSharedFile(args[1], args[2], stoi(args[3]), stoi(args[4]), online_users[client_sd]->user_id);
    
    if (file.first <= 0)
    {
        return INTERNAL_SERVER_ERROR;
    }

    if(file.second == 0) return SUCCESFULL_SHARE + to_string(file.first);

    return SUCCESFULL_DUPLICATE + to_string(file.first);

}


string Controller::handle_file_del(string& fileID, int client_sd) 
{
    CHECK_SESSION(); 
    
    int value = db->DelSharedFile(stoi(fileID), online_users[client_sd]->user_id);
    
    if(value) return INTERNAL_SERVER_ERROR;
    
    return SUCCESFULL_REMOVE + fileID;

}








