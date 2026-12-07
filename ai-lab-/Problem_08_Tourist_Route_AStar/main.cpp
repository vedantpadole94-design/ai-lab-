// Problem 08: Tourist Route Recommendation System using A* Search
// Algorithm: A* Search (f(n) = g(n) + h(n))

#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

struct Edge { int to; double dist; };

int main() {
    cout << "====================================================\n";
    cout << "Problem 08: Tourist Route Recommendation (A*)\n";
    cout << "====================================================\n\n";

    vector<string> names = {
        "Grand_Hotel", "City_Museum", "Botanical_Garden",
        "Old_Fort", "Art_Gallery", "Lake_View", "Heritage_Palace"
    };
    vector<double> h = {10, 8, 6, 5, 4, 5, 0};
    int n = static_cast<int>(names.size());
    vector<vector<Edge>> g(n);
    auto add = [&](int u, int v, double d) { g[u].push_back({v, d}); g[v].push_back({u, d}); };
    add(0, 1, 3); add(0, 2, 5); add(1, 3, 4); add(1, 4, 6);
    add(2, 5, 4); add(2, 4, 3); add(3, 6, 5); add(4, 6, 4); add(5, 6, 6);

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
        auto [f, curG, u, par] = pq.top();
        pq.pop();
        if (find(closed.begin(), closed.end(), u) != closed.end()) continue;

        iter++;
        openSet.erase(u);
        closed.push_back(u);
        parent[u] = par;

        if (u != goal) {
            for (const Edge& e : g[u]) {
                if (find(closed.begin(), closed.end(), e.to) != closed.end()) continue;
                double ng = curG + e.dist;
                if (ng < bestG[e.to]) {
                    bestG[e.to] = ng;
                    pq.push({ng + h[e.to], ng, e.to, u});
                    openSet.insert(e.to);
                }
            }
        }

        cout << "Iteration " << iter << " (Expanded " << names[u] << ", g=" << curG << ", f=" << f << "):\n  OPEN  : [";
        bool first = true;
        for (int x : openSet) { if (!first) cout << ", "; cout << names[x]; first = false; }
        cout << "]\n  CLOSED: [";
        for (int i = 0; i < static_cast<int>(closed.size()); ++i) {
            if (i > 0) cout << ", "; cout << names[closed[i]];
        }
        cout << "]\n\n";

        if (u == goal) { found = true; break; }
    }

    if (found) {
        vector<int> path;
        for (int c = goal; c != -1; c = parent[c]) path.push_back(c);
        reverse(path.begin(), path.end());
        cout << "Recommended Route: ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> "; cout << names[path[i]];
        }
        cout << "\nTotal Distance   : " << bestG[goal] << " km\n";
    }
    return 0;
}
