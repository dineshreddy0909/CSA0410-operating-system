#include <stdio.h>
#include <stdlib.h>

// Global variables
int mutex = 1, full = 0, empty = 3, x = 0;

// Semaphore wait and signal operations
int wait(int s) { return (--s); }
int signal(int s) { return (++s); }

// Producer function
void producer() {
    mutex = wait(mutex);
    full = signal(full);
    empty = wait(empty);
    x++;
    printf("Producer produced item %d\n", x);
    mutex = signal(mutex);
}

// Consumer function
void consumer() {
    mutex = wait(mutex);
    full = wait(full);
    empty = signal(empty);
    printf("Consumer consumed item %d\n", x);
    x--;
    mutex = signal(mutex);
}

// Main function
int main() {
    int n;

    printf("Producer-Consumer Problem Simulation\n");
    printf("------------------------------------\n");
    printf("1. Produce\n2. Consume\n3. Exit\n");

    while (1) {
        printf("\nEnter your choice: ");
        scanf("%d", &n);

        switch (n) {
            case 1:
                if (mutex == 1 && empty != 0)
                    producer();
                else
                    printf("Buffer is full! Producer must wait.\n");
                break;

            case 2:
                if (mutex == 1 && full != 0)
                    consumer();
                else
                    printf("Buffer is empty! Consumer must wait.\n");
                break;

            case 3:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

