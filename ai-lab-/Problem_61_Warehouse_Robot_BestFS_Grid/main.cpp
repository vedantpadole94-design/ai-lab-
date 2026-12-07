// Problem 61: 6x6 Warehouse Robot Grid Navigation using Best First Search
// Algorithm: Greedy Best First Search (f(n) = h(n), Manhattan Distance, 4-Directional)

#include <algorithm>
#include <cmath>
#include <iostream>
#include <queue>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

int manhattan(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2);
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 61: 6x6 Warehouse Robot (Best First Search)\n";
    cout << "====================================================\n\n";

    vector<vector<int>> grid = {
        {0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0}
    };
    int rows = 6, cols = 6;
    int sr = 0, sc = 0, gr = 5, gc = 5;
    auto id = [&](int r, int c) { return r * cols + c; };
    int start = id(sr, sc), goal = id(gr, gc);

    using PQItem = tuple<int, int, int>; // h, node, parent
    priority_queue<PQItem, vector<PQItem>, greater<PQItem>> pq;
    vector<int> parent(rows * cols, -1), closed;
    set<int> openSet, seen;

    pq.push({manhattan(sr, sc, gr, gc), start, -1});
    openSet.insert(start);
    seen.insert(start);

    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int iter = 0;
    bool found = false;

    while (!pq.empty()) {
        auto [hv, u, par] = pq.top();
        pq.pop();

        iter++;
        openSet.erase(u);
        closed.push_back(u);
        parent[u] = par;
        int r = u / cols, c = u % cols;

        if (u != goal) {
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 0) {
                    int v = id(nr, nc);
                    if (!seen.count(v)) {
                        seen.insert(v);
                        pq.push({manhattan(nr, nc, gr, gc), v, u});
                        openSet.insert(v);
                    }
                }
            }
        }

        cout << "Iteration " << iter << " (" << r << "," << c << ") h=" << hv << ":\n  OPEN  : [";
        bool first = true;
        for (int x : openSet) { if (!first) cout << ", "; cout << "(" << (x / cols) << "," << (x % cols) << ")"; first = false; }
        cout << "]\n  CLOSED: [";
        for (int i = 0; i < static_cast<int>(closed.size()); ++i) {
            if (i > 0) cout << ", "; cout << "(" << (closed[i] / cols) << "," << (closed[i] % cols) << ")";
        }
        cout << "]\n\n";

        if (u == goal) { found = true; break; }
    }

    if (found) {
        vector<vector<char>> view(rows, vector<char>(cols, '0'));
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (grid[r][c] == 1) view[r][c] = '1';
        int steps = 0;
        for (int curr = goal; curr != -1; curr = parent[curr]) {
            view[curr / cols][curr % cols] = '*';
            steps++;
        }
        view[sr][sc] = 'S';
        view[gr][gc] = 'G';

        cout << "--- FINAL 6x6 WAREHOUSE GRID (BEST FIRST) ---\n";
        for (int r = 0; r < rows; ++r) {
            cout << "  ";
            for (int c = 0; c < cols; ++c) cout << view[r][c] << ' ';
            cout << "\n";
        }
        cout << "\nTotal Steps: " << (steps - 1) << "\n";
    }
    return 0;
}
