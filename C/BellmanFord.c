#include <stdio.h>

#define MAX_V 5      // Total number of vertices
#define MAX_E 8      // Total number of edges
#define INF 99999    // Large number representing infinity

// Stores the edges as simple parallel arrays (u -> v with weight)
int edgeU[MAX_E];
int edgeV[MAX_E];
int edgeWeight[MAX_E];
int totalEdges = 0;

int dist[MAX_V];     // Stores shortest distance from src to each vertex

// Function to add a weighted directed edge (u -> v)
void addEdge(int u, int v, int weight) {
    edgeU[totalEdges] = u;
    edgeV[totalEdges] = v;
    edgeWeight[totalEdges] = weight;
    totalEdges++;
}

// Bellman-Ford Algorithm following the pseudocode step by step
// Returns -1 if a negative-weight cycle is detected, otherwise returns 0
int bellmanFord(int V, int src) {
    // Lines 02-04: Initialize distances to all vertices as infinity
    for (int v = 0; v < V; v++) {
        dist[v] = INF;
    }

    // Line 05: Distance to source vertex is 0
    dist[src] = 0;

    // Lines 06-15: Relax all edges V times (V-1 passes + 1 extra pass to check negative cycles)
    for (int pass = 1; pass <= V; pass++) {
        for (int i = 0; i < totalEdges; i++) {
            int u = edgeU[i];
            int v = edgeV[i];
            int weight = edgeWeight[i];

            // Line 08: Check if a shorter path is found
            if (dist[u] != INF && dist[u] + weight < dist[v]) {
                // Lines 09-11: If distance still updates on the V-th pass, negative cycle exists
                if (pass == V) {
                    return -1;
                }
                // Line 12: Update shortest distance to v
                dist[v] = dist[u] + weight;
            }
        }
    }

    // Line 16: Completed without negative cycles
    return 0;
}

int main() {
    // Build a directed weighted graph (5 vertices: 0 to 4, 8 edges)
    addEdge(0, 1, -1);
    addEdge(0, 2, 4);
    addEdge(1, 2, 3);
    addEdge(1, 3, 2);
    addEdge(1, 4, 2);
    addEdge(3, 2, 5);
    addEdge(3, 1, 1);
    addEdge(4, 3, -3);

    int src = 0;

    // Run Bellman-Ford starting from vertex 0
    int result = bellmanFord(MAX_V, src);

    if (result == -1) {
        printf("Graph contains a reachable negative-weight cycle!\n");
    } else {
        printf("Shortest distances from vertex %d:\n", src);
        for (int v = 0; v < MAX_V; v++) {
            if (dist[v] == INF) {
                printf("Vertex %d: INF\n", v);
            } else {
                printf("Vertex %d: %d\n", v, dist[v]);
            }
        }
    }

    return 0;
}
