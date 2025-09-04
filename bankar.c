#include <stdio.h>

int main() {
    int n, r, i, j, k;

    // Take input for processes and resources
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter the number of resources: ");
    scanf("%d", &r);

    int alloc[n][r], max[n][r], avail[r];
    int f[n], ans[n], ind = 0;

    // Input Allocation Matrix
    printf("\nEnter Allocation Matrix (%d x %d):\n", n, r);
    for (i = 0; i < n; i++) {
        for (j = 0; j < r; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    // Input Max Matrix
    printf("\nEnter Max Matrix (%d x %d):\n", n, r);
    for (i = 0; i < n; i++) {
        for (j = 0; j < r; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    // Input Available Resources
    printf("\nEnter Available Resources (%d):\n", r);
    for (i = 0; i < r; i++) {
        scanf("%d", &avail[i]);
    }

    // Initialize finish array
    for (k = 0; k < n; k++) {
        f[k] = 0;
    }

    // Calculate Need Matrix
    int need[n][r];
    for (i = 0; i < n; i++) {
        for (j = 0; j < r; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    int y = 0;
    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            if (f[i] == 0) {
                int flag = 0;
                for (j = 0; j < r; j++) {
                    if (need[i][j] > avail[j]) {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0) {
                    ans[ind++] = i;
                    for (y = 0; y < r; y++)
                        avail[y] += alloc[i][y];
                    f[i] = 1;
                }
            }
        }
    }

    // Check if system is in safe state
    int safe = 1;
    for (i = 0; i < n; i++) {
        if (f[i] == 0) {
            safe = 0;
            break;
        }
    }

    if (safe) {
        printf("\nThe SAFE Sequence is:\n");
        for (i = 0; i < n - 1; i++)
            printf(" P%d ->", ans[i]);
        printf(" P%d\n", ans[n - 1]);
    } else {
        printf("\nThe system is NOT in a safe state.\n");
    }

    return 0;
}
/*Enter the number of processes: 5
Enter the number of resources: 3

Enter Allocation Matrix (5 x 3):
0 1 0
2 0 0 
3 0 2
2 1 1
0 0 2

Enter Max Matrix (5 x 3):
7 5 3 
3 2 2 
9 0 2
2 2 2
4 3 3

Enter Available Resources (3):
3 3 2
*/

