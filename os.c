#include <stdio.h>
#include <string.h>

struct process
{
    char pid[5];
    int at, bt, pr;
    int remaining_bt;
    int ct, wt, tat;
};

int main()
{
    int n, time = 0, completed = 0, highest;
    float avg_wt = 0, avg_tat = 0;

    struct process p[20];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++)
    {
        printf("Enter PID AT BT PR: ");
        scanf("%s %d %d %d", p[i].pid, &p[i].at, &p[i].bt, &p[i].pr);
        p[i].remaining_bt = p[i].bt;
    }

    while(completed < n)
    {
        highest = -1;

        for(int i = 0; i < n; i++)
        {
            if(p[i].at <= time && p[i].remaining_bt > 0)
            {
                if(highest == -1 || p[i].pr > p[highest].pr)
                {
                    highest = i;
                }
            }
        }

        if(highest == -1)
        {
            time++;
            continue;
        }

        p[highest].remaining_bt--;
        time++;

        if(p[highest].remaining_bt == 0)
        {
            completed++;
            p[highest].ct = time;
            p[highest].tat = p[highest].ct - p[highest].at;
            p[highest].wt = p[highest].tat - p[highest].bt;

            avg_wt += p[highest].wt;
            avg_tat += p[highest].tat;
        }
    }

    printf("\nWaiting Time:\n");
    for(int i = 0; i < n; i++)
        printf("%s %d\n", p[i].pid, p[i].wt);

    printf("\nTurnaround Time:\n");
    for(int i = 0; i < n; i++)
        printf("%s %d\n", p[i].pid, p[i].tat);

    printf("\nAverage Waiting Time: %.2f", avg_wt/n);
    printf("\nAverage Turnaround Time: %.2f\n", avg_tat/n);

    return 0;
}