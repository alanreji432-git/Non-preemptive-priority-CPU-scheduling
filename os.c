#include <stdio.h>
#include <string.h>

struct process
{
    char pid[10];
    int at, bt, pr;
    int ct, wt, tat, done;
};

int main()
{
    int n, time = 0, completed = 0;
    struct process p[20];
    int i, idx;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        scanf("%s %d %d %d", p[i].pid, &p[i].at, &p[i].bt, &p[i].pr);
        p[i].done = 0;
    }

    while(completed < n)
    {
        idx = -1;

        for(i = 0; i < n; i++)
        {
            if(p[i].at <= time && p[i].done == 0)
            {
                if(idx == -1 || p[i].pr > p[idx].pr)
                    idx = i;
            }
        }

        if(idx != -1)
        {
            time += p[idx].bt;
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].done = 1;
            completed++;
        }
        else
        {
            time++;
        }
    }

    float avgwt = 0, avgtat = 0;

    printf("\nPID\tAT\tBT\tPR\tCT\tWT\tTAT\n");

    for(i = 0; i < n; i++)
    {
        printf("%s\t%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i].pid, p[i].at, p[i].bt, p[i].pr, p[i].ct, p[i].wt, p[i].tat);

        avgwt += p[i].wt;
        avgtat += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f", avgwt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgtat / n);

    return 0;
}