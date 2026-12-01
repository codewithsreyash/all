#include <iostream>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
using namespace std;

int main()
{
    int pipe1[2];
    int pipe2[2];
    pid_t pid;
    char child_msg[] = "Hello Parent, data sent from Child";
    char parent_msg[] = "Hello Child, data sent from Parent";
    char buffer[100];

    if (pipe(pipe1) == -1 || pipe(pipe2) == -1)
    {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0)
    {
        close(pipe1[0]);
        close(pipe2[1]);

        write(pipe1[1], child_msg, strlen(child_msg) + 1);

        read(pipe2[0], buffer, sizeof(buffer));
        cout << "Child received: " << buffer << endl;

        close(pipe1[1]);
        close(pipe2[0]);

        exit(0);
    }
    else
    {
        close(pipe1[1]);
        close(pipe2[0]);

        read(pipe1[0], buffer, sizeof(buffer));
        cout << "Parent received: " << buffer << endl;

        write(pipe2[1], parent_msg, strlen(parent_msg) + 1);

        close(pipe1[0]);
        close(pipe2[1]);

        wait(NULL);
        cout << "Parent: Child process terminated." << endl;
    }

    return 0;
}
