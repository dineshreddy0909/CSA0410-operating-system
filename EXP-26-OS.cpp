#include <stdio.h>
#include <stdlib.h>
int main() {
    FILE *fp;
    fp = fopen("sample.txt", "w");
    if (fp == NULL) {
        printf("Error creating file!\n");
        exit(1);
    }
    fprintf(fp, "This is Experiment 26 file management demo.\n");
    fclose(fp);
    printf("File 'sample.txt' created successfully.\n");
    if (rename("sample.txt", "renamed.txt") == 0)
        printf("File renamed to 'renamed.txt'.\n");
    else
        printf("Error renaming file.\n");
    if (remove("renamed.txt") == 0)
        printf("File 'renamed.txt' deleted successfully.\n");
    else
        printf("Error deleting file.\n");
    return 0;
}
