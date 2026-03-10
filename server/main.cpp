#include <iostream>
#include <sys/wait.h>
#include <signal.h>

#include "data_base.h"
#include "server.h"

#define DEFAULT_TCP_PORT 8000

void handle_sigchld(int sig)
{
    int old_errno = errno;

    while (waitpid(-1, nullptr, WNOHANG) > 0);
    errno = old_errno;
}

int main(int argc, char* argv[])
{
    struct sigaction sa;

    sa.sa_handler = handle_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;

    if (sigaction(SIGCHLD, &sa, nullptr) == -1)
    {
        cout << "Set sigaction error!" << endl;
        return 1;
    }

    int port = DEFAULT_TCP_PORT;

    if (argc > 1)
    {
        port = atoi(argv[1]);
    }

    DataBase db;

    if (db.IsConnect() == false)
    {
        cout << "Database connection error!" << endl;
        return 1;
    }

    Server server(port, &db);

    server.run();
    return 0;
}
