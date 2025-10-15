#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int fds[2];
    char buffer[100];
    
    if (pipe(fds) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) { // Producer (Child)
        close(fds[0]);
        
        char* messages[] = {"Message 1", "Message 2", "Message 3"};
        for (int i = 0; i < 3; i++) {
            write(fds[1], messages[i], strlen(messages[i]) + 1);
        }

        close(fds[1]);
        exit(0);
    } else { // Consumer (Parent)
        close(fds[1]);

        while (read(fds[0], buffer, sizeof(buffer)) > 0) {
            printf("Received: '%s'\n", buffer);
        }

        close(fds[0]);
        wait(NULL);
    }

    return 0;
}