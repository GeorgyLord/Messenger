#include <iostream>
#include <sys/wait.h>
#include <signal.h>

#include "server.h"

#define CONFIG_FILE "config.json"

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
        std::cout << "Set sigaction error!" << std::endl;
        return 1;
    }

    const char* cfg = CONFIG_FILE;

    if (argc > 1) cfg = argv[1];

    Server(cfg).run();
    return 0;
}
