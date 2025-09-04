#include <stdio.h>

typedef struct {
    int pid, at, bt, wt, tat, ct, done;
} Process;

int main() {
    int n, i, time = 0, completed = 0, min_index;
    float twt = 0, ttat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    Process p[n];

    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("AT & BT of P%d: ", i + 1);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].done = 0;
    }

    while (completed < n) {
        min_index = -1;
        int min_bt = 1e9;

        // find process with shortest burst among arrived
        for (i = 0; i < n; i++) {
            if (!p[i].done && p[i].at <= time && p[i].bt < min_bt) {
                min_bt = p[i].bt;
                min_index = i;
            }
        }

        if (min_index == -1) {
            time++; // idle CPU
            continue;
        }

        time += p[min_index].bt;
        p[min_index].ct = time;
        p[min_index].tat = p[min_index].ct - p[min_index].at;
        p[min_index].wt  = p[min_index].tat - p[min_index].bt;
        p[min_index].done = 1;
        completed++;

        twt  += p[min_index].wt;
        ttat += p[min_index].tat;
    }

    printf("\nPID\tAT\tBT\tCT\tWT\tTAT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].wt, p[i].tat);

    printf("\nAvg WT = %.2f\nAvg TAT = %.2f\n", twt / n, ttat / n);
    return 0;
}

