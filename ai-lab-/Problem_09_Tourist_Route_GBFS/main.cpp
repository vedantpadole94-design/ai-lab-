// Problem 09: Tourist Route Recommendation System using Greedy Best First Search
// Algorithm: Greedy Best First Search (f(n) = h(n))

#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

struct Edge { int to; double dist; };

int main() {
    cout << "====================================================\n";
    cout << "Problem 09: Tourist Route (Greedy Best First Search)\n";
    cout << "====================================================\n\n";

    vector<string> names = {
        "Grand_Hotel", "City_Museum", "Botanical_Garden",
        "Old_Fort", "Art_Gallery", "Lake_View", "Heritage_Palace"
    };
    vector<double> h = {10, 8, 6, 5, 4, 5, 0};
    int n = static_cast<int>(names.size());
    vector<vector<Edge>> g(n);
    auto add = [&](int u, int v, double d) { g[u].push_back({v, d}); g[v].push_back({u, d}); };
    add(0, 1, 3); add(0, 2, 8); add(1, 3, 4); add(1, 4, 6);
    add(2, 5, 4); add(2, 4, 5); add(3, 6, 5); add(4, 6, 4); add(5, 6, 6);

    int start = 0, goal = 6;
    using PQItem = tuple<double, int, int>; // h, node, parent
    priority_queue<PQItem, vector<PQItem>, greater<PQItem>> pq;
    vector<int> parent(n, -1), closed;
    set<int> openSet, seen;

    pq.push({h[start], start, -1});
    openSet.insert(start);
    seen.insert(start);

    int iter = 0;
    bool found = false;
    while (!pq.empty()) {
        auto [hv, u, par] = pq.top();
        pq.pop();

        iter++;
        openSet.erase(u);
        closed.push_back(u);
        parent[u] = par;

        if (u != goal) {
            for (const Edge& e : g[u]) {
                if (!seen.count(e.to)) {
                    seen.insert(e.to);
                    pq.push({h[e.to], e.to, u});
                    openSet.insert(e.to);
                }
            }
        }

        cout << "Iteration " << iter << " (Expanded " << names[u] << ", h=" << hv << "):\n  OPEN  : [";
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
        double totalDist = 0.0;
        for (int i = 0; i + 1 < static_cast<int>(path.size()); ++i) {
            for (const Edge& e : g[path[i]]) if (e.to == path[i + 1]) totalDist += e.dist;
        }
        cout << "GBFS Route     : ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> "; cout << names[path[i]];
        }
        cout << "\nRoute Distance : " << totalDist << " km\n";
    }
    return 0;
}
