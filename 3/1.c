#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
//creates the pipe with [0] for the read end and [1] for the write end
    int fds[2];
    pipe(fds);

    if (fork() == 0) {
        dup2(fds[0], 0);
        close(fds[1]);
        execlp("more", "more", NULL);
    } 
    else if (fork() == 0) {
        dup2(fds[1], 1);
        close(fds[0]);
        //modified to pass the -l option to ls
        execlp("ls", "ls", "-l", NULL);
        //execlp("ls", "ls", NULL);
    } 
    else {
        //closes both ends of the pipe
        close(fds[0]);
        close(fds[1]);
        //waits till both children finish
        wait(0);
        wait(0);
    }

    return 0;
}