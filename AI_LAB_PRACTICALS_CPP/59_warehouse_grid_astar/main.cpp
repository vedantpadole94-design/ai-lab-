// Practical No: 59
// Practical Title: 6x6 Warehouse Grid Robot Navigation using A* Search
// Algorithm Used: A* Search (Manhattan Distance Heuristic)
// Objective: Find the shortest collision-free path from S to G on a 6x6 warehouse grid using 4-directional movement.

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

struct GridNode {
    int f;
    int g;
    int r;
    int c;
    bool operator>(const GridNode& o) const {
        return f > o.f;
    }
};

int manhattan(pair<int, int> a, pair<int, int> b) {
    return abs(a.first - b.first) + abs(a.second - b.second);
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 59\n";
    cout << "6x6 WAREHOUSE ROBOT NAVIGATION (A*)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: A* Search (f(n) = g(n) + h(n), Manhattan Heuristic)\n\n";

    // 0 = free cell, 1 = obstacle
    vector<vector<int>> grid = {
        {0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0}
    };

    pair<int, int> start = {0, 0};
    pair<int, int> goal = {5, 5};
    int rows = 6, cols = 6;

    int dr[4] = {-1, 1, 0, 0}; // up, down, left, right
    int dc[4] = {0, 0, -1, 1};

    priority_queue<GridNode, vector<GridNode>, greater<GridNode>> pq;
    vector<vector<int>> gScore(rows, vector<int>(cols, numeric_limits<int>::max()));
    vector<vector<bool>> closed(rows, vector<bool>(cols, false));
    vector<vector<pair<int, int>>> parent(rows, vector<vector<pair<int, int>>>::value_type(cols, {-1, -1}));
    map<pair<int, int>, int> openMap;
    vector<pair<int, int>> closedOrder;

    int hStart = manhattan(start, goal);
    gScore[start.first][start.second] = 0;
    pq.push({hStart, 0, start.first, start.second});
    openMap[start] = hStart;

    bool found = false;
    int iter = 0;

    while (!pq.empty()) {
        GridNode curr = pq.top();
        pq.pop();
        if (closed[curr.r][curr.c]) continue;

        iter++;
        openMap.erase({curr.r, curr.c});
        closed[curr.r][curr.c] = true;
        closedOrder.push_back({curr.r, curr.c});

        if (curr.r == goal.first && curr.c == goal.second) {
            found = true;
            break;
        }

        for (int d = 0; d < 4; ++d) {
            int nr = curr.r + dr[d], nc = curr.c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                grid[nr][nc] == 0 && !closed[nr][nc]) {
                int newG = curr.g + 1;
                if (newG < gScore[nr][nc]) {
                    gScore[nr][nc] = newG;
                    parent[nr][nc] = {curr.r, curr.c};
                    int fVal = newG + manhattan({nr, nc}, goal);
                    openMap[{nr, nc}] = fVal;
                    pq.push({fVal, newG, nr, nc});
                }
            }
        }
    }

    cout << "Iterations Taken : " << iter << "\n";
    cout << "Nodes Explored   : " << closedOrder.size() << "\n\n";

    if (found) {
        vector<pair<int, int>> path;
        pair<int, int> c = goal;
        while (c.first != -1) {
            path.push_back(c);
            if (c == start) break;
            c = parent[c.first][c.second];
        }
        reverse(path.begin(), path.end());

        vector<vector<char>> view(rows, vector<char>(cols, '0'));
        for (int r = 0; r < rows; ++r)
            for (int col = 0; col < cols; ++col)
                if (grid[r][col] == 1) view[r][col] = '1';
        for (const auto& cell : path) view[cell.first][cell.second] = '*';
        view[start.first][start.second] = 'S';
        view[goal.first][goal.second] = 'G';

        cout << "--- WAREHOUSE 6x6 GRID WITH OPTIMAL A* PATH ---\n";
        cout << "Legend: S=Start, G=Goal, *=Path, 1=Obstacle, 0=Free\n\n";
        for (int r = 0; r < rows; ++r) {
            cout << "  ";
            for (int col = 0; col < cols; ++col) cout << view[r][col] << " ";
            cout << "\n";
        }

        cout << "\nOptimal Path: ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << "(" << path[i].first << "," << path[i].second << ")";
        }
        cout << "\nTotal Steps (Cost): " << gScore[goal.first][goal.second] << "\n";
    } else {
        cout << "Goal G is unreachable from S.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
