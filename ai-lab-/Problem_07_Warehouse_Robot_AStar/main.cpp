// Problem 07: Autonomous Warehouse Robot Grid Navigation using A* Search
// Algorithm: A* Search on 2D Obstacle Grid (Manhattan Distance Heuristic)

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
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
    cout << "Problem 07: Warehouse Robot Navigation (A* Grid)\n";
    cout << "====================================================\n\n";

    vector<vector<int>> grid = {
        {0, 0, 0, 1, 0},
        {1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };
    int rows = 5, cols = 5;
    int sr = 0, sc = 0, gr = 4, gc = 4;

    auto id = [&](int r, int c) { return r * cols + c; };
    int total = rows * cols;
    int start = id(sr, sc), goal = id(gr, gc);

    using PQItem = tuple<int, int, int, int>; // f, g, node, parent
    priority_queue<PQItem, vector<PQItem>, greater<PQItem>> pq;
    vector<int> bestG(total, numeric_limits<int>::max()), parent(total, -1), closed;
    set<int> openSet;

    int h0 = manhattan(sr, sc, gr, gc);
    bestG[start] = 0;
    pq.push({h0, 0, start, -1});
    openSet.insert(start);

    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    int iter = 0;
    bool found = false;

    while (!pq.empty()) {
        auto [f, g, u, par] = pq.top();
        pq.pop();
        if (find(closed.begin(), closed.end(), u) != closed.end()) continue;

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
                    if (find(closed.begin(), closed.end(), v) != closed.end()) continue;
                    int ng = g + 1;
                    if (ng < bestG[v]) {
                        bestG[v] = ng;
                        pq.push({ng + manhattan(nr, nc, gr, gc), ng, v, u});
                        openSet.insert(v);
                    }
                }
            }
        }

        cout << "Iteration " << iter << " (" << r << "," << c << ") g=" << g << " f=" << f << ":\n  OPEN  : [";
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

        vector<pair<int, int>> path;
        for (int curr = goal; curr != -1; curr = parent[curr]) {
            path.push_back({curr / cols, curr % cols});
            view[curr / cols][curr % cols] = '*';
        }
        reverse(path.begin(), path.end());
        view[sr][sc] = 'S';
        view[gr][gc] = 'G';

        cout << "----------------------------------------------------\n";
        cout << "GRID WITH OPTIMAL PATH (S=Start, G=Goal, *=Path, 1=Obstacle)\n";
        for (int r = 0; r < rows; ++r) {
            cout << "  ";
            for (int c = 0; c < cols; ++c) cout << view[r][c] << ' ';
            cout << "\n";
        }
        cout << "\nOptimal Steps: " << bestG[goal] << "\n";
    }
    return 0;
}
