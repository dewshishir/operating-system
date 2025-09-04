#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int adj[MAX][MAX]; // Adjacency Matrix
int visited[MAX], recStack[MAX];
int V; // Total vertices (Processes + Resources)

// Function to check for cycle (DFS)
int isCyclicUtil(int v) {
    if (visited[v] == 0) {
        visited[v] = 1;
        recStack[v] = 1;

        for (int i = 0; i < V; i++) {
            if (adj[v][i]) {
                if (!visited[i] && isCyclicUtil(i))
                    return 1;
                else if (recStack[i])
                    return 1;
            }
        }
    }
    recStack[v] = 0;
    return 0;
}

// Function to detect deadlock
int isDeadlocked() {
    for (int i = 0; i < V; i++) {
        visited[i] = 0;
        recStack[i] = 0;
    }

    for (int i = 0; i < V; i++) {
        if (isCyclicUtil(i))
            return 1; // Cycle found -> Deadlock
    }
    return 0;
}

int main() {
    int E;
    printf("Enter total number of vertices (Processes + Resources): ");
    scanf("%d", &V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    // Initialize adjacency matrix
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            adj[i][j] = 0;
        }
    }

    printf("Enter the edges (u v) meaning edge from u -> v:\n");
    for (int i = 0; i < E; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u][v] = 1;
    }

    if (isDeadlocked())
        printf("\nDeadlock detected (Cycle exists in Resource Allocation Graph).\n");
    else
        printf("\nNo Deadlock (No cycle in Resource Allocation Graph).\n");

    return 0;
}
/*
Enter total number of vertices (Processes + Resources): 4
Enter number of edges: 4
Enter the edges (u v) meaning edge from u -> v:
0 2
1 2
2 3
3 0
   +----+          +----+
   | P1 | -------> | R1 |
   +----+          +----+
     ^                |
     |                v
   +----+ <------- +----+
   | R2 |          | P2 |
   +----+          +----+
        ^                
        |                
        +----------------

*/
