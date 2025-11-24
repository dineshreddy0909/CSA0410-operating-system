#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>  /
#include <errno.h>   

int main(int argc, char *argv[]) {
    struct dirent *de; 
    DIR *dr;              

    if (argc == 1) {
        dr = opendir(".");
    } else {
        dr = opendir(argv[1]);
    }

    if (dr == NULL) {
        perror("Error opening directory");
        return EXIT_FAILURE;
    }

    printf("\nContents of directory:\n");
    printf("----------------------\n");

    while ((de = readdir(dr)) != NULL) {
        if (de->d_name[0] != '.')
            printf("%s\n", de->d_name);
    }

    closedir(dr);
    return 0;
}
