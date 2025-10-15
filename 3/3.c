/*Sample C program for Lab 3*/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

// main
int main(int argc, char *argv[]) {
    int fds[2];
    char buff[60];
    int count;
    int i;
    
    pipe(fds);
    
    if (fork() == 0) {
        // ls Process
        printf("\nls on the upstream end of the pipe -> %d arguments \n", argc);
        dup2(fds[1], 1);
        close(fds[0]); // Close the read end
        execlp("ls", "ls", (char *) NULL);

        perror("execlp failed");
        exit(1);
    } 
    else if (fork() == 0) {
        // Reader Process
        printf("\nReader on the downstream end of the pipe \n");
        close(fds[1]); // Close the write end
        while ((count = read(fds[0], buff, 60)) > 0) {
            for (i = 0; i < count; i++) {
                write(1, buff + i, 1);
                write(1, " ", 1);
            }
            printf("\n");
        }
        exit(0);
    } 
    else {
        // Parent Process
        close(fds[0]);
        close(fds[1]);
        wait(0);
        wait(0);
    }
    
    return 0;
}

