#include <windows.h>
#include <stdio.h>

#define N 2   // Number of philosophers and chopsticks

HANDLE chopstick[N];

// Thread function for each philosopher
DWORD WINAPI philosopher(LPVOID num) {
    int id = (int)(intptr_t)num;

    for (int i = 0; i < 3; i++) {  // Repeat 3 eating cycles
        printf("Philosopher %d is thinking\n", id + 1);
        Sleep(500);

        // Pick up chopsticks (wait on semaphores)
        WaitForSingleObject(chopstick[id], INFINITE);
        WaitForSingleObject(chopstick[(id + 1) % N], INFINITE);

        printf("Philosopher %d is eating\n", id + 1);
        Sleep(500);

        // Release chopsticks (signal semaphores)
        ReleaseSemaphore(chopstick[id], 1, NULL);
        ReleaseSemaphore(chopstick[(id + 1) % N], 1, NULL);

        printf("Philosopher %d finished eating\n", id + 1);
        Sleep(500);
    }

    return 0;
}

int main() {
    HANDLE threads[N];
    DWORD threadID[N];

    // Create semaphores (chopsticks)
    for (int i = 0; i < N; i++) {
        chopstick[i] = CreateSemaphore(NULL, 1, 1, NULL);
        if (chopstick[i] == NULL) {
            printf("Failed to create semaphore %d\n", i);
            return 1;
        }
    }

    printf("Dining Philosophers Problem (%d Philosophers)\n\n", N);

    // Create threads (philosophers)
    for (int i = 0; i < N; i++) {
        threads[i] = CreateThread(NULL, 0, philosopher, (LPVOID)(intptr_t)i, 0, &threadID[i]);
        if (threads[i] == NULL) {
            printf("Failed to create thread %d\n", i);
            return 1;
        }
    }

    // Wait for all philosophers to finish
    WaitForMultipleObjects(N, threads, TRUE, INFINITE);

    // Close handles
    for (int i = 0; i < N; i++) {
        CloseHandle(chopstick[i]);
        CloseHandle(threads[i]);
    }

    printf("\nSimulation finished.\n");
    return 0;
}

