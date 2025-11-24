#include <stdio.h>
#include <stdlib.h>

int cmp(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    int n, head, dir, diskSize;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int req[n];
    printf("Enter requests: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &diskSize);

    printf("Enter direction (0 = down, 1 = up): ");
    scanf("%d", &dir);

    qsort(req, n, sizeof(int), cmp);

    int total = 0, i, idx = 0;

    while (idx < n && req[idx] < head)
        idx++;

    if (dir == 1) {
        for (i = idx; i < n; i++) {
            total += abs(head - req[i]);
            head = req[i];
            printf("Served %d\n", head);
        }
        total += abs((diskSize - 1) - head);
        head = diskSize - 1;

        for (i = idx - 1; i >= 0; i--) {
            total += abs(head - req[i]);
            head = req[i];
            printf("Served %d\n", head);
        }
        for (i = idx - 1; i >= 0; i--) {
            total += abs(head - req[i]);
            head = req[i];
            printf("Served %d\n", head);
        }

        total += head;
        head = 0;

        for (i = idx; i < n; i++) {
            total += abs(head - req[i]);
            head = req[i];
            printf("Served %d\n", head);
        }
    }

    printf("Total head movement = %d\n", total);
    return 0;
}
