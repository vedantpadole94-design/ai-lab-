// Problem 01: Emergency Ambulance Dispatch using A* Search
// Algorithm: A* Search (f(n) = g(n) + h(n) with Euclidean GPS Heuristic)

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <set>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

struct Coord {
    double x, y;
};

struct Edge {
    int to;
    double timeMin;
};

double heuristic(int u, int goal, const vector<Coord>& coords) {
    double dx = coords[goal].x - coords[u].x;
    double dy = coords[goal].y - coords[u].y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 01: Emergency Ambulance Dispatch (A* Search)\n";
    cout << "====================================================\n\n";

    // City intersections (0=S, 1=A, 2=B, 3=C, 4=D, 5=E, 6=G)
    vector<string> names = {"S", "A", "B", "C", "D", "E", "G"};
    vector<Coord> coords = {
        {0.0, 0.0}, {2.0, 1.0}, {1.0, 3.0}, {4.0, 2.0},
        {3.0, 5.0}, {6.0, 4.0}, {7.0, 6.0}
    };

    int n = static_cast<int>(names.size());
    vector<vector<Edge>> graph(n);
    auto addRoad = [&](int u, int v, double w) {
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    };
    addRoad(0, 1, 3.0); addRoad(0, 2, 4.0);
    addRoad(1, 3, 3.0); addRoad(1, 4, 5.0);
    addRoad(2, 4, 3.0); addRoad(3, 5, 4.0);
    addRoad(4, 5, 3.0); addRoad(4, 6, 6.0);
    addRoad(5, 6, 4.0);

    int start = 0, goal = 6;

    // Priority queue stores tuple<f, g, node, parent>
    using PQItem = tuple<double, double, int, int>;
    priority_queue<PQItem, vector<PQItem>, greater<PQItem>> pq;

    vector<double> bestG(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);
    set<int> openSet;
    vector<int> closedList;

    double h0 = heuristic(start, goal, coords);
    bestG[start] = 0.0;
    pq.push({h0, 0.0, start, -1});
    openSet.insert(start);

    int iter = 0;
    bool found = false;

    while (!pq.empty()) {
        auto [f, g, u, par] = pq.top();
        pq.pop();

        if (find(closedList.begin(), closedList.end(), u) != closedList.end()) continue;

        iter++;
        openSet.erase(u);
        closedList.push_back(u);
        parent[u] = par;

        if (u == goal) {
            found = true;
            cout << "Iteration " << iter << " (Expanded " << names[u] << ", g=" << fixed << setprecision(2) << g << ", f=" << f << "):\n";
            cout << "  OPEN   : [";
            bool first = true;
            for (int x : openSet) { if (!first) cout << ", "; cout << names[x]; first = false; }
            cout << "]\n  CLOSED : [";
            for (int i = 0; i < static_cast<int>(closedList.size()); ++i) {
                if (i > 0) cout << ", "; cout << names[closedList[i]];
            }
            cout << "]\n\n";
            break;
        }

        for (const Edge& e : graph[u]) {
            if (find(closedList.begin(), closedList.end(), e.to) != closedList.end()) continue;
            double ng = g + e.timeMin;
            if (ng < bestG[e.to]) {
                bestG[e.to] = ng;
                double nf = ng + heuristic(e.to, goal, coords);
                pq.push({nf, ng, e.to, u});
                openSet.insert(e.to);
            }
        }

        cout << "Iteration " << iter << " (Expanded " << names[u] << ", g=" << fixed << setprecision(2) << g << ", f=" << f << "):\n";
        cout << "  OPEN   : [";
        bool first = true;
        for (int x : openSet) { if (!first) cout << ", "; cout << names[x]; first = false; }
        cout << "]\n  CLOSED : [";
        for (int i = 0; i < static_cast<int>(closedList.size()); ++i) {
            if (i > 0) cout << ", "; cout << names[closedList[i]];
        }
        cout << "]\n\n";
    }

    cout << "----------------------------------------------------\n";
    if (found) {
        vector<int> path;
        for (int curr = goal; curr != -1; curr = parent[curr]) path.push_back(curr);
        reverse(path.begin(), path.end());
        cout << "Optimal Dispatch Path : ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << names[path[i]];
        }
        cout << "\nTotal Travel Time     : " << fixed << setprecision(2) << bestG[goal] << " minutes\n";
    } else {
        cout << "No valid route found.\n";
    }
    return 0;
}
