#include <stdio.h>

#define MAX 5      // Total number of vertices
#define INF 99999  // Large number representing infinity

int adj[MAX][MAX];      // 2D matrix to store edge weights (0 means no edge)
int visited[MAX];       // 1 if vertex is already in MST, 0 if not
int minWeight[MAX];     // Minimum edge weight needed to connect each vertex to MST
int parent[MAX];        // Stores the parent of each vertex in the MST

// Function to add a weighted undirected edge between two nodes
void addEdge(int u, int v, int weight) {
    adj[u][v] = weight;
    adj[v][u] = weight;
}

// Helper function to find the unvisited vertex with the smallest edge weight
int findMinVertex() {
    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < MAX; i++) {
        if (visited[i] == 0 && minWeight[i] < min) {
            min = minWeight[i];
            minIndex = i;
        }
    }
    return minIndex;
}

// Prim's Algorithm to build and print the Minimum Spanning Tree (MST)
void primMST(int start) {
    // 1. Initialize all weights to INF and mark all vertices unvisited
    for (int i = 0; i < MAX; i++) {
        minWeight[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    // 2. Start from the chosen starting vertex (cost to reach itself is 0)
    minWeight[start] = 0;

    // 3. Repeat MAX times to include all vertices in the MST
    for (int count = 0; count < MAX; count++) {
        // Pick the cheapest unvisited vertex
        int curr = findMinVertex();
        visited[curr] = 1;  // Include it in the MST

        // Update weights of unvisited neighbors connected to 'curr'
        for (int neighbor = 0; neighbor < MAX; neighbor++) {
            int edgeWeight = adj[curr][neighbor];

            if (edgeWeight > 0 && visited[neighbor] == 0 && edgeWeight < minWeight[neighbor]) {
                minWeight[neighbor] = edgeWeight;
                parent[neighbor] = curr;
            }
        }
    }

    // 4. Print the resulting Minimum Spanning Tree and total cost
    int totalCost = 0;
    printf("Edge   \tWeight\n");
    for (int i = 0; i < MAX; i++) {
        if (parent[i] != -1) {
            printf("%d - %d \t%d\n", parent[i], i, minWeight[i]);
            totalCost += minWeight[i];
        }
    }
    printf("Total MST Cost: %d\n", totalCost);
}

int main() {
    // Build a weighted undirected graph
    addEdge(0, 1, 2);
    addEdge(0, 3, 6);
    addEdge(1, 2, 3);
    addEdge(1, 3, 8);
    addEdge(1, 4, 5);
    addEdge(2, 4, 7);
    addEdge(3, 4, 9);

    // Run Prim's Algorithm starting from vertex 0
    primMST(0);

    return 0;
}