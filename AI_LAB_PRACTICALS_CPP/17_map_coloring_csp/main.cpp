// Practical No: 17
// Practical Title: Map Coloring of Seven Neighboring States using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Color 7 neighboring states using Red, Green, Blue, and Yellow so no two adjacent states match.

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool isSafeColor(int state, int color, const vector<int>& assigned,
                 const vector<vector<int>>& adj) {
    for (int nbr : adj[state]) {
        if (assigned[nbr] == color) return false;
    }
    return true;
}

bool solveMapColoring(int state, int numStates, int numColors,
                      vector<int>& assigned, const vector<vector<int>>& adj) {
    if (state == numStates) return true;

    for (int c = 0; c < numColors; ++c) {
        if (isSafeColor(state, c, assigned, adj)) {
            assigned[state] = c;
            if (solveMapColoring(state + 1, numStates, numColors, assigned, adj)) {
                return true;
            }
            assigned[state] = -1;
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 17\n";
    cout << "MAP COLORING OF SEVEN STATES (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<string> colors = {"Red", "Green", "Blue", "Yellow"};
    vector<string> states = {
        "State_A", "State_B", "State_C", "State_D", "State_E", "State_F", "State_G"
    };

    // Adjacency list for the 7 neighboring states
    vector<vector<int>> adj = {
        {1, 2, 3},       // State_A
        {0, 2, 4},       // State_B
        {0, 1, 3, 4, 5}, // State_C
        {0, 2, 5, 6},    // State_D
        {1, 2, 5},       // State_E
        {2, 3, 4, 6},    // State_F
        {3, 5}           // State_G
    };

    int n = static_cast<int>(states.size());
    vector<int> assigned(n, -1);

    if (solveMapColoring(0, n, static_cast<int>(colors.size()), assigned, adj)) {
        cout << left << setw(12) << "State" << setw(12) << "Color" << "Neighbor Colors\n";
        cout << "-----------------------------------------------------\n";
        for (int i = 0; i < n; ++i) {
            cout << left << setw(12) << states[i] << setw(12) << colors[assigned[i]];
            for (int k = 0; k < static_cast<int>(adj[i].size()); ++k) {
                if (k > 0) cout << ", ";
                int nbr = adj[i][k];
                cout << states[nbr] << ":" << colors[assigned[nbr]];
            }
            cout << "\n";
        }

        bool valid = true;
        for (int i = 0; i < n; ++i) {
            for (int nbr : adj[i]) {
                if (assigned[i] == assigned[nbr]) valid = false;
            }
        }
        cout << "\nConstraint Verification: " << (valid ? "PASSED (0 adjacent conflicts)" : "FAILED") << "\n";
    } else {
        cout << "No valid 4-coloring found.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
