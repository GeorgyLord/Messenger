#include <sys/wait.h>
#include <signal.h>

#include "data_base.h"
#include "server.h"

void handle_sigchld(int sig)
{
    int old_errno = errno;

    while (waitpid(-1, nullptr, WNOHANG) > 0);
    errno = old_errno;
}

static void daemonize(void)
{
	pid_t pid = fork();

	if (pid < 0) {
		exit(EXIT_FAILURE);
	}

	if (pid > 0) {
		exit(EXIT_SUCCESS);
	}

	if (setsid() < 0) {
		exit(EXIT_FAILURE);
	}

	pid = fork();

	if (pid < 0) {
		exit(EXIT_FAILURE);
	}

	if (pid > 0) {
		exit(EXIT_SUCCESS);
	}

	if (chdir("/") < 0) {
		exit(EXIT_FAILURE);
	}

	umask(0);
	close(STDIN_FILENO);
	close(STDOUT_FILENO);
	close(STDERR_FILENO);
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
    
    //daemonize();
    Server server(port, &db);

    server.create_tmp_dir(TEMP_DIR_NAME);
    server.run();
    return 0;
}
