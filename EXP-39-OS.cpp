#include <stdio.h>
#include <stdlib.h>

int cmp(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    int n, head, diskSize;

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

    qsort(req, n, sizeof(int), cmp);

    int total = 0;
    int idx = 0;

    while (idx < n && req[idx] < head)
        idx++;

    printf("\nOrder of service:\n");

    for (int i = idx; i < n; i++) {
        total += abs(head - req[i]);
        head = req[i];
        printf("Served %d\n", head);
    }
    total += (diskSize - 1 - head);
    head = 0;  

    for (int i = 0; i < idx; i++) {
        total += abs(head - req[i]);
        head = req[i];
        printf("Served %d\n", head);
    }

    printf("\nTotal head movement = %d\n", total);
    return 0;
}
