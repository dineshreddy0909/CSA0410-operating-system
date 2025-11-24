#include <stdio.h>
#include <stdlib.h>
int main() {
    FILE *fp;
    char data[100];
    fp = fopen("demo.txt", "w");
    if (fp == NULL) {
        printf("Error creating file!\n");
        exit(1);
    }
    printf("Enter text to write into file: ");
    fflush(stdin);
    gets(data);
    fputs(data, fp);
    fclose(fp);
    printf("File written successfully.\n");
    fp = fopen("demo.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }
    printf("\nFile Content:\n");
    while (fgets(data, sizeof(data), fp))
        printf("%s", data);

    fclose(fp);
    return 0;
}
