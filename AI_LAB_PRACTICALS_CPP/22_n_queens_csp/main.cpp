// Practical No: 22
// Practical Title: N-Queens Problem using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Place N queens on an N x N chessboard so that no two queens attack each other.

#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

bool isQueenSafe(int row, int col, const vector<int>& boardCols) {
    for (int prevRow = 0; prevRow < row; ++prevRow) {
        int prevCol = boardCols[prevRow];
        if (prevCol == col) return false;
        if (abs(prevRow - row) == abs(prevCol - col)) return false;
    }
    return true;
}

bool solveNQueens(int row, int n, vector<int>& boardCols) {
    if (row == n) return true;

    for (int col = 0; col < n; ++col) {
        if (isQueenSafe(row, col, boardCols)) {
            boardCols[row] = col;
            if (solveNQueens(row + 1, n, boardCols)) return true;
            boardCols[row] = -1;
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 22\n";
    cout << "N-QUEENS PROBLEM USING CSP\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    int n = 8;
    cout << "Board Size (N): " << n << " x " << n << "\n\n";

    vector<int> boardCols(n, -1);
    if (solveNQueens(0, n, boardCols)) {
        cout << "--- SOLUTION BOARD ---\n";
        for (int r = 0; r < n; ++r) {
            cout << "  ";
            for (int c = 0; c < n; ++c) {
                cout << (boardCols[r] == c ? "Q " : ". ");
            }
            cout << "\n";
        }

        cout << "\nQueen Columns (Row 0..7): [";
        for (int r = 0; r < n; ++r) {
            if (r > 0) cout << ", ";
            cout << boardCols[r];
        }
        cout << "]\n";

        bool valid = true;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (boardCols[i] == boardCols[j] || abs(i - j) == abs(boardCols[i] - boardCols[j])) {
                    valid = false;
                }
            }
        }
        cout << "Constraint Verification : " << (valid ? "PASSED (0 attacks)" : "FAILED") << "\n";
    } else {
        cout << "No solution exists for N = " << n << ".\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
