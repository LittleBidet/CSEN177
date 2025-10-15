#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

typedef struct {
    int delay;
    const char* message;
} ThreadArgs;

void* thread_function(void* args) {
    ThreadArgs* t_args = (ThreadArgs*)args;
    int i;
    for (i = 0; i < 10; i++) {
        printf("%s displaying iteration %d\n", t_args->message, i);
        usleep(t_args->delay);
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <delay>\n", argv[0]);
        exit(1);
    }

    int n = atoi(argv[1]);
    pthread_t thread_id;

    ThreadArgs child_args;
    child_args.delay = n;
    child_args.message = "I am the new thread";

    printf("\nBefore creating thread.\n");

    if (pthread_create(&thread_id, NULL, thread_function, &child_args) != 0) {
        perror("pthread_create");
        return 1;
    }

    int i;
    for (i = 0; i < 10; i++) {
        printf("\t \t \t I am the main thread displaying iteration %d\n", i);
        usleep(n);
    }

    if (pthread_join(thread_id, NULL) != 0) {
        perror("pthread_join");
        return 1;
    }

    printf("Thread has completed.\n");

    return 0;
}