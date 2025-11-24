#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, frames;
    printf("Enter length of reference string: ");
    scanf("%d", &n);
    int ref[n];
    printf("Enter reference string:\n");
    for (int i=0;i<n;i++) scanf("%d",&ref[i]);
    printf("Enter number of frames: ");
    scanf("%d",&frames);

    int frame[frames];
    for (int i=0;i<frames;i++) frame[i] = -1;
    int front = 0, hits = 0, faults = 0;

    for (int i=0;i<n;i++) {
        int found = 0;
        for (int j=0;j<frames;j++) if (frame[j] == ref[i]) { found = 1; break;}
        if (found) hits++;
        else {
            frame[front] = ref[i];
            front = (front + 1) % frames;
            faults++;
        }
        printf("Ref %d: ", ref[i]);
        for (int j=0;j<frames;j++) 
            printf("%d ", (frame[j]==-1)?-1:frame[j]);
        printf("\n");
    }
    printf("\nTotal hits = %d\nTotal faults = %d\n", hits, faults);
    return 0;
}
