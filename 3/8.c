#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *go(void *);
#define NTHREADS 10
pthread_t threads[NTHREADS];

int main() {
    int i;
    int argument[NTHREADS];

    for (i = 0; i < NTHREADS; i++) {
        argument[i] = i;
        pthread_create(&threads[i], NULL, go, &argument[i]);
    }

    for (i = 0; i < NTHREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread with index %d has finished\n", i);
    }

    printf("Main thread done.\n");
    return 0;
}

void *go(void *arg) {
    int iteration = *(int *)arg; 
    
    printf("Hello from thread %lu, my iteration value was %d\n", 
           (unsigned long)pthread_self(), iteration);
    return 0;
}
//The fix was that the variable was being overwritten so to fix this, we gave each thread its own variable