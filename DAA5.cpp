#include <iostream>
#include <climits>
#include <vector>
using namespace std;

/*
 Branch and Bound solution for TSP (Travelling Salesman Problem)
 ---------------------------------------------------------------
 This implementation uses a cost matrix and performs row/column reductions
 to compute lower bounds. It explores partial solutions using a simple
 priority mechanism (selects node with smallest current cost from a local
 stack array) and prunes branches whose lower bound exceeds the best known
 solution (final_res).

 Notes:
 - INT_MAX is used to represent 'infinite' / forbidden edges.
 - The algorithm stores intermediate nodes in a stack array and always
   selects the node with minimum 'cost' among active stack entries.
 - This file is a direct, commented rendition of the user's original code
   with explanatory comments for each block and variable.
*/

// Global data structures and parameters
int arr[50][50];         // working cost matrix (will be reduced)
int n;                   // number of nodes (cities)
int visited[50];         // visited marker array used while initializing
int path[50];            // (not used in the algorithm now but kept for compatibility)
int final_res = INT_MAX; // best (minimum) TSP tour cost found so far

// A node represents a state in the branch-and-bound search tree
struct node {
    int cost;                    // current lower bound cost for this node
    int arr[50][50];             // reduced cost matrix for this node
    int visited[50];             // visited status for this node
    int parent[50][50];          // copy of the matrix before reduction (used to retrieve edge costs)
    int last;                    // last visited city in the path for this node
    vector<int> path;            // sequence of cities visited in this node
};

// Simple fixed-size stack to hold search nodes; top is number of elements
node stack[50];
int top = 0; // current stack size
node result; // holds the final best node (path + cost)


// reduce: Performs row and column reduction on the provided cost matrix.
// It modifies the matrix in place and returns the total reduction cost
// which contributes to the node's lower bound.
int reduce(int arr[50][50]) {
    int row_reduction[50] = {0};
    int col_reduction[50] = {0};
    int cost = 0; // accumulated reduction cost (lower bound increment)

    // --- Row reduction ---
    // For each row, find the minimum finite element and subtract it from the row.
    // Accumulate the row minima into the reduction cost.
    for (int i = 0; i < n; i++) {
        int row_min = INT_MAX;
        for (int j = 0; j < n; j++) {
            if (arr[i][j] < row_min) {
                row_min = arr[i][j];
            }
        }
        // If entire row is INF (INT_MAX), skip. Otherwise subtract row_min
        // from every finite entry in the row and add row_min to cost.
        if (row_min != INT_MAX && row_min > 0) {
            row_reduction[i] = row_min;
            cost += row_min;
            for (int j = 0; j < n; j++) {
                if (arr[i][j] != INT_MAX) {
                    arr[i][j] -= row_min;
                }
            }
        }
    }

    // --- Column reduction ---
    // Same logic as row reduction but for columns.
    for (int j = 0; j < n; j++) {
        int col_min = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (arr[i][j] < col_min) {
                col_min = arr[i][j];
            }
        }
        if (col_min != INT_MAX && col_min > 0) {
            col_reduction[j] = col_min;
            cost += col_min;
            for (int i = 0; i < n; i++) {
                if (arr[i][j] != INT_MAX) {
                    arr[i][j] -= col_min;
                }
            }
        }
    }

    // Debugging / trace: print the reduced matrix so a developer can verify
    // the effect of reduction. INF represents INT_MAX entries.
    cout << "Reduced Matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (arr[i][j] == INT_MAX) {
                cout << "INF\t";
            } else {
                cout << arr[i][j] << "\t";
            }
        }
        cout << endl;
    }

    // Return the amount added to the lower bound due to reductions
    return cost;
}

int main() {
    // --- Input / problem definition ---
    // Example 1 (commented out) provided in the original code; kept for reference.
    // n = 5;
    // arr[0][0] = INT_MAX; arr[0][1] = 20; ...

    // Example 2: 4-city symmetric TSP instance (active example)
    n = 4;
    arr[0][0] = INT_MAX; arr[0][1] = 10; arr[0][2] = 15; arr[0][3] = 20;
    arr[1][0] = 10; arr[1][1] = INT_MAX; arr[1][2] = 35; arr[1][3] = 25;
    arr[2][0] = 15; arr[2][1] = 35; arr[2][2] = INT_MAX; arr[2][3] = 30;
    arr[3][0] = 20; arr[3][1] = 25; arr[3][2] = 30; arr[3][3] = INT_MAX;

    // Keep a copy of the original (non-reduced) matrix for reference
    int original[50][50];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            original[i][j] = arr[i][j];
        }
    }

    // --- Initial reduction and root node creation ---
    // Perform an initial reduction on the global matrix to compute a starting lower bound
    int initial = reduce(arr);

    // Initialize visited array: mark all nodes as unvisited, then mark the start node (0) as visited
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
    visited[0] = 1; // start TSP at node 0

    cout << "Initial reduction cost: " << initial << endl;

    // Prepare the root node for the search stack
    node temp;
    temp.cost = initial; // lower bound after initial reduction

    // Copy reduced matrix and visited array into the root node structure
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp.arr[i][j] = arr[i][j];
            temp.parent[i][j] = arr[i][j]; // parent stores pre-child state used for edge costs
        }
        temp.visited[i] = visited[i];
    }

    // Root path begins at city 0
    temp.path.push_back(0);
    temp.last = 0; // last visited city is 0

    // Push root into stack
    stack[top] = temp;
    top++;

    // --- Branch and Bound main loop ---
    // Continue until there are no nodes left in the stack
    while (top > 0) {
        // Select the node with minimum cost from the stack (linear search)
        int idx = 0;
        int min_cost = INT_MAX;
        for (int i = 0; i < top; i++) {
            if (stack[i].cost < min_cost) {
                min_cost = stack[i].cost;
                idx = i;
            }
        }

        // Extract the selected node (curr) and compact the stack
        node curr = stack[idx];
        for (int i = idx; i < top - 1; i++) {
            stack[i] = stack[i + 1];
        }
        top--;

        // If the current node's lower bound already exceeds the best known solution, prune it
        if (curr.cost >= final_res) {
            continue; // skip expanding this node
        }

        // Expand current node by trying to visit every unvisited city
        for (int i = 0; i < n; i++) {
            if (curr.visited[i]) {
                continue; // skip already visited cities
            }

            // Create child node by copying parent's matrices and visited state
            node child;
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    child.arr[r][c] = curr.arr[r][c];
                    child.parent[r][c] = curr.arr[r][c];
                }
                child.visited[r] = curr.visited[r];
            }

            // Mark this city as visited in child
            child.visited[i] = 1;

            // For the child's reduced matrix, forbid outgoing edges from the previous city
            // and incoming edges to the newly visited city by setting them to INF.
            for (int k = 0; k < n; k++) {
                child.arr[curr.last][k] = INT_MAX; // cannot go back to other nodes from last
            }
            for (int k = 0; k < n; k++) {
                child.arr[k][i] = INT_MAX; // cannot enter the new city from other nodes
            }

            // Also forbid returning from new city to the start until solution completion,
            // this is handled separately when all cities are visited.
            child.arr[i][0] = INT_MAX;

            // Cost added equals parent's edge cost from last -> i (stored in parent matrix)
            int cost_added = curr.cost + child.parent[curr.last][i];

            // Apply reduction to child's matrix to get additional lower bound increment
            int reduction_cost = reduce(child.arr);

            // Debug trace for developer visibility
            printf("Cost added: %d, Reduction cost: %d, Curr Cost: %d\n", cost_added, reduction_cost, curr.cost);

            // Total lower bound for child
            child.cost = cost_added + reduction_cost;
            child.last = i; // update last visited city

            // Build child's path by appending new city
            child.path = curr.path;
            child.path.push_back(i);

            // If child's lower bound is promising, either record a full solution or push for further expansion
            if (child.cost < final_res) {
                // Check if this child has visited all cities
                bool all_visited = true;
                for (int v = 0; v < n; v++) {
                    if (!child.visited[v]) {
                        all_visited = false;
                        break;
                    }
                }

                if (all_visited) {
                    // Compute actual tour cost by adding cost to return to start
                    int total_cost = child.cost + child.parent[child.last][0];
                    if (total_cost < final_res) {
                        final_res = total_cost; // update best solution
                        result = child;         // store best node
                        result.cost = final_res;
                    }
                } else {
                    // Push child into stack for later expansion
                    stack[top] = child;
                    top++;
                }
            }
        }
    }

    // --- Output final result ---
    cout << "Optimal Path: ";
    for (int i = 0; i < result.path.size(); i++) {
        cout << result.path[i] << " ";
    }
    cout << endl;
    cout << "Minimum cost of TSP: " << final_res << endl;

    return 0;
}
