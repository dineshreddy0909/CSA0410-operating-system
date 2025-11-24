#include <stdio.h>
#include <string.h>

struct File {
    char name[20];
};

struct Directory {
    char name[20];
    struct File files[10];
    int fileCount;
};

int main() {
    struct Directory dir[5];
    int dirCount = 0, choice;
    char dname[20], fname[20];
    int i, j, found;

    while (1) {
        printf("\n1. Create Directory");
        printf("\n2. Create File");
        printf("\n3. Display");
        printf("\n4. Search File");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // Create Directory
            if (dirCount >= 5) {
                printf("Directory limit reached!\n");
                continue;
            }
            printf("Enter directory name: ");
            scanf("%s", dir[dirCount].name);
            dir[dirCount].fileCount = 0;
            dirCount++;
            printf("Directory created successfully.\n");
        }

        else if (choice == 2) {
            // Create File inside Directory
            printf("Enter directory name: ");
            scanf("%s", dname);
            found = 0;
            for (i = 0; i < dirCount; i++) {
                if (strcmp(dname, dir[i].name) == 0) {
                    if (dir[i].fileCount >= 10) {
                        printf("File limit reached in this directory!\n");
                        found = 1;
                        break;
                    }
                    printf("Enter file name: ");
                    scanf("%s", dir[i].files[dir[i].fileCount++].name);
                    printf("File created successfully in directory '%s'.\n", dname);
                    found = 1;
                    break;
                }
            }
            if (!found)
                printf("Directory not found.\n");
        }

        else if (choice == 3) {
            // Display all directories and files
            if (dirCount == 0) {
                printf("No directories available.\n");
            } else {
                for (i = 0; i < dirCount; i++) {
                    printf("\nDirectory: %s\n", dir[i].name);
                    if (dir[i].fileCount == 0)
                        printf("  (No files)\n");
                    else {
                        for (j = 0; j < dir[i].fileCount; j++)
                            printf("  %s\n", dir[i].files[j].name);
                    }
                }
            }
        }

        else if (choice == 4) {
            // Search for a file
            printf("Enter file name to search: ");
            scanf("%s", fname);
            found = 0;
            for (i = 0; i < dirCount; i++) {
                for (j = 0; j < dir[i].fileCount; j++) {
                    if (strcmp(fname, dir[i].files[j].name) == 0) {
                        printf("File '%s' found in directory: %s\n", fname, dir[i].name);
                        found = 1;
                    }
                }
            }
            if (!found)
                printf("File not found.\n");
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

