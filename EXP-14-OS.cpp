#include <stdio.h>
#include <string.h>

int main() {
    char files[10][10], name[10];
    int n = 0, choice, i;

    while (1) {
        printf("\n1. Create  2. Delete  3. Search  4. Display  5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // Create a file
            if (n >= 10) {
                printf("File limit reached! Cannot create more files.\n");
                continue;
            }
            printf("Enter file name: ");
            scanf("%s", files[n++]);
            printf("File created successfully.\n");
        }

        else if (choice == 2) {
            // Delete a file
            printf("Enter file name to delete: ");
            scanf("%s", name);
            int found = 0;
            for (i = 0; i < n; i++) {
                if (strcmp(name, files[i]) == 0) {
                    found = 1;
                    for (int j = i; j < n - 1; j++)
                        strcpy(files[j], files[j + 1]);
                    n--;
                    printf("File deleted successfully.\n");
                    break;
                }
            }
            if (!found)
                printf("File not found.\n");
        }

        else if (choice == 3) {
            // Search a file
            printf("Enter file name to search: ");
            scanf("%s", name);
            int found = 0;
            for (i = 0; i < n; i++) {
                if (strcmp(name, files[i]) == 0) {
                    found = 1;
                    break;
                }
            }
            if (found)
                printf("File found.\n");
            else
                printf("File not found.\n");
        }

        else if (choice == 4) {
            // Display files
            if (n == 0)
                printf("No files present.\n");
            else {
                printf("Files present:\n");
                for (i = 0; i < n; i++)
                    printf("%d. %s\n", i + 1, files[i]);
            }
        }

        else if (choice == 5) {
            printf("Exiting program...\n");
            break;
        }

        else {
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

