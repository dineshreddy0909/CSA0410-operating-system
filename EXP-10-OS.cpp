#include <stdio.h>
#include <string.h>

int main() {
    char message[100];

    printf("Sender Process: Enter message to send: ");
    // Using fgets() instead of gets() — safer (avoids buffer overflow)
    fgets(message, sizeof(message), stdin);

    // Remove newline character added by fgets
    message[strcspn(message, "\n")] = '\0';

    printf("\nReceiver Process: Message received: %s\n", message);
    printf("\nMessage Queue Communication (Simulation) successful!\n");

    return 0;
}

