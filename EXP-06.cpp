#include <stdio.h>

int main()
{
    int at[10], bt[10], pr[10];
    int n, i, j, temp;
    int time = 0, over = 0;
    int sum_wait = 0, sum_turnaround = 0, start;
    float avgwait, avgturn;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("\nEnter Arrival Time, Burst Time and Priority for Process[%d]: ", i + 1);
        scanf("%d %d %d", &at[i], &bt[i], &pr[i]);
    }

    // Sort by arrival time first
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (at[i] > at[j])
            {
                temp = at[i]; at[i] = at[j]; at[j] = temp;
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                temp = pr[i]; pr[i] = pr[j]; pr[j] = temp;
            }
        }
    }

    printf("\n\nProcess\t|Arrival\t|Burst\t|Start\t|End\t|Waiting\t|Turnaround\n");

    // Start scheduling
    for (over = 0, time = at[0]; over < n;)
    {
        int highest = -1, high_pr = 9999;

        // find process with highest priority (smallest number)
        for (i = 0; i < n; i++)
        {
            if (at[i] <= time && bt[i] > 0 && pr[i] < high_pr)
            {
                high_pr = pr[i];
                highest = i;
            }
        }

        if (highest == -1)
        {
            time++; // no process has arrived yet
            continue;
        }

        start = time;
        time += bt[highest];

        printf("P[%d]\t|\t%d\t|\t%d\t|\t%d\t|\t%d\t|\t%d\t\t|\t%d\n",
               highest + 1, at[highest], bt[highest],
               start, time, start - at[highest], time - at[highest]);

        sum_wait += start - at[highest];
        sum_turnaround += time - at[highest];
        bt[highest] = 0; // process completed
        over++;
    }

    avgwait = (float)sum_wait / n;
    avgturn = (float)sum_turnaround / n;

    printf("\nAverage Waiting Time: %.2f", avgwait);
    printf("\nAverage Turnaround Time: %.2f\n", avgturn);

    return 0;
}

