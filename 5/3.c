//Shared data: 2 condition variables, called full and empty, and a mutex lock, called mutex.
//Same pool of n<10 buffers, but no need to initialize full, empty, and mutex to specific values.
//Producer thread
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 5     // buffer size (n < 10)
#define NUM_ITEMS 20      // total items to produce/consume

int buffer[BUFFER_SIZE];
int in = 0;   // index for producer
int out = 0;  // index for consumer

// Declare semaphores
sem_t empty;  // counts empty slots
sem_t full;   // counts filled slots
sem_t mutex;  // ensures mutual exclusion

// Function prototypes
void *producer(void *arg);
void *consumer(void *arg);

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize semaphores
    sem_init(&empty, 0, BUFFER_SIZE);  // initially all slots are empty
    sem_init(&full, 0, 0);             // initially no full slots
    sem_init(&mutex, 0, 1);            // mutual exclusion semaphore

    // Create threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Destroy semaphores
    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    printf("Finished\n");
    return 0;
}

// Producer function
void *producer(void *arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = rand() % 100;  // produce an item

        sem_wait(&empty); // wait for at least one empty slot
        sem_wait(&mutex); // enter critical section

        buffer[in] = item;
        printf("Producer produced: %d to buffer[%d]\n", item, in);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex); // leave critical section
        sem_post(&full);  // increment count of full slots

        sleep(rand() % 2); // simulate production time
    }
    pthread_exit(0);
}

// Consumer function
void *consumer(void *arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        sem_wait(&full);  // wait for at least one full slot
        sem_wait(&mutex); // enter critical section

        int item = buffer[out];
        printf("Consumer consumed: %d from buffer[%d]\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex); // leave critical section
        sem_post(&empty); // increment count of empty slots

        sleep(rand() % 2); // simulate consumption time
    }
    pthread_exit(0);
}
