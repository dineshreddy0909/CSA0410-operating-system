#include <stdio.h>
int main() {
    FILE *fp;
    char filename[50], ch;
    long size;
    printf("Enter file name: ");
    scanf("%s", filename);
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    fprintf(fp, "Hello from OS EXP25!");
    fclose(fp);
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file for reading!\n");
        return 1;
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);
    printf("\nFile Size: %ld bytes\n", size);
    printf("File Content: ");
    while ((ch = fgetc(fp)) != EOF)
        putchar(ch);
    printf("\n");
    fclose(fp);
    return 0;
}
