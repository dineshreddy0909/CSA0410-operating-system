#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* thread_function(void* arg) {
    printf("Thread started. Thread ID: %lu\n", (unsigned long)pthread_self());

    static char message[] = "Thread finished successfully!";
    pthread_exit((void*)message); 
}

int main() {
    pthread_t thread1, thread2;
    void *status;

    if (pthread_create(&thread1, NULL, thread_function, NULL) != 0) {
        printf("Error: Unable to create thread1\n");
        return 1;
    }

    if (pthread_create(&thread2, NULL, thread_function, NULL) != 0) {
        printf("Error: Unable to create thread2\n");
        return 1;
    }

    if (pthread_equal(thread1, thread2))
        printf("Threads are equal\n");
    else
        printf("Threads are NOT equal\n");

    pthread_join(thread1, &status);
    printf("Thread1 exited with message: %s\n", (char*)status);

    pthread_join(thread2, &status);
    printf("Thread2 exited with message: %s\n", (char*)status);

    printf("Main thread exiting...\n");
    pthread_exit(NULL);
}
