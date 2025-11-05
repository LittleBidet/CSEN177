#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
void *go(void *);
#define NTHREADS 20
pthread_t threads[NTHREADS];
int main() {
int i;
for (i = 0; i < NTHREADS; i++)
pthread_create(&threads[i], NULL, go, (void *)(size_t)i);
printf("Main thread done.\n");
return 0;
}
void *go(void *arg) {
printf("Hello from thread %d with iteration %d\n", (int)(unsigned
long)pthread_self(), (int)(unsigned long)(size_t *)arg);
sleep(15);
pthread_exit(0);
}
//20 threads complete the go function
//However, each thread is interrrupted by main and couldn't sleep the full amount since main returns before they finish sleeping.
//Step 2: In the go function, the argument is a per thread variable since its defined within the function. However, it points to a shared state variable
        //Stored in the thread's stack
//Step 3: This is a shared state variable since every thread points to it
        //Stored in Main's stack