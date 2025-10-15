#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fds[2];

    if (pipe(fds) == -1) {
        perror("pipe");
        exit(1);
    }

    if (fork() == 0) {
        dup2(fds[1], 1);
        close(fds[0]);
        close(fds[1]);
        execlp("cat", "cat", "/etc/passwd", NULL);
        perror("execlp cat");
        exit(1);
    } 
    
    if (fork() == 0) {
        dup2(fds[0], 0);
        close(fds[1]);
        close(fds[0]);
        execlp("grep", "grep", "root", NULL);
        perror("execlp grep");
        exit(1);
    } 
    
    close(fds[0]);
    close(fds[1]);

    wait(0);
    wait(0);

    return 0;
}

