// Problem 23: N-Queens Problem using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

bool isSafe(int row, int col, const vector<int>& cols) {
    for (int r = 0; r < row; ++r) {
        if (cols[r] == col || abs(r - row) == abs(cols[r] - col)) return false;
    }
    return true;
}

bool solveNQueens(int row, int n, vector<int>& cols, int& step) {
    if (row == n) return true;
    if (step < 30) {
        cout << "Step " << ++step << " | Variable: Row_" << row << " | Domain: [0.." << (n - 1) << "]\n";
    } else {
        ++step;
    }

    for (int c = 0; c < n; ++c) {
        bool ok = isSafe(row, c, cols);
        if (step <= 30) {
            cout << "  Try col=" << c << " -> Check: " << (ok ? "PASS" : "ATTACK") << "\n";
        }
        if (ok) {
            cols[row] = c;
            if (solveNQueens(row + 1, n, cols, step)) return true;
            cols[row] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 23: N-Queens Problem (N = 8, CSP)\n";
    cout << "====================================================\n\n";

    int n = 8, step = 0;
    vector<int> cols(n, -1);

    if (solveNQueens(0, n, cols, step)) {
        cout << "\n(Total Backtracking Variable Steps: " << step << ")\n";
        cout << "\n--- 8-QUEENS SOLUTION BOARD ---\n";
        for (int r = 0; r < n; ++r) {
            cout << "  ";
            for (int c = 0; c < n; ++c) cout << (cols[r] == c ? "Q " : ". ");
            cout << "\n";
        }
    }
    return 0;
}
