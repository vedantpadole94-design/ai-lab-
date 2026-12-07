// Practical No: 60
// Practical Title: 6x6 Warehouse Grid Robot Navigation using Best First Search
// Algorithm Used: Greedy Best First Search (Manhattan Distance Heuristic)
// Objective: Navigate a 6x6 warehouse grid from S to G avoiding obstacles using 4-directional Best First Search.

#include <algorithm>
#include <cmath>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

struct BFSGridNode {
    int h;
    int r;
    int c;
    bool operator>(const BFSGridNode& o) const {
        return h > o.h;
    }
};

int manhattan(pair<int, int> a, pair<int, int> b) {
    return abs(a.first - b.first) + abs(a.second - b.second);
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 60\n";
    cout << "6x6 WAREHOUSE ROBOT (BEST FIRST SEARCH)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Greedy Best First Search (f(n) = h(n), Manhattan)\n\n";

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

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    priority_queue<BFSGridNode, vector<BFSGridNode>, greater<BFSGridNode>> pq;
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    vector<vector<pair<int, int>>> parent(rows, vector<pair<int, int>>(cols, {-1, -1}));
    vector<pair<int, int>> visitedOrder;

    pq.push({manhattan(start, goal), start.first, start.second});
    visited[start.first][start.second] = true;

    bool found = false;
    while (!pq.empty()) {
        BFSGridNode curr = pq.top();
        pq.pop();
        visitedOrder.push_back({curr.r, curr.c});

        if (curr.r == goal.first && curr.c == goal.second) {
            found = true;
            break;
        }

        for (int d = 0; d < 4; ++d) {
            int nr = curr.r + dr[d], nc = curr.c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                grid[nr][nc] == 0 && !visited[nr][nc]) {
                visited[nr][nc] = true;
                parent[nr][nc] = {curr.r, curr.c};
                pq.push({manhattan({nr, nc}, goal), nr, nc});
            }
        }
    }

    cout << "Visited Cells Count: " << visitedOrder.size() << "\n\n";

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

        cout << "--- WAREHOUSE 6x6 GRID WITH BEST FIRST SEARCH PATH ---\n";
        cout << "Legend: S=Start, G=Goal, *=Path, 1=Obstacle, 0=Free\n\n";
        for (int r = 0; r < rows; ++r) {
            cout << "  ";
            for (int col = 0; col < cols; ++col) cout << view[r][col] << " ";
            cout << "\n";
        }

        cout << "\nVisited Sequence : ";
        for (int i = 0; i < static_cast<int>(visitedOrder.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << "(" << visitedOrder[i].first << "," << visitedOrder[i].second << ")";
        }
        cout << "\nFinal Route      : ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << "(" << path[i].first << "," << path[i].second << ")";
        }
        cout << "\nTotal Steps      : " << (path.size() - 1) << "\n";
    } else {
        cout << "Goal G is unreachable from S.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
