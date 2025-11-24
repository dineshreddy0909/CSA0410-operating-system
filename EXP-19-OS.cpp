#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>   // POSIX thread library

pthread_mutex_t lock;  // Mutex declaration
int counter = 0;       // Shared resource

// Thread function
void* process(void* arg) {
    // Lock the critical section
    pthread_mutex_lock(&lock);
    
    int i = ++counter;
    printf("Process %d is in critical section\n", i);
    
    // Unlock after critical section
    pthread_mutex_unlock(&lock);
    
    return NULL;
}

// Main function
int main() {
    pthread_t t1, t2, t3;

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create threads
    pthread_create(&t1, NULL, process, NULL);
    pthread_create(&t2, NULL, process, NULL);
    pthread_create(&t3, NULL, process, NULL);

    // Wait for threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&lock);

    printf("\nAll processes finished execution successfully.\n");

    return 0;
}

