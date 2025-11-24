#include <windows.h>
#include <stdio.h>

int readcount = 0;
HANDLE mutexRC;    // Semaphore to protect readcount
HANDLE db;         // Semaphore for database access

// Reader Thread Function
DWORD WINAPI reader(LPVOID id) {
    int r = (int)(intptr_t)id;

    WaitForSingleObject(mutexRC, INFINITE);
    readcount++;
    if (readcount == 1)
        WaitForSingleObject(db, INFINITE); // First reader locks the db
    ReleaseSemaphore(mutexRC, 1, NULL);

    printf("Reader %d is reading\n", r);
    Sleep(300); // Simulate reading
    printf("Reader %d finished reading\n", r);

    WaitForSingleObject(mutexRC, INFINITE);
    readcount--;
    if (readcount == 0)
        ReleaseSemaphore(db, 1, NULL); // Last reader releases the db
    ReleaseSemaphore(mutexRC, 1, NULL);

    return 0;
}

// Writer Thread Function
DWORD WINAPI writer(LPVOID id) {
    int w = (int)(intptr_t)id;

    WaitForSingleObject(db, INFINITE); // Wait to write
    printf("Writer %d is writing\n", w);
    Sleep(500); // Simulate writing
    printf("Writer %d finished writing\n", w);
    ReleaseSemaphore(db, 1, NULL); // Release db after writing

    return 0;
}

// Main Function
int main() {
    // Initialize semaphores
    mutexRC = CreateSemaphore(NULL, 1, 1, NULL);
    db = CreateSemaphore(NULL, 1, 1, NULL);

    HANDLE readers[3], writers[2];
    DWORD tid;

    // Create threads (3 readers, 2 writers)
    readers[0] = CreateThread(NULL, 0, reader, (LPVOID)1, 0, &tid);
    readers[1] = CreateThread(NULL, 0, reader, (LPVOID)2, 0, &tid);
    writers[0] = CreateThread(NULL, 0, writer, (LPVOID)1, 0, &tid);
    readers[2] = CreateThread(NULL, 0, reader, (LPVOID)3, 0, &tid);
    writers[1] = CreateThread(NULL, 0, writer, (LPVOID)2, 0, &tid);

    // Wait for all threads to complete
    HANDLE all[] = { readers[0], readers[1], readers[2], writers[0], writers[1] };
    WaitForMultipleObjects(5, all, TRUE, INFINITE);

    // Close handles
    for (int i = 0; i < 5; i++)
        CloseHandle(all[i]);
    CloseHandle(mutexRC);
    CloseHandle(db);

    printf("\nReader-Writer simulation finished successfully.\n");
    return 0;
}

