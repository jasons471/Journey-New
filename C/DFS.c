#include <stdio.h>

#define MAX 5  // Total number of vertices

int adj[MAX][MAX];  // 2D matrix to store connections
int visited[MAX];   // 1 if visited, 0 if not visited
int stack[MAX];     // Array stack for DFS (replaces queue)
int top = 0;        // Top position of stack (replaces front/rear)

int comparisons = 0;  // Count of condition checks
int shifts = 0;       // Count of pushes into stack

// Function to add a line (edge) between two nodes
void addEdge(int u, int v) {
    adj[u][v] = 1;  // Connect u to v
    adj[v][u] = 1;  // Connect v to u because it is undirected
}

// Function to print an array: [ 0 1 0 ]
void printArray(int arr[], int size) {
    printf("[ ");  // Print start bracket
    for (int i = 0; i < size; i++) {  // Loop through all items
        printf("%d ", arr[i]);        // Print current item
    }
    printf("]\n"); // Print end bracket
}

// Function to print items waiting in the stack
void printStack() {
    printf("[ ");  // Print start bracket
    for (int i = 0; i < top; i++) {  // Loop from bottom up to top
        printf("%d ", stack[i]);     // Print waiting item
    }
    printf("]\n"); // Print end bracket
}

// Simple Depth First Search function (Iterative using Stack)
void DFS(int start) {
    // Push start node onto the stack
    stack[top] = start;
    top++;           // Move top to next empty slot
    shifts++;        // Count this write into stack

    // Mark the start node as visited
    visited[start] = 1;

    printf("\n--- Start DFS ---\n");
    printf("Initial Visited: ");
    printArray(visited, MAX);  // Show visited array
    printf("Initial Stack:   ");
    printStack();              // Show stack

    int step = 1;  // Step counter

    // While there are still nodes in the stack
    while (top > 0) {
        comparisons++;  // Count stack condition check

        // Pop node from top of stack
        top--;          // Move top back to last pushed item
        int curr = stack[top];

        printf("\nStep %d: Popped node %d\n", step++, curr);

        // Check all potential neighbors (reverse order visits smaller indices first)
        for (int i = MAX - 1; i >= 0; i--) {
            comparisons++;  // Count loop check

            // Check if connection exists and node is not visited yet
            comparisons += 2;  // Count edge check and visited check
            if (adj[curr][i] == 1 && visited[i] == 0) {
                // Push neighbor onto stack
                stack[top] = i;
                top++;       // Move top index
                shifts++;    // Count stack write

                // Mark neighbor as visited
                visited[i] = 1;

                printf("  Found neighbor %d -> Pushed to stack\n", i);
            }
        }

        // Show intermediate arrays after processing this node
        printf("Current Visited: ");
        printArray(visited, MAX);
        printf("Current Stack:   ");
        printStack();
    }
}

int main() {
    // Add edges to create the graph
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(2, 4);

    // Run DFS starting from node 0
    DFS(0);

    // Display total counts
    printf("\nTotal Comparisons: %d\n", comparisons);
    printf("Total Shifts (Stack Writes): %d\n", shifts);

    return 0;  
}