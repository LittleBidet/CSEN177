#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

int main() {
    pid_t pid;

    printf("Before forking.\n");
    pid = fork();

    if (pid < 0) {
        fprintf(stderr, "can't fork, error %d\n", errno);
        exit(1);
    }

    if (pid == 0) {
        // Child process
        printf("I am the child process, executing ls.\n");
        execlp("/bin/ls", "ls", 0);
        exit(1);
    } else {
        // Parent process
        printf("I am the parent, waiting for the child to complete...\n");
        wait(0);
        printf("Child has completed the task!\n");
        exit(0);
    }
    return 0;
}