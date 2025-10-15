#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *go(void *);
#define NTHREADS 10
pthread_t threads[NTHREADS];

int main() {
    int i;
    int thread_args[NTHREADS];

    for (i = 0; i < NTHREADS; i++) {
        thread_args[i] = i;
        pthread_create(&threads[i], NULL, go, &thread_args[i]);
    }

    for (i = 0; i < NTHREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread with index %d has finished\n", i);
    }

    printf("Main thread done.\n");
    return 0;
}

void *go(void *arg) {
    // Dereference pointer so we can get a unique integer
    int my_iteration_value = *(int *)arg; 
    
    printf("Hello from thread %lu, my iteration value was %d\n", 
           (unsigned long)pthread_self(), my_iteration_value);
           
    return 0;
}
//The fix was that the variable was being overwritten so to fix this, we gave each thread its own variable