// Problem 18: Map Coloring of Seven States using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool isSafeColor(int s, int c, const vector<int>& assign, const vector<vector<int>>& adj) {
    for (int nbr : adj[s]) {
        if (assign[nbr] == c) return false;
    }
    return true;
}

bool solveColor(int s, const vector<string>& states, const vector<string>& colors,
                const vector<vector<int>>& adj, vector<int>& assign, int& step) {
    if (s == static_cast<int>(states.size())) return true;

    cout << "Step " << ++step << " | Variable: " << states[s]
         << " | Domain: [Red, Green, Blue, Yellow]\n";

    for (int c = 0; c < static_cast<int>(colors.size()); ++c) {
        bool ok = isSafeColor(s, c, assign, adj);
        cout << "  Try " << colors[c] << " -> Adjacent Check: " << (ok ? "PASS" : "CONFLICT") << "\n";
        if (ok) {
            assign[s] = c;
            cout << "  Assign: " << states[s] << " = " << colors[c] << "\n";
            if (solveColor(s + 1, states, colors, adj, assign, step)) return true;
            assign[s] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 18: Map Coloring of 7 States (CSP)\n";
    cout << "====================================================\n\n";

    vector<string> colors = {"Red", "Green", "Blue", "Yellow"};
    vector<string> states = {"State_A", "State_B", "State_C", "State_D", "State_E", "State_F", "State_G"};
    vector<vector<int>> adj = {
        {1, 2, 3}, {0, 2, 4}, {0, 1, 3, 4, 5}, {0, 2, 5, 6},
        {1, 2, 5}, {2, 3, 4, 6}, {3, 5}
    };
    vector<int> assign(states.size(), -1);
    int step = 0;

    if (solveColor(0, states, colors, adj, assign, step)) {
        cout << "\n--- VALID MAP COLORING ---\n";
        for (int i = 0; i < static_cast<int>(states.size()); ++i) {
            cout << "  " << states[i] << " -> " << colors[assign[i]] << "\n";
        }
    }
    return 0;
}
