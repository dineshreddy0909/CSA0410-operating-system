#include <stdio.h>

int main() {
    int b[10], p[10], nb, np, i, j;
    int alloc[10];

    printf("Enter number of blocks: ");
    scanf("%d", &nb);
    printf("Enter size of each block:\n");
    for (i = 0; i < nb; i++)
        scanf("%d", &b[i]);

    printf("Enter number of processes: ");
    scanf("%d", &np);
    printf("Enter size of each process:\n");
    for (i = 0; i < np; i++)
        scanf("%d", &p[i]);

    // Initialize allocation
    for (i = 0; i < np; i++)
        alloc[i] = -1;

    // Worst-Fit allocation
    for (i = 0; i < np; i++) {
        int worst = -1;
        for (j = 0; j < nb; j++) {
            if (b[j] >= p[i]) {
                if (worst == -1 || b[j] > b[worst])
                    worst = j;
            }
        }
        if (worst != -1) {
            alloc[i] = worst;
            b[worst] -= p[i];
        }
    }

    printf("\nProcess\tSize\tBlock\n");
    for (i = 0; i < np; i++) {
        if (alloc[i] != -1)
            printf("%d\t%d\t%d\n", i + 1, p[i], alloc[i] + 1);
        else
            printf("%d\t%d\tNot Allocated\n", i + 1, p[i]);
    }

    return 0;
}
