#include <iostream>
using namespace std;

// Utility function to get the maximum of two numbers
int getMax(int a, int b) {
    return (a > b) ? a : b;
}

int main() {
    int totalItems, maxCapacity;

    cout << "Enter number of items: ";
    cin >> totalItems;

    cout << "Enter capacity of knapsack: ";
    cin >> maxCapacity;

    int itemValue[20], itemWeight[20];

    cout << "Enter values of items:\n";
    for (int i = 0; i < totalItems; i++)
        cin >> itemValue[i];

    cout << "Enter weights of items:\n";
    for (int i = 0; i < totalItems; i++)
        cin >> itemWeight[i];

    int profitTable[21][21]; // profitTable[i][w] → max profit using first i items and capacity w

    // Step 1: Build the Dynamic Programming table
    for (int item = 0; item <= totalItems; item++) {
        for (int capacity = 0; capacity <= maxCapacity; capacity++) {

            if (item == 0 || capacity == 0)
                profitTable[item][capacity] = 0;

            else if (itemWeight[item - 1] <= capacity)
                profitTable[item][capacity] = getMax(
                    itemValue[item - 1] + profitTable[item - 1][capacity - itemWeight[item - 1]],
                    profitTable[item - 1][capacity]
                );
            else
                profitTable[item][capacity] = profitTable[item - 1][capacity];
        }
    }

    cout << "\nMaximum Profit (0/1 Knapsack) = " << profitTable[totalItems][maxCapacity] << endl;

    // Step 2: Identify which items are included (Backtracking)
    int remainingCapacity = maxCapacity;
    cout << "\nItems included in the knapsack are:\n";

    for (int item = totalItems; item > 0 && remainingCapacity > 0; item--) {
        if (profitTable[item][remainingCapacity] != profitTable[item - 1][remainingCapacity]) {
            // This item is included
            cout << "Item " << item
                 << " (Value = " << itemValue[item - 1]
                 << ", Weight = " << itemWeight[item - 1] << ")\n";
            remainingCapacity -= itemWeight[item - 1];
        }
    }

    // Optional: Display DP table for reference
    cout << "\nDynamic Programming Table:\n";
    for (int i = 0; i <= totalItems; i++) {
        for (int w = 0; w <= maxCapacity; w++) {
            cout << profitTable[i][w] << "\t";
        }
        cout << endl;
    }

    return 0;
}
