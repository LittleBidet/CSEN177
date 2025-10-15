#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <string.h>

#define SHM_SIZE 1024

struct shared_data {
    int ready;
    char text[SHM_SIZE - sizeof(int)];
};

int main() {
    int shmid;
    key_t key = 1234;
    struct shared_data *shm_ptr;

    if ((shmid = shmget(key, sizeof(struct shared_data), IPC_CREAT | 0666)) < 0) {
        perror("shmget");
        exit(1);
    }

    if ((shm_ptr = shmat(shmid, NULL, 0)) == (struct shared_data *) -1) {
        perror("shmat");
        exit(1);
    }

    shm_ptr->ready = 0;
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        shmctl(shmid, IPC_RMID, NULL);
        exit(1);
    }

    if (pid > 0) { // Producer (Parent)
        strncpy(shm_ptr->text, "Hello from shared memory!", sizeof(shm_ptr->text));
        shm_ptr->ready = 1;
        
        wait(NULL);

        shmdt(shm_ptr);
        shmctl(shmid, IPC_RMID, NULL);
    } else { // Consumer (Child)
        while (shm_ptr->ready == 0) {
            sleep(1);
        }

        printf("Received: '%s'\n", shm_ptr->text);
        shmdt(shm_ptr);
        exit(0);
    }

    return 0;
}

