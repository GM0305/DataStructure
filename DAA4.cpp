#include <iostream>
using namespace std;

int n;
int board[10][10];

void printboard() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if(board[i][j]==1) cout<<"Q";
            else cout<<". ";
        }
        cout << endl;
    }
    cout << endl;
}

bool isSafe(int row, int col) {
    int i, j;
    // same row on left
    for (i = 0; i < col; i++)
        if (board[row][i] == 1) return false;

    // upper-left diagonal
    for (i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j] == 1) return false;

    // lower-left diagonal
    for (i = row, j = col; i < n && j >= 0; i++, j--)
        if (board[i][j] == 1) return false;

    return true;
}

bool solveNQ(int col) {
    if (col >= n) return true; // all queens placed

    for (int i = 0; i < n; i++) {
        if (isSafe(i, col)) {
            board[i][col] = 1;            // place queen

            if (solveNQ(col + 1))        // recurse only if placed
                return true;

            board[i][col] = 0;           // backtrack
        }
    }
    return false; // no placement possible in this column
}

int main() {
    cout << "Enter N: ";
    cin >> n;

    if (n <= 0 || n > 10) {
        cout << "Please enter N in range 1..10\n";
        return 1;
    }

    // initialize board
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            board[i][j] = 0;

    if (solveNQ(0))
        printboard();
    else
        cout << "No solution!\n";

    return 0;
}
