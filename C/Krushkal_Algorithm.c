#include <stdio.h>

#define MAX 5      // Total number of vertices
#define INF 99999  // Large number representing infinity

int adj[MAX][MAX];  // 2D matrix to store edge weights (0 means no edge)
int parent[MAX];    // Tracks which connected component (group) each vertex belongs to

// Function to add a weighted undirected edge between two nodes
void addEdge(int u, int v, int weight) {
    adj[u][v] = weight;
    adj[v][u] = weight;
}

// Helper function to find the root leader of a vertex's group (prevents cycles)
int findRoot(int vertex) {
    while (parent[vertex] != vertex) {
        vertex = parent[vertex];
    }
    return vertex;
}

// Kruskal's Algorithm to build and print the Minimum Spanning Tree (MST)
void kruskalMST() {
    // 1. Initialize each vertex as its own separate group
    for (int i = 0; i < MAX; i++) {
        parent[i] = i;
    }

    int edgeCount = 0;  // Number of edges added to MST so far
    int totalCost = 0;  // Total weight of the MST

    printf("Edge   \tWeight\n");

    // 2. Repeat until we have selected (MAX - 1) edges for the MST
    while (edgeCount < MAX - 1) {
        int min = INF;
        int u = -1;
        int v = -1;

        // Scan the entire matrix to find the globally smallest edge that doesn't form a cycle
        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                if (adj[i][j] > 0 && adj[i][j] < min) {
                    int rootI = findRoot(i);
                    int rootJ = findRoot(j);

                    // Only consider this edge if the two vertices are in different groups
                    if (rootI != rootJ) {
                        min = adj[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        // 3. Include the cheapest valid edge in the MST and merge their groups
        if (u != -1 && v != -1) {
            int rootU = findRoot(u);
            int rootV = findRoot(v);
            parent[rootU] = rootV;  // Union: connect the two groups

            printf("%d - %d \t%d\n", u, v, min);
            totalCost += min;
            edgeCount++;
        }
    }

    printf("Total MST Cost: %d\n", totalCost);
}

int main() {
    // Build the exact same weighted undirected graph as Prim's
    addEdge(0, 1, 2);
    addEdge(0, 3, 6);
    addEdge(1, 2, 3);
    addEdge(1, 3, 8);
    addEdge(1, 4, 5);
    addEdge(2, 4, 7);
    addEdge(3, 4, 9);

    // Run Kruskal's Algorithm (no starting vertex needed)
    kruskalMST();

    return 0;
}