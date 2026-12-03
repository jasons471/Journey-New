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
int visited[MAX_V];  // 1 if vertex is already finalized, 0 if not

// Function to add a weighted directed edge (u -> v)
void addEdge(int u, int v, int weight) {
    edgeU[totalEdges] = u;
    edgeV[totalEdges] = v;
    edgeWeight[totalEdges] = weight;
    totalEdges++;
}

// Helper function to find the unvisited vertex with the smallest distance
int findMinVertex(int V) {
    int min = INF;
    int minIndex = -1;

    for (int v = 0; v < V; v++) {
        if (visited[v] == 0 && dist[v] < min) {
            min = dist[v];
            minIndex = v;
        }
    }
    return minIndex;
}

// Dijkstra's Algorithm written in the same style as Bellman-Ford
void dijkstra(int V, int src) {
    // 1. Initialize distances to all vertices as infinity and mark all unvisited
    for (int v = 0; v < V; v++) {
        dist[v] = INF;
        visited[v] = 0;
    }

    // 2. Distance to source vertex is 0
    dist[src] = 0;

    // 3. Repeat V times to finalize the shortest path to every reachable vertex
    for (int pass = 1; pass <= V; pass++) {
        // Pick the closest unvisited vertex
        int u = findMinVertex(V);

        // Stop if remaining unvisited vertices are unreachable
        if (u == -1) {
            break;
        }

        // Mark this vertex as finalized
        visited[u] = 1;

        // Check all edges going out from vertex u and relax them
        for (int i = 0; i < totalEdges; i++) {
            if (edgeU[i] == u) {
                int v = edgeV[i];
                int weight = edgeWeight[i];

                // Update shortest distance if a shorter path through u is found
                if (visited[v] == 0 && dist[u] != INF && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
    }
}

int main() {
    // Build a directed weighted graph with non-negative weights (5 vertices: 0 to 4, 8 edges)
    addEdge(0, 1, 2);
    addEdge(0, 2, 4);
    addEdge(1, 2, 1);
    addEdge(1, 3, 7);
    addEdge(1, 4, 3);
    addEdge(3, 2, 2);
    addEdge(4, 3, 1);
    addEdge(2, 4, 5);

    int src = 0;

    // Run Dijkstra's Algorithm starting from vertex 0
    dijkstra(MAX_V, src);

    // Print the shortest distances
    printf("Shortest distances from vertex %d:\n", src);
    for (int v = 0; v < MAX_V; v++) {
        if (dist[v] == INF) {
            printf("Vertex %d: INF\n", v);
        } else {
            printf("Vertex %d: %d\n", v, dist[v]);
        }
    }

    return 0;
}