#include <stdio.h>      /* printf, stderr */
#include <sys/types.h>  /* pid_t */
#include <unistd.h>     /* fork, usleep */
#include <stdlib.h>     /* atoi, exit */
#include <errno.h>      /* errno */
#include <sys/wait.h>   /* wait */

int main(int argc, char *argv[]) {
    pid_t pid;
    int i;
    int delays[5]; 

    // Ensure 5 delay arguments are provided
    if (argc != 6) {
        printf("Usage: %s <delay1> <delay2> <delay3> <delay4> <delay5>\n", argv[0]);
        exit(0);
    }

    // Converts command-line arguments to integers
    for (i = 0; i < 5; i++) {
        delays[i] = atoi(argv[i + 1]);
    }

    printf("\nBefore forking.\n\n");

    //Create Child 1
    pid = fork();
    if (pid < 0) {
        fprintf(stderr, "can't fork, error %d\n", errno);
        exit(1);
    }
    if (pid == 0) {
        for (i = 0; i < 10; i++) {
            printf("I am Child 1, displaying iteration %d\n", i);
            usleep(delays[1]);
        }
        exit(0);
    }

    // Create Child 2 
    pid = fork();
    if (pid < 0) {
        fprintf(stderr, "can't fork, error %d\n", errno);
        exit(1);
    }
    if (pid == 0) {
        for (i = 0; i < 10; i++) {
            printf("\tI am Child 2, displaying iteration %d\n", i);
            usleep(delays[2]);
        }
        exit(0);
    }

    //Create Child 3
    pid = fork();
    if (pid < 0) {
        fprintf(stderr, "can't fork, error %d\n", errno);
        exit(1);
    }
    if (pid == 0) {
        for (i = 0; i < 10; i++) {
            printf("\t\tI am Child 3, displaying iteration %d\n", i);
            usleep(delays[3]);
        }
        exit(0);
    }

    // Create Child 4
    pid = fork();
    if (pid < 0) {
        fprintf(stderr, "can't fork, error %d\n", errno);
        exit(1);
    }
    if (pid == 0) {

        for (i = 0; i < 10; i++) {
            printf("\t\t\tI am Child 4, displaying iteration %d\n", i);
            usleep(delays[4]);
        }
        exit(0);
    }


    // Parent
    for (i = 0; i < 10; i++) {
        printf("\t\t\t\tI am the Parent Process, displaying iteration %d\n", i);
        usleep(delays[0]);
    }

    // Wait for all 4 children to terminate
    for (i = 0; i < 4; i++) {
        wait(NULL);
    }

    printf("\nAll child processes have finished.\n");

    return 0;
}
