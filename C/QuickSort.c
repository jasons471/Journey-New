#include <stdio.h> 
// Global metric counters 
long long comparisons = 0;//total element comparisons across sorting routines
long long shifts = 0; //total element shifts and data movements

// Global counter for tracking partition step numbers in ascending sort
int partitionStepAsc = 1;

// Global counter for tracking partition step numbers in descending sort
int partitionStepDesc = 1;

// Global variable to choose pivot position: value will be assigned via user input in main()
int pivotChoice;

// Helper function to print elements of a subarray enclosed in brackets [x y z]
void printSubarray(int arr[], int start, int end) {
    // Print opening bracket
    printf("[");
    // Loop through indices from start to end
    for (int i = start; i <= end; i++) {
        // Print the element value
        printf("%d", arr[i]);
        // Print space between elements if not the last element
        if (i < end) {
            printf(" ");
        }
    }
    // Print closing bracket
    printf("]");
}

// Function to display the intermediate array state with active partition and pivot highlights
void printCurrentArray(int arr[], int total_size, int low, int high, int pivot_val) {
    // Iterate across every index of the full array
    for (int i = 0; i < total_size; i++) {
        // Check if current index lies outside the active recursion subarray
        if (i < low || i > high) {
            // Print inactive elements wrapped in parentheses
            printf(" (%d)", arr[i]);
            // brackets indicate these elements are not part of the current partitioning step
        }
        // Check if the element matches the pivot value within the active range
        else if (arr[i] == pivot_val) {
            // Print pivot marked with brackets and an asterisk
            printf(" [%d*]", arr[i]);
        }
        // Element is actively part of the current subarray segment
        else {
            // Print active partition elements with uniform spacing
            printf("  %d ", arr[i]);
        }
    }
    // Print newline to terminate the array state line
    printf("\n");
}

// Function to swap two elements in an array using their indices
void swap(int arr[], int i, int j) {
    // Store value at index i in a temporary variable
    int temp = arr[i];
    // Assign value from index j to index i
    arr[i] = arr[j];
    // Assign stored temporary value to index j
    arr[j] = temp;
    // Increment global shifts/data movements count by 3 for the swap assignment steps
    shifts += 3;
}

// Function to partition subarray in ASCENDING order using Hoare's scheme (without while(1))
int partitionAscending(int arr[], int lb, int ub) {
    int pivot = lb;
    int i = lb;
    int j = ub;

    while (i < j) {
        while (i < j && arr[i] <= arr[pivot]) {
            i = i + 1;
            comparisons++;
        }
        while (arr[j] > arr[pivot]) {
            j = j - 1;
            comparisons++;
        }
        if (i < j) {
            swap(arr, i, j);
        }
    }
    swap(arr, pivot, j);
    return j;
}

// Recursive function to execute Quick Sort in ASCENDING order using Hoare's scheme
void quickSortAscending(int arr[], int low, int high) {
    // Ensure the subarray segment has at least two elements
    if (low < high) {
        // Partition array and retrieve fixed pivot index j
        int pi = partitionAscending(arr, low, high);

        // Recursively sort left subarray from low to pi - 1
        quickSortAscending(arr, low, pi - 1);

        // Recursively sort right subarray from pi + 1 to high
        quickSortAscending(arr, pi + 1, high);
    }
}

int partitionDescending(int arr[], int lb, int ub) {
    int pivot = lb;
    int i = lb;
    int j = ub;

    while (i < j) {
        while (i < j && arr[i] >= arr[pivot]) {
            i = i + 1;
            comparisons++;
        }
        while (arr[j] < arr[pivot]) {
            j = j - 1;
            comparisons++;
        }
        if (i < j) {
            swap(arr, i, j);
        }
    }
    swap(arr, pivot, j);
    return j;
}

// Recursive function to execute Quick Sort in DESCENDING order using Hoare's scheme
void quickSortDescending(int arr[], int low, int high) {
    // Ensure the subarray segment has at least two elements
    if (low < high) {
        // Partition array and retrieve fixed pivot index j
        int pi = partitionDescending(arr, low, high);

        // Recursively sort left subarray from low to pi - 1
        quickSortDescending(arr, low, pi - 1);

        // Recursively sort right subarray from pi + 1 to high
        quickSortDescending(arr, pi + 1, high);
    }
}

// Function to print array elements
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arrAsc[] = {24, 9, 29, 14, 19, 27};
    int arrDesc[] = {24, 9, 29, 14, 19, 27};
    int n = sizeof(arrAsc) / sizeof(arrAsc[0]);

    // Prompt user to select which pivot position rule to run
    printf("Choose Pivot Position:\n");
    printf("1. First Element as Pivot\n");
    printf("2. Last Element as Pivot\n");
    printf("Enter choice (1 or 2): ");
    // Take user input directly inside main to initialize pivotChoice
    scanf("%d", &pivotChoice);
    printf("\n");

    printf("Original array (Ascending run):\n");
    printArray(arrAsc, n);

    // Reset comparisons count before running ascending sort
    comparisons = 0;
    // Reset shifts count before running ascending sort
    shifts = 0;

    // Reset partition step counter before starting
    partitionStepAsc = 1;

    // Execute ascending quicksort on the entire array
    quickSortAscending(arrAsc, 0, n - 1);
    printf("\nFinal Sorted array (Ascending): ");
    
    // Display sorted ascending elements
    printArray(arrAsc, n);
    
    // Display total comparisons performed during ascending sort
    printf("Number of comparisons: %lld\n", comparisons);
    // Display total shifts/data assignments performed during ascending sort
    printf("Number of shifts: %lld\n", shifts);

    // Print divider line between ascending and descending test runs
    printf("\n========================================================\n\n");

    printf("Original array (Descending run):\n");
    printArray(arrDesc, n);

    // Reset comparisons count before running descending sort
    comparisons = 0;
    // Reset shifts count before running descending sort
    shifts = 0;

    // Reset partition step counter before starting
    partitionStepDesc = 1;

    // Execute descending quicksort on the entire array
    quickSortDescending(arrDesc, 0, n - 1);

    printf("\nFinal Sorted array (Descending): ");
    // Display sorted descending elements
    printArray(arrDesc, n);
    // Display total comparisons performed during descending sort
    printf("Number of comparisons: %lld\n", comparisons);
    // Display total shifts/data assignments performed during descending sort
    printf("Number of shifts: %lld\n", shifts);
    return 0;
}