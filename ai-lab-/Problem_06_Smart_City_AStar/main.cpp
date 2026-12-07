// Problem 06: Smart City Navigation System using A* Search
// Algorithm: A* Search (Road Distances + Straight-Line Heuristic)

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

struct Road { int to; double dist; };

int main() {
    cout << "====================================================\n";
    cout << "Problem 06: Smart City Navigation (A* Search)\n";
    cout << "====================================================\n\n";

    vector<string> names = {"City_Center", "Tech_Park", "Metro_Hub", "University", "Mall", "Harbor", "Airport"};
    vector<double> h = {11, 8, 8, 5, 4, 3, 0};
    int n = static_cast<int>(names.size());
    vector<vector<Road>> graph(n);
    auto road = [&](int u, int v, double d) { graph[u].push_back({v, d}); graph[v].push_back({u, d}); };
    road(0, 1, 4); road(0, 2, 3); road(1, 3, 5); road(1, 4, 6);
    road(2, 4, 4); road(2, 5, 7); road(3, 6, 6); road(4, 6, 5); road(5, 6, 3);

    int start = 0, goal = 6;
    using PQItem = tuple<double, double, int, int>;
    priority_queue<PQItem, vector<PQItem>, greater<PQItem>> pq;
    vector<double> bestG(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1), closed;
    set<int> openSet;

    bestG[start] = 0.0;
    pq.push({h[start], 0.0, start, -1});
    openSet.insert(start);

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

        if (u != goal) {
            for (const Road& r : graph[u]) {
                if (find(closed.begin(), closed.end(), r.to) != closed.end()) continue;
                double ng = g + r.dist;
                if (ng < bestG[r.to]) {
                    bestG[r.to] = ng;
                    pq.push({ng + h[r.to], ng, r.to, u});
                    openSet.insert(r.to);
                }
            }
        }

        cout << "Iteration " << iter << " (Expanded " << names[u] << ", g=" << g << ", f=" << f << "):\n  OPEN   : [";
        bool first = true;
        for (int x : openSet) { if (!first) cout << ", "; cout << names[x]; first = false; }
        cout << "]\n  CLOSED : [";
        for (int i = 0; i < static_cast<int>(closed.size()); ++i) {
            if (i > 0) cout << ", "; cout << names[closed[i]];
        }
        cout << "]\n\n";

        if (u == goal) { found = true; break; }
    }

    cout << "----------------------------------------------------\n";
    if (found) {
        vector<int> path;
        for (int c = goal; c != -1; c = parent[c]) path.push_back(c);
        reverse(path.begin(), path.end());
        cout << "Optimal Route : ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> "; cout << names[path[i]];
        }
        cout << "\nTotal Distance: " << bestG[goal] << " km\n";
    }
    return 0;
}
