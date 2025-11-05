#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <string.h>

#define SHM_SIZE 1024

struct sharedData {
    int ready;
    char text[SHM_SIZE - sizeof(int)];
};

int main() {
    int shmID;
    key_t key = 1234;
    struct sharedData *shmPointer;

    if ((shmID = shmget(key, sizeof(struct sharedData), IPC_CREAT | 0666)) < 0) {
        exit(0);
    }

    if ((shmPointer = shmat(shmID, NULL, 0)) == (struct sharedData *) -1) {
        exit(0);
    }

    shmPointer->ready = 0;
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        shmctl(shmID, IPC_RMID, NULL);
        exit(0);
    }

    if (pid > 0) { // Parent
        strncpy(shmPointer->text, "Hello from shared memory!", sizeof(shmPointer->text));
        shmPointer->ready = 1;
        
        wait(NULL);

        shmdt(shmPointer);
        shmctl(shmID, IPC_RMID, NULL);
    } else { // Child
        while (shmPointer->ready == 0) {
            sleep(1);
        }

        printf("Received: '%s'\n", shmPointer->text);
        shmdt(shmPointer);
        exit(0);
    }

    return 0;
}

