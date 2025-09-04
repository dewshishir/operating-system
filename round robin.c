#include <stdio.h>

struct Process {
    int pid;   // Process ID
    int at;    // Arrival Time
    int bt;    // Burst Time
    int rt;    // Remaining Time
    int ct;    // Completion Time
    int tat;   // Turnaround Time
    int wt;    // Waiting Time
};

int main() {
    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", i+1);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].rt = p[i].bt;  // initially remaining time = burst time
        p[i].ct = 0;
    }

    int time = 0, completed = 0;
    float totalTAT = 0, totalWT = 0;

    // Queue simulation
    while (completed < n) {
        int doneInCycle = 0;

        for (int i = 0; i < n; i++) {
            if (p[i].rt > 0 && p[i].at <= time) {
                if (p[i].rt > tq) {
                    time += tq;
                    p[i].rt -= tq;
                } else {
                    time += p[i].rt;
                    p[i].rt = 0;
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;

                    totalTAT += p[i].tat;
                    totalWT += p[i].wt;
                    completed++;
                }
                doneInCycle = 1;
            }
        }

        // If no process executed in this cycle (idle time)
        if (doneInCycle == 0) {
            time++;
        }
    }

    // Output Table
    printf("\n-----------------------------------------------------\n");
    printf("PID\tAT\tBT\tCT\tTAT\tWT\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt,
               p[i].ct, p[i].tat, p[i].wt);
    }
    printf("-----------------------------------------------------\n");
    printf("Average TAT = %.2f\n", totalTAT/n);
    printf("Average WT  = %.2f\n", totalWT/n);

    return 0;
}
/*Enter number of processes: 4
Enter Time Quantum: 2
Enter Arrival Time and Burst Time for P1: 0 5
Enter Arrival Time and Burst Time for P2: 1 3
Enter Arrival Time and Burst Time for P3: 2 8
Enter Arrival Time and Burst Time for P4: 3 6 */