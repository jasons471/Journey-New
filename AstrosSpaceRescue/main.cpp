#include<bits/stdc++.h>
using namespace std;
const int INF = 1e9; // Globally define a large value for infinity


//level 1 (Bellman-Ford)
/* Custom structure to bundle
a single one-way flight route's details together*/
struct Route {
    int from;
    int to;
    int fuel;
};
/* u = station id(source)
 v = station id(destination)
weight = fuel cost
dist[] = distance array
parent[] = parent array  */
bool relax(int u, int v, int weight, int dist[], int parent[]) {
    if (dist[u] != INF && dist[u] + weight < dist[v]) {
        dist[v] = dist[u] + weight;
        parent[v] = u;
        return true;
    }
    return false;
}

// Core Bellman-Ford algorithm
bool bellmanFord(int numPlaces, int numRoutes, Route routes[], int src, int min_fuel[], int parent[]) {
    // Initialize all distances to infinity and all parents to -1
    for (int v = 0; v < numPlaces; v++) {
        min_fuel[v] = INF;
        parent[v] = -1;
//-1 indicates no parent (unreachable)
    }
    min_fuel[src] = 0; // Distance from source station to itself is 0

    // Relax all edges (numPlaces - 1) times, plus 1 extra pass to detect negative cycles
    for (int pass = 1; pass <= numPlaces; pass++) {
        for (int i = 0; i < numRoutes; i++) {
            // Skip any route whose station ID is out of bounds
            if (routes[i].from < 0 || routes[i].from >= numPlaces ||
                routes[i].to < 0 || routes[i].to >= numPlaces) {
                continue;
            }

            bool updated = relax(routes[i].from, routes[i].to, routes[i].fuel, min_fuel, parent);

            // If an edge can still be relaxed on the final pass, a negative cycle exists
            if (updated && pass == numPlaces) {
                return false;
            }
        }
    }

    return true;
}

int level1() {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return -1;
    }

    string line, word;
    int startFuel = 0, numPlaces = 0, numRoutes = 0;
    string placeNames[105];
    Route routes[1005];

    // Read the file line by line until [FLIGHT] is found
    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        if (line == "[FLIGHT]") {
            break;
        }
    }
<<<<<<< HEAD

    // Safety check: stop if [FLIGHT] was not found in the file
=======
>>>>>>> fd2f911ec9f26f9ff699d91202d301eb0befa9f6
    if (!file) {
        cout << "Error: FLIGHT section not found!\n";
        return -1;
    }
<<<<<<< HEAD

    // Read FUEL, PLACES, and ROUTES data from the [FLIGHT] section
    file >> word >> startFuel;
    file >> word >> numPlaces;

    // Safety guard: validate numPlaces fits inside arrays of size 105
    if (numPlaces <= 0 || numPlaces > 100) {
        cout << "Error: Invalid number of places!\n";
        file.close();
        return -1;
    }

=======
    /*Read FUEL, PLACES, and
    ROUTES data from the [FLIGHT] section*/
    file>>word>>startFuel;
    file>>word>>numPlaces;
>>>>>>> fd2f911ec9f26f9ff699d91202d301eb0befa9f6
    for (int i = 0; i < numPlaces; i++) {
        string name;
        int id;
        file >> id >> name;

        // Safety guard: make sure 'id' is a valid index inside placeNames[105]
        if (id >= 0 && id < 105) {
            placeNames[id] = name;
        }
    }

    file >> word >> numRoutes;

    // Safety guard: validate numRoutes fits inside routes[1005]
    if (numRoutes < 0 || numRoutes > 1000) {
        cout << "Error: Invalid number of routes!\n";
        file.close();
        return -1;
    }

    for (int i = 0; i < numRoutes; i++) {
        file >> routes[i].from >> routes[i].to >> routes[i].fuel;
    }
    file.close();

    // Run the separated Bellman-Ford algorithm starting from Earth_Base (index 0)
    int min_fuel[105], parent[105];
    int src = 0;

    if (!bellmanFord(numPlaces, numRoutes, routes, src, min_fuel, parent)) {
        cout << "BROKEN MAP\n";
        return -1;
    }

    // Condition check for destination unreachable or insufficient fuel
    int destination = numPlaces - 1;
    if (min_fuel[destination] == INF || min_fuel[destination] > startFuel) {
        cout << "GAME OVER\n";
        return -1;
    }

    // Reconstruct the winning route by walking backward through parent[]
    int routeStops[105];
    int totalStops = 0;
    int currentStation = destination;

    // Walk backward from the destination to the source using parent[]
    while (currentStation != -1) {
        routeStops[totalStops] = currentStation;
        totalStops++;
        currentStation = parent[currentStation];
    }

    cout << "LEVEL 1" << endl;
    cout << "MISSION: FLY TO STATION OMEGA" << endl;

    // Print the route in forward order
    cout << "Best route: ";
    for (int i = totalStops - 1; i >= 0; i--) {
        cout << placeNames[routeStops[i]];
        if (i > 0) cout << " -> ";
    }
    cout << "\n";

    // Calculate fuel statistics and return remaining fuel as Level 1's score
    int fuelUsed = min_fuel[destination];
    int fuelLeft = startFuel - fuelUsed;
    int points = fuelLeft;

    cout << "Fuel used = " << fuelUsed << ", ";
    cout << "Fuel left = " << fuelLeft << ", ";
    cout << "Points = " << points << endl;
    return points;
}

//level 2 (LCS)
// Calculates LCS and also reconstructs the matching letters.
int calculateLCS(string secret, string player, string &matched) {

    int n = secret.length();
    int m = player.length();

    int dp[101][101] = {};

    // Build the dynamic programming table.
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {

            if (secret[i - 1] == player[j - 1]) {

                dp[i][j] = dp[i - 1][j - 1] + 1;

            } else {

                dp[i][j] = max(dp[i - 1][j],
                               dp[i][j - 1]);
            }
        }
    }

    // Reconstruct the matching subsequence.
    int i = n;
    int j = m;

    matched = "";

    while (i > 0 && j > 0) {

        if (secret[i - 1] == player[j - 1]) {

            matched += secret[i - 1];

            i--;
            j--;

        } else if (dp[i - 1][j] >= dp[i][j - 1]) {

            i--;

        } else {

            j--;
        }
    }

    // Reverse because reconstruction happens backwards.
    reverse(matched.begin(), matched.end());

    return dp[n][m];
}

int level2() {

    ifstream file("sample_world.txt");

    if (!file) {

        cout << "Error: Could not open sample_world.txt\n";
        return -1;
    }

    string line;
    string secret = "";
    bool inDoor = false;

    // Find the DOOR section and read its secret code.
    while (getline(file, line)) {

        if (line.find("[DOOR]") != string::npos) {

            inDoor = true;
            continue;
        }

        if (inDoor) {

            stringstream ss(line);
            string key;

            if (!(ss >> key))
                continue;

            if (key == "CODE") {

                ss >> secret;
                break;
            }

            // Stop if another section starts.
            if (line.find('[') != string::npos)
                break;
        }
    }

    file.close();

    if (secret.empty()) {

        cout << "Error: Door code not found!\n";
        return -1;
    }
    // Keep secret within dp[101][101] bounds
    if (secret.length() > 100) {
        secret = secret.substr(0, 100);
    }

    // Convert secret code to uppercase
for (int i = 0; i < (int)secret.length(); i++) {
    if (secret[i] >= 'a' && secret[i] <= 'z') {
        secret[i] = secret[i] - 32;
    }
}

    int required = (secret.length() + 1) / 2;

    int points = 0;
    bool doorOpened = false;

    cout << "LEVEL 2" << endl;
    cout << "MISSION: OPEN THE DOOR"<< endl;

    cout << "The secret code contains "
         << secret.length() << " letters."<< endl;

    cout << "You need at least "
         << required << " matching letters."<< endl;

    cout << "You have 3 attempts."<< endl<< endl;


    // Give the player three attempts.
    for (int attempt = 1; attempt <= 3; attempt++) {

        string player;
        string matched;

        cout << "Attempt " << attempt << "/3\n";
        cout << "Enter your code: ";

        cin >> player;
<<<<<<< HEAD
        // Keep player input within dp[101][101] bounds
        if (player.length() > 100) {
            player = player.substr(0, 100);
=======
        cin.ignore(10000, '\n'); // Throw away anything typed after a space

        // dp table in calculateLCS() is only 101 x 101, so cap the guess.
        if (player.length() > 100) {
            player = player.substr(0, 100);
        }

        // Convert player's code to uppercase.
        for (char &ch : player) {
            ch = toupper(static_cast<unsigned char>(ch));
>>>>>>> fd2f911ec9f26f9ff699d91202d301eb0befa9f6
        }

        // Convert player's code to uppercase
for (int i = 0; i < (int)player.length(); i++) {
    if (player[i] >= 'a' && player[i] <= 'z') {
        player[i] = player[i] - 32;
    }
}

        // Calculate the LCS score.
        int score = calculateLCS(secret, player, matched);

        cout << "Matching letters: " << score << "\n";

        cout << "Matched subsequence: ";

        if (matched.empty())
            cout << "None";
        else
            cout << matched;

        cout << "\n";

        // Check whether the door opens.
        if (score >= required) {

            doorOpened = true;

            points = 10 * score;

            cout << "\n*** DOOR OPENED! ***\n";

            cout << "Congratulations, Astro!\n";

            cout << "Points earned = "
                 << points << "\n";

            break;

        } else {

            cout << "Door stays shut!\n";

            // Extra feature: Door hint.
            int needed = required - score;

            cout << "Hint: You need "
                 << needed
                 << " more matching letters.\n";

            if (attempt < 3) {
                cout << "Try again!\n\n";
            }
        }
    }

    // If all attempts fail.
    if (!doorOpened) {

        cout << "\nMISSION FAILED!\n";
        cout << "The door remains locked.\n";
        cout << "Points earned = 0\n";

        points = -1; // -1 tells the caller the mission failed
    }


    return points;
}

//level 3 (BFS)

// Direction arrays for Up, Down, Left and Right.
int rowMove[4] = {-1, 1, 0, 0};
int colMove[4] = {0, 0, -1, 1};


int level3() {

    ifstream file("sample_world.txt");

    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return -1;
    }

    string line;
    int rows = 0, cols = 0, oxygen = 0;
    string word;

    // Find the MAZE section.
    while (getline(file, line)) {
    if (line.empty() || line.substr(0, 2) == "//") {
        continue;
    }
    if (line == "[MAZE]") {
        break;
    }
}

    if (!file) {
        cout << "Error: MAZE section not found!\n";
        return -1;
    }

    // Read maze information.
    file >> word >> rows;
    file >> word >> cols;
    file >> word >> oxygen;

    // Validate maze dimensions.
    if (rows <= 0 || rows > 50 ||
        cols <= 0 || cols > 50) {

        cout << "Error: Invalid maze dimensions!\n";
        return -1;
    }

    // Store the maze.
    vector<string> maze(rows);

    for (int i = 0; i < rows; i++) {

        file >> maze[i];

        if ((int)maze[i].length() != cols) {
            cout << "Error: Invalid maze row!\n";
            return -1;
        }
    }

    file.close();

    // Find starting position A and destination C.
    int startRow = -1, startCol = -1;
    int endRow = -1, endCol = -1;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            if (maze[i][j] == 'A') {
                startRow = i;
                startCol = j;
            }

            if (maze[i][j] == 'C') {
                endRow = i;
                endCol = j;
            }
        }
    }

    if (startRow == -1 || endRow == -1) {

        cout << "Error: Starting point or crew not found!\n";
        return -1;
    }


    // BFS DATA STRUCTURES

    // Stores minimum distance from A to each cell.
    vector<vector<int>> distance(
        rows, vector<int>(cols, -1)
    );

    // Stores the previous row and column.
    vector<vector<int>> parentRow(
        rows, vector<int>(cols, -1)
    );

    vector<vector<int>> parentCol(
        rows, vector<int>(cols, -1)
    );

    // Queue stores the coordinates of cells.
    queue<pair<int, int>> q;


    // Start BFS from A.
    q.push({startRow, startCol});

    distance[startRow][startCol] = 0;


    cout << "LEVEL 3"<<endl;
    cout << "MISSION: FIND THE CREW\n";

    cout << "Starting BFS exploration...\n";


    // BREADTH-FIRST SEARCH

    while (!q.empty()) {

        // Get the front cell from the queue.
        int currentRow = q.front().first;
        int currentCol = q.front().second;

        q.pop();


        // Stop when the crew is reached.
        if (currentRow == endRow &&
            currentCol == endCol) {

            break;
        }


        // Explore all four directions.
        for (int d = 0; d < 4; d++) {

            int newRow = currentRow + rowMove[d];
            int newCol = currentCol + colMove[d];


            // Check whether the new position is inside the maze.
            if (newRow >= 0 && newRow < rows &&
                newCol >= 0 && newCol < cols) {


                // Check whether the cell is not a wall
                // and has not been visited before.
                if (maze[newRow][newCol] != '#' &&
                    distance[newRow][newCol] == -1) {


                    // Calculate distance.
                    distance[newRow][newCol] =
                        distance[currentRow][currentCol] + 1;


                    // Store the parent coordinates.
                    parentRow[newRow][newCol] = currentRow;
                    parentCol[newRow][newCol] = currentCol;


                    // Add the new cell to the queue.
                    q.push({newRow, newCol});
                }
            }
        }
    }


    // CHECK WHETHER THE CREW CAN BE REACHED.

    if (distance[endRow][endCol] == -1) {

        cout << "No path found to the crew!\n";
        cout << "GAME OVER\n";
        cout << "Points earned = 0\n";

        return -1;
    }


    // Calculate shortest distance and remaining oxygen.
    int steps = distance[endRow][endCol];

    int oxygenLeft = oxygen - steps;


    cout << "Fewest steps = " << steps << "\n";
    cout << "Oxygen available = " << oxygen << "\n";
    cout << "Oxygen left = " << oxygenLeft << "\n";


    // CHECK OXYGEN AVAILABILITY.

    if (oxygenLeft < 0) {

        cout << "\nNot enough oxygen to reach the crew!\n";
        cout << "GAME OVER\n";
        cout << "Points earned = 0\n";

        return -1;
    }


    // RECONSTRUCT THE SHORTEST PATH.

    int currentRow = endRow;
    int currentCol = endCol;

    // Mark the shortest path with *.
    while (!(currentRow == startRow &&
             currentCol == startCol)) {

        if (maze[currentRow][currentCol] == '.') {
            maze[currentRow][currentCol] = '*';
        }

        int previousRow = parentRow[currentRow][currentCol];
        int previousCol = parentCol[currentRow][currentCol];

        currentRow = previousRow;
        currentCol = previousCol;
    }


    // DISPLAY THE MAZE WITH THE SHORTEST PATH.

    cout << "\nShortest path (*):"<<endl;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            cout << maze[i][j];
        }

        cout << endl;
    }


    // CALCULATE POINTS.

    int points = oxygenLeft;

    cout << "\n*** CREW RESCUED! ***"<< endl;

    cout << "Astro successfully reached the crew!"<< endl;

    cout << "Points earned = " << points << endl;

    

    return points;
}


 //level 4 (Fractional Knapsack)

// Global temporary arrays for Merge Sort in Level 4 (sized for up to 100 items)
string leftItemNames[105], rightItemNames[105];
// Temporary arrays to hold item names during merging
double leftWeights[105], rightWeights[105];
// Temporary arrays to hold item weights during merging
double leftValues[105], rightValues[105];
// Temporary arrays to hold item values during merging
double leftRatios[105], rightRatios[105];
// Temporary arrays to hold value-to-weight ratios during merging

// Merges two sorted halves of cargo items from highest value/kg ratio to lowest
void mergeCargo(string names[], double weights[], double values[], double ratios[], int left, int mid, int right) {
    int n1 = (mid + 1 )- left;
    // Size of left half
    int n2 = right - mid;
    // Size of right half

    // Copy left half into temporary left arrays
    for (int i = 0; i < n1; i++) {
        leftItemNames[i] = names[left + i];
        leftWeights[i] = weights[left + i];
        leftValues[i] = values[left + i];
        leftRatios[i] = ratios[left + i];
    }

    // Copy right half into temporary right arrays
    for (int j = 0; j < n2; j++) {
        rightItemNames[j] = names[(mid + 1) + j];
        rightWeights[j] = weights[(mid + 1) + j];
        rightValues[j] = values[(mid + 1) + j];
        rightRatios[j] = ratios[(mid + 1) + j];
    }

    int i = 0;
    int j = 0;
    int k = left;

    // Place the item with the higher value-to-weight ratio first
    while (i < n1 && j < n2) {
        if (leftRatios[i] >= rightRatios[j]) {
            names[k] = leftItemNames[i];
            weights[k] = leftWeights[i];
            values[k] = leftValues[i];
            ratios[k] = leftRatios[i];
            i++;
        } else {
            names[k] = rightItemNames[j];
            weights[k] = rightWeights[j];
            values[k] = rightValues[j];
            ratios[k] = rightRatios[j];
            j++;
        }
        k++;
    }

    // Copy any remaining items from the left half
    while (i < n1) {
        names[k] = leftItemNames[i];
        weights[k] = leftWeights[i];
        values[k] = leftValues[i];
        ratios[k] = leftRatios[i];
        i++;
        k++;
    }

    // Copy any remaining items from the right half
    while (j < n2) {
        names[k] = rightItemNames[j];
        weights[k] = rightWeights[j];
        values[k] = rightValues[j];
        ratios[k] = rightRatios[j];
        j++;
        k++;
    }
}

// Divides the cargo array recursively and merges them in O(n log n) time
void mergeSortCargo(string names[], double weights[], double values[], double ratios[], int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortCargo(names, weights, values, ratios, left, mid);
    mergeSortCargo(names, weights, values, ratios, mid + 1, right);
    mergeCargo(names, weights, values, ratios, left, mid, right);
}

//Core function to solve the fractional knapsack problem
int fractionalKnapsack(double capacity, string itemNames[], double weights[], double values[], int itemCount) {
    double ratios[105];

    // Calculate value per kg for each material
    for (int i = 0; i < itemCount; i++) {
        if (weights[i] > 0) {
            ratios[i] = values[i] / weights[i];
        } else {
            ratios[i] = 0.0;
        }
    }

    // Sort materials from richest (highest value/kg) to cheapest in O(n log n) time
    if (itemCount > 1) {
        mergeSortCargo(itemNames, weights, values, ratios, 0, itemCount - 1);
    }

    double remainingCapacity = capacity;
    double totalValue = 0.0;

    cout << "Packed cargo:" << endl;

    for (int i = 0; i < itemCount; i++) {
        if (remainingCapacity <= 0) {
            break;
        }

        // Case 1: The whole material fits inside the remaining cargo bay
        if (weights[i] <= remainingCapacity) {
            totalValue += values[i];
            remainingCapacity -= weights[i];
           cout << "  - " << itemNames[i] << ": ";
            cout << weights[i] << " kg ";
          cout << "(" << values[i] << " coins)" << endl;
        }
        // Case 2: Only part (a fraction) of this material fits
        else {
            double fraction = remainingCapacity / weights[i];
            double earnedValue = values[i] * fraction;
            totalValue += earnedValue;
            cout << "  - " << itemNames[i] << ": ";
            cout << remainingCapacity << " kg ";
            cout << "(" << earnedValue << " coins)" << endl;
            remainingCapacity = 0;
        }
    }

    if (totalValue == 0.0) {
        cout << "  None" << endl;
    }

    // Drop the decimal part for the final integer points
    int points = (int)totalValue;
    cout << "Total value = " << points << " coins" << endl;
    return points;
}

int level4() {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt" << endl;
        return -1;
    }

    string line, word;
    double capacity = 0;
    int itemCount = 0;
    string itemNames[105];
    double weights[105];
    double values[105];

    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        if (line == "[CARGO]") {
            break;
        }
    }

    // Safety guard: stop immediately if [CARGO] was missing from the file
    if (!file) {
        cout << "Error: CARGO section not found!\n";
        return -1;
    }

    file >> word >> capacity;
    file >> word >> itemCount;

    for (int i = 0; i < itemCount; i++) {
        file >> itemNames[i] >> weights[i] >> values[i];
    }
    file.close();

    cout << "LEVEL 4" << endl;
    cout << "MISSION: FILL THE CARGO BAY" << endl;

    int points = fractionalKnapsack(capacity, itemNames, weights, values, itemCount);

    cout << "Points earned = " << points << endl;
    return points;
}

// level 5 (Huffman Coding)

char huffChar[200];
 // Stores the character at each tree node (leaves hold letters/spaces)
int huffFreq[200];
// Stores the frequency (count) of each node
int leftChild[200];
// Index of the left child in the tree
int rightChild[200];
// Index of the right child in the tree
int totalNodes = 0;
// Counts total nodes created in the Huffman tree

int huffQueue[100];
// Simple array acting as our Min-Priority Queue (holds node indices)
int qSize = 0;
// Current number of active nodes waiting inside huffQueue/Queue Size

//Inserts a node index 'nodeIdx' into the priority queue
void insertQueue(int nodeIdx) {
    huffQueue[qSize] = nodeIdx;
    // Place the new node at the end of the queue
    qSize++;
}

/* Finds, removes, and returns the node index
with the smallest frequency*/
int extractMin() {
    int minPos = 0;
    // Assume the first item in huffQueue has the smallest frequency

    // Scan the rest of huffQueue to find the true smallest frequency
    for (int i = 1; i < qSize; i++) {
        if (huffFreq[huffQueue[i]] < huffFreq[huffQueue[minPos]]) {
            minPos = i; // if found a smaller frequency, update minPos
        }
    }

    int minNode = huffQueue[minPos];
    // Save the winning node index to return
    huffQueue[minPos] = huffQueue[qSize - 1];
    // Fill the gap by moving the last item into minPos
    qSize--;
    // Shrink the queue size by 1
    return minNode;
}

/* Core function to build the Huffman Tree */
int buildHuffmanTree(char uniqueChars[], int charFreqs[], int uniqueCount) {
    // 1. Create a leaf node for every unique character and push it into huffQueue
    for (int i = 0; i < uniqueCount; i++) {
        huffChar[totalNodes] = uniqueChars[i];
        // Store character (e.g., 'E', ' ')
        huffFreq[totalNodes] = charFreqs[i];
        // Store how many times it appeared
        leftChild[totalNodes] = -1;
        // Leaf nodes have no left child
        rightChild[totalNodes] = -1;
        // Leaf nodes have no right child
        insertQueue(totalNodes);
         // Add this leaf node to the priority queue
        totalNodes++;
        // Move to next free slot in node arrays
    }

    // Edge case safety: if the message only had 1 unique character
    if (uniqueCount == 1) {
        return extractMin();
    }

    // 2. Merge the two smallest nodes (uniqueCount - 1) times to build the tree
    for (int i = 1; i <= uniqueCount - 1; i++) {
        int parentNode = totalNodes++;
        // Allocate a brand-new internal parent node

        int x = extractMin();
         // Pull out the smallest-frequency node
        leftChild[parentNode] = x;
        // Attach it as the left child (represents bit '0')

        int y = extractMin();
        // Pull out the second-smallest frequency node
        rightChild[parentNode] = y;
        // Attach it as the right child (represents bit '1')

    // Parent's frequency is the sum of its two children's frequencies
        huffFreq[parentNode] = huffFreq[x] + huffFreq[y];

        insertQueue(parentNode);
         // Put the new combined parent node back into the queue
    }


    return extractMin();
}


/* PURPOSE:  Walks down Astro's Huffman compression tree from the root
          to each character leaf, printing every letter's binary signal
           code and saving its compressed bit length.*/

/*
  currentNode: The index of the current node in the Huffman tree arrays.
  signalBits: An array that temporarily holds the sequence of 0s and 1s
              representing the path taken from the root to the current
              node.
  bitDepth: The current depth in the tree, which also indicates how many
            bits have been recorded in signalBits.
  charBitLengths: An array that will store the final bit length for
                 each character once its leaf node is reached.
*/

void buildSignalCodes(int currentNode, int signalBits[], int bitDepth, int charBitLengths[]) {
    // Go left in the Huffman tree: record a '0' signal bit and move one level deeper
    if (leftChild[currentNode] != -1) {
        signalBits[bitDepth] = 0;
        buildSignalCodes(leftChild[currentNode], signalBits, bitDepth + 1, charBitLengths);
    }

    // Go right in the Huffman tree: record a '1' signal bit and move one level deeper
    if (rightChild[currentNode] != -1) {
        signalBits[bitDepth] = 1;
        buildSignalCodes(rightChild[currentNode], signalBits, bitDepth + 1, charBitLengths);
    }

    /*Base case: reached a leaf node (both children are -1),
    meaning we found a character */
    if (leftChild[currentNode] == -1 && rightChild[currentNode] == -1) {
        int finalBitLen = bitDepth;
    // Normally, the code length equals how many steps down we climbed

/*If the message only had 1 unique letter, bitDepth is 0,
   so give it a 1-bit code ('0')*/
        if (bitDepth == 0) {
            finalBitLen = 1;
            signalBits[0] = 0;
        }

// Print the character (display "[SPACE]" clearly if it is a space ' ')
        if (huffChar[currentNode] == ' ') {
            cout << "  '[SPACE]' : ";
        } else {
            cout << "  '" << huffChar[currentNode] << "'     : ";
    // this spacing aligns the output for better readability
        }

/*Print the collected 0s and 1s that form this character's
  compressed signal*/
        for (int i = 0; i < finalBitLen; i++) {
            cout << signalBits[i];
        }
        cout << " (freq = " << huffFreq[currentNode] << ")"<< endl;

/*Save the bit length for this character to calculate total compressed
transmission bits*/
    unsigned char letter = huffChar[currentNode];
    charBitLengths[letter] = finalBitLen;
    }
}

//ASCII character frequency counter
int countCharacterFrequencies(string message, char uniqueChars[], int charFreqs[]) {
    int asciiCount[256] = {0};
// Frequency table for all standard ASCII characters (initialized to 0)

//Loop through every character in the message and increment its count
    for (int i = 0; i < (int)message.length(); i++) {
<<<<<<< HEAD
        char ch = message[i];  
        // Grab the current character (e.g., 'C', 'R', or ' ')
        asciiCount[ch]++;      
        // Add 1 to that character's slot in the ASCII table
=======
        unsigned char ch = message[i];  // Grab the current character (e.g., 'C', 'R', or ' ')
        asciiCount[ch]++;      // Add 1 to that character's slot in the ASCII table
>>>>>>> fd2f911ec9f26f9ff699d91202d301eb0befa9f6
    }

//Collect only the characters that appeared at least once into parallel arrays
    int uniqueCount = 0;
    // Tracks how many distinct characters exist in the message
    for (int asciiCode = 0; asciiCode < 256; asciiCode++) {
        if (asciiCount[asciiCode] > 0) {
            uniqueChars[uniqueCount] = (char)asciiCode;
            // Save the character
            charFreqs[uniqueCount] = asciiCount[asciiCode];
            // Save its frequency count
            uniqueCount++;
             // Move to the next slot
        }
    }

    return uniqueCount;
}


int level5() {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return -1;
    }

    string line;
    string message = "";


    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        if (line == "[MESSAGE]") {
            break;
        }
    }
    if (!file) {
        cout << "Error: MESSAGE section not found!\n";
        return -1;
    }

    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        if (line.size() > 5 && line.substr(0, 5) == "TEXT ") {
 // grabs everything after "TEXT ",preserving all spaces inside the message
            message = line.substr(5);
            break;
        }
    }
    file.close();

    if (message.empty()) {
        cout << "Error: No transmission message found!"<< endl;
        return -1;
    }

    // Reset global tree/queue counters so replaying Level 5 starts fresh
    totalNodes = 0;
    qSize = 0;

<<<<<<< HEAD
=======
//Count how many times each ASCII character appears in the message
    int asciiCount[256] = {0};
    for (int i = 0; i < (int)message.length(); i++) {
        unsigned char ch = message[i];
        asciiCount[ch]++;
    }

>>>>>>> fd2f911ec9f26f9ff699d91202d301eb0befa9f6
// Pack only the characters that actually appeared into parallel arrays
    char uniqueChars[200];
    // Stores the unique characters that appeared in the message
    int charFreqs[200];
    // Stores how many times each unique character appeared
    int uniqueCount = countCharacterFrequencies(message, uniqueChars, charFreqs);
    // Count of unique characters found in the message

<<<<<<< HEAD
    cout << "LEVEL 5" << endl;
=======
/* Loop through all possible ASCII characters (0-255)
   to find characters that actually appear in the message */
    for (int c = 0; c < 256; c++) {
        if (asciiCount[c] > 0) {
            uniqueChars[uniqueCount] = (char)c;
            charFreqs[uniqueCount] = asciiCount[c];
            uniqueCount++;
        }
    }

>>>>>>> fd2f911ec9f26f9ff699d91202d301eb0befa9f6
    // Display Level 5 mission banner and original text
    cout << "MISSION: COMPRESS TRANSMISSION"<< endl;
    cout << "Message: \"" << message << "\""<<endl;

    //Build the Huffman Tree and get the root node index
    int root = buildHuffmanTree(uniqueChars, charFreqs, uniqueCount);

    // Walk the tree to print Huffman codes and store bit lengths
    int codeBits[100];
    int codeLengths[256] = {0};
    cout << "Huffman Code Table:"<<endl;
    buildSignalCodes(root, codeBits, 0, codeLengths);

//Calculate original bits (8 bits per char) vs. Huffman compressed bits
    int originalBits = message.length() * 8;
    int compressedBits = 0;

    for (int i = 0; i < uniqueCount; i++) {
        unsigned char ch = uniqueChars[i];
        compressedBits += charFreqs[i] * codeLengths[ch];
    }

    // Award 1 point for every bit saved by compression
    int points = originalBits - compressedBits;
    if (points < 0) points = 0;

    cout <<endl<< "Original size   = " << originalBits << " bits"<<endl;
    cout << "Compressed size = " << compressedBits << " bits"<<endl;
    cout << "Bits saved (Points) = " << points << " bits"<<endl;

    return points;
}

// level 6 (Kruskal's Minimum Spanning Tree)

struct NetworkEdge {
    string fromName, toName;
    int u, v, cost;
};

// Temporary arrays for Merge Sort in Level 6 (sized for up to 1,000 links)
NetworkEdge leftEdges[1005], rightEdges[1005];

// Merges two sorted halves of network links from lowest cost to highest
void mergeNetworkEdges(NetworkEdge edges[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    for (int i = 0; i < n1; i++) {
        leftEdges[i] = edges[left + i];
    }
    for (int j = 0; j < n2; j++) {
        rightEdges[j] = edges[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftEdges[i].cost <= rightEdges[j].cost) {
            edges[k] = leftEdges[i];
            i++;
        } else {
            edges[k] = rightEdges[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        edges[k] = leftEdges[i];
        i++;
        k++;
    }
    while (j < n2) {
        edges[k] = rightEdges[j];
        j++;
        k++;
    }
}

// Sorts network links in ascending order of cost in O(E log E) time
void mergeSortNetworkEdges(NetworkEdge edges[], int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSortNetworkEdges(edges, left, mid);
    mergeSortNetworkEdges(edges, mid + 1, right);
    mergeNetworkEdges(edges, left, mid, right);
}

// Finds the station index (0 to stationCount - 1) for a station name
int getStationIndex(string name, string stations[], int stationCount) {
    for (int i = 0; i < stationCount; i++) {
        if (stations[i] == name) {
            return i;
        }
    }
    return -1;
}

// Finds the root representative of a station's component in DSU
int findSet(int x, int parent[]) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]]; // Path compression
        x = parent[x];
    }
    return x;
}

// Joins two different components using union by rank
void uniteSets(int a, int b, int parent[], int rankValue[]) {
    a = findSet(a, parent);
    b = findSet(b, parent);
    if (a == b) return;

    if (rankValue[a] < rankValue[b]) {
        int temp = a;
        a = b;
        b = temp;
    }
    parent[b] = a;
    if (rankValue[a] == rankValue[b]) {
        rankValue[a]++;
    }
}

int level6() {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return 0;
    }

    string line, word;
    int budget = 0, stationCount = 0, linkCount = 0;
    string stations[105];
    NetworkEdge edges[1005];

    // Locate the [NETWORK] section in sample_world.txt
    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        if (line == "[NETWORK]") {
            break;
        }
    }
    if (!file) {
        cout << "Error: [NETWORK] section not found!\n";
        return 0;
    }

    file >> word >> budget;
    file >> word >> stationCount;

    if (stationCount <= 0 || stationCount > 100) {
        cout << "Error: Invalid station count!\n";
        file.close();
        return 0;
    }

    for (int i = 0; i < stationCount; i++) {
        file >> stations[i];
    }

    file >> word >> linkCount;
    if (linkCount < 0 || linkCount > 1000) {
        cout << "Error: Invalid link count!\n";
        file.close();
        return 0;
    }

    for (int i = 0; i < linkCount; i++) {
        string a, b;
        int cost;
        file >> a >> b >> cost;

        if (!file) {
            cout << "Error: Invalid network link data!\n";
            file.close();
            return 0;
        }

        int u = getStationIndex(a, stations, stationCount);
        int v = getStationIndex(b, stations, stationCount);
        if (u == -1 || v == -1) {
            cout << "Error: Unknown station name in network!\n";
            file.close();
            return 0;
        }

        edges[i].fromName = a;
        edges[i].toName = b;
        edges[i].u = u;
        edges[i].v = v;
        edges[i].cost = cost;
    }
    file.close();

    cout << "\nLEVEL 6" << endl;
    cout << "MISSION: FIX THE NETWORK" << endl;

    // KRUSKAL STEP 1: Sort links by ascending connection cost using custom Merge Sort
    if (linkCount > 1) {
        mergeSortNetworkEdges(edges, 0, linkCount - 1);
    }

    // Initialize Disjoint Set Union (DSU) arrays
    int parent[105];
    int rankValue[105];
    for (int i = 0; i < stationCount; i++) {
        parent[i] = i;
        rankValue[i] = 0;
    }

    int totalCost = 0;
    int selectedEdges = 0;

    cout << "Selected links:" << endl;

    // KRUSKAL STEP 2: Pick cheapest links that connect different components
    for (int i = 0; i < linkCount; i++) {
        int rootU = findSet(edges[i].u, parent);
        int rootV = findSet(edges[i].v, parent);

        if (rootU != rootV) {
            uniteSets(rootU, rootV, parent, rankValue);
            cout << "  - " << edges[i].fromName << " - "
                 << edges[i].toName << " ("
                 << edges[i].cost << ")" << endl;

            totalCost += edges[i].cost;
            selectedEdges++;

            if (selectedEdges == stationCount - 1) {
                break;
            }
        }
    }

    if (selectedEdges != stationCount - 1) {
        cout << "Network is disconnected. Cannot connect all stations." << endl;
        return 0;
    }

    cout << "Total cost = " << totalCost << endl;
    cout << "Budget = " << budget << endl;

    if (totalCost > budget) {
        cout << "Not enough budget. Points earned = 0" << endl;
        return 0;
    }

    int points = budget - totalCost;
    cout << "Points earned = " << points << endl;
    return points;
}

//level 7 (Merge Sort)

// Global temporary arrays for Merge Sort (sized for up to 10,000 players)
string leftNames[10005], rightNames[10005];
int leftScores[10005], rightScores[10005];

// Merges two sorted halves: [left..mid] and [mid+1..right]
void mergeHall(string names[], int scores[], int left, int mid, int right) {
    int n1 = mid - left + 1; // Number of pilots in the left half
    int n2 = right - mid;    // Number of pilots in the right half

    // Copy left half into temporary left arrays
    for (int i = 0; i < n1; i++) {
        leftNames[i] = names[left + i];
        leftScores[i] = scores[left + i];
    }

    // Copy right half into temporary right arrays
    for (int j = 0; j < n2; j++) {
        rightNames[j] = names[mid + 1 + j];
        rightScores[j] = scores[mid + 1 + j];
    }

    int i = 0;    // Current index in left half
    int j = 0;    // Current index in right half
    int k = left; // Current index in main arrays

    // Compare pilots from both halves and place the higher score first
    while (i < n1 && j < n2) {
        // Using >= keeps the player who joined first on ties!
        if (leftScores[i] >= rightScores[j]) {
            names[k] = leftNames[i];
            scores[k] = leftScores[i];
            i++;
        } else {
            names[k] = rightNames[j];
            scores[k] = rightScores[j];
            j++;
        }
        k++;
    }

    // Copy any remaining pilots from the left half
    while (i < n1) {
        names[k] = leftNames[i];
        scores[k] = leftScores[i];
        i++;
        k++;
    }

    // Copy any remaining pilots from the right half
    while (j < n2) {
        names[k] = rightNames[j];
        scores[k] = rightScores[j];
        j++;
        k++;
    }
}

// Divides the Hall of Fame array in half recursively and merges them sorted
void mergeSortHall(string names[], int scores[], int left, int right) {
    // Base case: 0 or 1 element is already sorted
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    // Sort left half, sort right half, then merge both sorted halves
    mergeSortHall(names, scores, left, mid);
    mergeSortHall(names, scores, mid + 1, right);
    mergeHall(names, scores, left, mid, right);
}

void level7(string newPlayerName , int newPlayerScore) {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return;
    }

    string line;
    string word;
    int playerCount = 0;

    // Sized to 10005 to support the OEL maximum limit of 10,000 players
    string names[10005];
    int scores[10005];

    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        if (line == "[HALL]") {
            break;
        }
    }

    // Safety guard: stop if [HALL] header was missing in the file
    if (!file) {
        cout << "Error: HALL section not found!\n";
        return;
    }

    // Read "PLAYERS" and the total number of saved pilots
    file >> word >> playerCount;

    // Safety guard: prevent exceeding array bounds if file lists too many players
    if (playerCount > 10000) {
        playerCount = 10000;
    }

    // Read each pilot's name and score in the exact order they joined
    for (int i = 0; i < playerCount; i++) {
        file >> names[i] >> scores[i];
    }
    file.close();

    // Track whether a new player just finished playFullGame()
    bool hasNewPlayer = false;
    if (newPlayerName != "" && newPlayerScore >= 0) {
        names[playerCount] = newPlayerName;
        scores[playerCount] = newPlayerScore;
        playerCount++;
        hasNewPlayer = true;
    }

    // Sort all pilots in O(n log n) time (high score to low score, first-joined wins ties)
    if (playerCount > 1) {
        mergeSortHall(names, scores, 0, playerCount - 1);
    }

    // Print only the Top 10 pilots (as required by Level 7)
    cout << "========== HALL OF FAME (TOP 10) ==========" << endl;
    int displayLimit = 10;
    if (playerCount < 10) {
        displayLimit = playerCount;
    }

    for (int i = 0; i < displayLimit; i++) {
        cout << (i + 1) << ". " << names[i] << " - " << scores[i] << " pts";
        if (hasNewPlayer && names[i] == newPlayerName && scores[i] == newPlayerScore) {
            cout << " (You)";
        }
        cout <<endl;
    }

    // If a new player played the full game, find and print their exact rank
    if (hasNewPlayer) {
        int playerRank = -1;
        for (int i = 0; i < playerCount; i++) {
            if (names[i] == newPlayerName && scores[i] == newPlayerScore) {
                playerRank = i + 1;
                // Keep scanning if multiple entries share the same name/score,
                // because the new player was added at the end (last among ties)
            }
        }
        cout << "Pilot " << newPlayerName << "'s Rank: #" << playerRank
             << " out of " << playerCount << " players" << endl;
    }
}


void playFullGame() {
    string playerName;
    int totalScore = 0;
    int levelScore = 0;

    cout << "\n-- STARTING FULL GAME ---" << endl;
    cout << "Enter pilot name (no spaces): ";
    cin >> playerName;
    cin.ignore(10000, '\n');

    cout << "Welcome, Pilot " << playerName << "! Preparing Level 1..." << endl;

    // Level 1 (stops the entire game if GAME OVER or BROKEN MAP)
    levelScore = level1();
    if (levelScore < 0) {
        cout << "Mission failed at Level 1! Returning to menu..." << endl;
        return;
    }
    totalScore = totalScore + levelScore;
    cout << "Total Score so far: " << totalScore << " pts\n" << endl;

    // Level 2 (awards 0 points if door stays shut, game continues)
    levelScore = level2();
    totalScore = totalScore + levelScore;
    cout << "Total Score so far: " << totalScore << " pts\n" << endl;

    // Level 3 (awards 0 points if no path / not enough oxygen, game continues)
    levelScore = level3();
    totalScore = totalScore + levelScore;
    cout << "Total Score so far: " << totalScore << " pts\n" << endl;

    // Level 4
    levelScore = level4();
    if (levelScore > 0) {
        totalScore = totalScore + levelScore;
    }
    cout << "Total Score so far: " << totalScore << " pts\n" << endl;

    // Level 5
    levelScore = level5();
    if (levelScore > 0) {
        totalScore = totalScore + levelScore;
    }
    cout << "Total Score so far: " << totalScore << " pts\n" << endl;

    // Level 6 
     levelScore = level6();
    if (levelScore > 0) {
      totalScore = totalScore + levelScore;
     }
     cout << "Total Score so far: " << totalScore << " pts\n" << endl;

    // --- GAME COMPLETED & HALL OF FAME ---
    cout << "CONGRATULATIONS, PILOT " << playerName << "!" << endl;
    cout << "FINAL TOTAL SCORE: " << totalScore << " pts" << endl;

    // Show Hall of Fame with the new player's score added
    level7(playerName, totalScore);
}
void playOneLevel(){
    int choice;

    while (true) {
        cout << "\n--- PLAY ONE LEVEL ---" << endl;
        cout << " 1. Level 1 - Space Flight" << endl;
        cout << " 2. Level 2 - Airlock Door" << endl;
        cout << " 3. Level 3 - Rescue Maze" << endl;
        cout << " 4. Level 4 - Cargo Packing" << endl;
        cout << " 5. Level 5 - Signal Compression" << endl;
        cout << " 6. Level 6 - Network Rebuild" << endl;
        cout << " 7. Level 7 - Hall of Fame" << endl;
        cout << " 0. Back to Main Menu" << endl;

        cout << "Choose a level (0 to 7): ";
        if (!(cin >> choice)) {
            cin.clear();             
     // Reset error flag if user typed letters instead of a number
            cin.ignore(10000, '\n');
         // Clear the bad input from the buffer
            cout << "Oops! Pick a number from 0 to 7." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                level1();
                break;
            case 2:
                level2();
                break;
            case 3:
                level3();
                break;
            case 4:
                level4();
                break;
            case 5:
                level5();
                break;
            case 6:
                 level6();
                break;
            case 7:
                level7("", -1); 
                // Show Hall of Fame without adding a new player
                break;
            case 0:
                cout << "Returning to main menu..." << endl;
                return;
            default:
                cout << "Oops! Pick a number from 0 to 7." << endl;
        }
    }

}
void showHallOfFame(){
    level7("", -1);
}
// Extra Feature: Huffman Encoding and Decoding
void decodeHuffmanDemo() {
    ifstream file("sample_world.txt");
    if (!file) {
        cout << "Error: Could not open sample_world.txt\n";
        return;
    }

    string line;        
     // Temporary variable to hold each line read from the file
    string message = ""; 
    // Stores the secret message text after "TEXT "

    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        if (line == "[MESSAGE]") {
            break;
        }
    }
    if (!file) {
        cout << "Error: MESSAGE section not found!\n";
        return;
    }

    while (getline(file, line)) {
        if (line.empty() || line.substr(0, 2) == "//") {
            continue;
        }
        // Check if the line starts with "TEXT " (first 5 characters)
        if (line.size() > 5 && line.substr(0, 5) == "TEXT ") {
 // Grab everything after "TEXT " so spaces inside the message are preserved
            message = line.substr(5);
            break;
        }
    }
    file.close(); 
    if (message.empty()) {
        cout << "Error: No transmission message found!\n";
        return;
    }

    totalNodes = 0;
    qSize = 0;

    // Count how many times each unique character appears in the message
    char uniqueChars[200];
    int charFreqs[200];
    int uniqueCount = countCharacterFrequencies(message, uniqueChars, charFreqs);

    // Build the Huffman Tree using your existing Level 5 function and get the root index
    int root = buildHuffmanTree(uniqueChars, charFreqs, uniqueCount);

    // Array to store the binary string for each ASCII character
    string charCodes[256];

    // Manual stack arrays to walk down the Huffman Tree without recursion or pointers
    int nodeStack[200];     
    // Holds node indices waiting to be visited
    int depthStack[200];    
    // Holds how deep each node is from the root
    string codeStack[200];  
    // Holds the 0/1 path string built so far for each node
    int top = 0;            
    // Points to the next free slot at the top of the stack

// Push the root node onto the stack with depth 0 and an empty bit string
    nodeStack[top] = root;
    depthStack[top] = 0;
    codeStack[top] = "";
    top++;

// Walk through the tree until every leaf node's 0/1 code has been recorded
    while (top > 0) {
        top--; // Pop the top node off the stack
        int curr = nodeStack[top];
        int depth = depthStack[top];
        string currCode = codeStack[top];

  // Base case: both children are -1, so this node is a character leaf
        if (leftChild[curr] == -1 && rightChild[curr] == -1) {
// Edge case: if the message had only 1 unique character, give it code "0"
            if (depth == 0) {
                currCode = "0";
            }
// Save the final 0/1 code string in charCodes at this character's ASCII slot
            char letter = huffChar[curr];
            charCodes[letter] = currCode;
        } else {
    // Push right child onto the stack and append '1' to its path
            if (rightChild[curr] != -1) {
                nodeStack[top] = rightChild[curr];
                depthStack[top] = depth + 1;
                codeStack[top] = currCode + "1";
                top++;
            }
    // Push left child onto the stack and append '0' to its path
            if (leftChild[curr] != -1) {
                nodeStack[top] = leftChild[curr];
                depthStack[top] = depth + 1;
                codeStack[top] = currCode + "0";
                top++;
            }
        }
    }

    //Encode the original text into a single stream of 0s and 1s
    string encodedBits = "";
    for (int i = 0; i < (int)message.length(); i++) {
        char ch = message[i];
        encodedBits += charCodes[ch]; 
        // Append this character's Huffman bit code
    }

//Decode the 0s and 1s back into text by walking down the Huffman Tree
    string decodedMessage = "";
    int currentNode = root; 
    // Always start decoding from the root of the tree

    for (int i = 0; i < (int)encodedBits.length(); i++) {
// Edge case: if there was only 1 unique character in the entire message
        if (uniqueCount == 1) {
            decodedMessage += huffChar[root];
            continue;
        }

// '0' means step down to the left child; '1' means step down to the right child
        if (encodedBits[i] == '0') {
            currentNode = leftChild[currentNode];
        } else {
            currentNode = rightChild[currentNode];
        }

        // Once we hit a leaf node, we found a complete character!
        if (leftChild[currentNode] == -1 && rightChild[currentNode] == -1) {
            decodedMessage += huffChar[currentNode]; 
            // Add the decoded letter to the output
            currentNode = root;
            // Jump back to the root for the next letter
        }
    }

// Print the original message, compressed bit stream, and decoded result
    cout << "\n--- EXTRA FEATURE: HUFFMAN DECODE (LEVEL 5) ---" << endl;
    cout << "Original Message : " << message << endl;
    cout << "Encoded Bits     : " << encodedBits << endl;
    cout << "Decoded Message  : " << decodedMessage << endl;
    cout<<endl;
}
void showExtraFeatures(){
cout << "\n--- EXTRA FEATURE: LEVEL 5 HUFFMAN DECODE ---" << endl;
// Encodes the message into 0s and 1s, then decodes those bits back into text
    decodeHuffmanDemo();
}


// Function prototypes so menu() can call them before they are defined
void playFullGame();
void playOneLevel();
void showHallOfFame();
void showExtraFeatures();

//Menu table
void menu() {
    int button;

    while (true) {
        cout << "       ASTRO'S SPACE RESCUE        "<< endl;
        cout << " 1. Play full game                "<< endl;
        cout << " 2. Play one level                "<< endl;
        cout << " 3. Show Hall of Fame             "<< endl;
        cout << " 4. Extra features                "<< endl;
        cout << " 0. Exit                          "<< endl;

        cout << "Press a button: ";
        if (!(cin >> button)) {
            cin.clear();            
     // Reset error flag if user typed letters instead of a number
            cin.ignore(10000, '\n');
     // Discard invalid input from the buffer
            cout << "Oops! Pick 0 to 4." << endl;
            continue;
        }

        // If a letter was typed, cin breaks; reset it so the menu doesn't loop forever
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            button = -1;
        }

        switch (button) {
            case 1:
                playFullGame();
                break;
            case 2:
                playOneLevel();
                break;
            case 3:
                showHallOfFame();
                break;
            case 4:
                showExtraFeatures();
                break;
            case 0:
                cout << "Bye bye!"<< endl;
                return;
            default:
                cout << "Oops! Pick 0 to 4."<< endl;
        }
    }
}
int main() {
    menu();
    return 0;
}
