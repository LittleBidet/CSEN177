#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_ITEMS 20

int buffer[BUFFER_SIZE];
int count = 0;  // number of items currently in the buffer
int in = 0;     // index for producer
int out = 0;    // index for consumer

pthread_mutex_t mutex;             // mutex lock for critical section
pthread_cond_t not_full;           // condition variable for "buffer not full"
pthread_cond_t not_empty;          // condition variable for "buffer not empty"

void *producer(void *arg);
void *consumer(void *arg);

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize mutex and condition variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);

    // Create threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);

    printf("Finished\n");
    return 0;
}

// Producer thread function
void *producer(void *arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        int item = rand() % 100;  // produce an item

        pthread_mutex_lock(&mutex);

        // If buffer is full, wait until consumer signals space
        while (count == BUFFER_SIZE) {
            printf("buffer full\n");
            pthread_cond_wait(&not_full, &mutex);
        }

        // Add item to buffer
        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        count++;

        printf("Producer produced: %d (buffer count = %d)\n", item, count);

        // Signal consumer that buffer is not empty
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);

        sleep(rand() % 2); // simulate production time
    }

    pthread_exit(0);
}

// Consumer thread function
void *consumer(void *arg) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        pthread_mutex_lock(&mutex);

        // If buffer is empty, wait until producer signals
        while (count == 0) {
            printf("buffer empty\n");
            pthread_cond_wait(&not_empty, &mutex);
        }

        // Remove item from buffer
        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        count--;

        printf("Consumer consumed: %d (buffer count = %d)\n", item, count);

        // Signal producer that buffer is not full
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);

        sleep(rand() % 2); // simulate consumption time
    }

    pthread_exit(0);
}
