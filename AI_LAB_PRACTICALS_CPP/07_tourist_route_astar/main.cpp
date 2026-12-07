// Practical No: 07
// Practical Title: Tourist Route Recommendation System using A* Search
// Algorithm Used: A* Search Algorithm
// Objective: Recommend an optimal tourist route from hotel to destination and display OPEN and CLOSED lists.

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct Edge {
    string to;
    double dist;
};

struct PQNode {
    double f;
    double g;
    string name;
    bool operator>(const PQNode& other) const {
        return f > other.f;
    }
};

void printOpen(const map<string, double>& openMap) {
    cout << "OPEN LIST  : [";
    bool first = true;
    for (const auto& kv : openMap) {
        if (!first) cout << ", ";
        cout << kv.first << "(f=" << fixed << setprecision(1) << kv.second << ")";
        first = false;
    }
    cout << "]\n";
}

void printClosed(const vector<string>& closed) {
    cout << "CLOSED LIST: [";
    for (int i = 0; i < static_cast<int>(closed.size()); ++i) {
        if (i > 0) cout << ", ";
        cout << closed[i];
    }
    cout << "]\n";
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 07\n";
    cout << "TOURIST ROUTE RECOMMENDATION (A*)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: A* Search (f(n) = g(n) + h(n))\n\n";

    map<string, vector<Edge>> graph = {
        {"Grand_Hotel", {{"City_Museum", 3}, {"Botanical_Garden", 5}}},
        {"City_Museum", {{"Grand_Hotel", 3}, {"Old_Fort", 4}, {"Art_Gallery", 6}}},
        {"Botanical_Garden", {{"Grand_Hotel", 5}, {"Lake_View", 4}, {"Art_Gallery", 3}}},
        {"Old_Fort", {{"City_Museum", 4}, {"Heritage_Palace", 5}}},
        {"Art_Gallery", {{"City_Museum", 6}, {"Botanical_Garden", 3}, {"Heritage_Palace", 4}}},
        {"Lake_View", {{"Botanical_Garden", 4}, {"Heritage_Palace", 6}}},
        {"Heritage_Palace", {{"Old_Fort", 5}, {"Art_Gallery", 4}, {"Lake_View", 6}}}
    };

    map<string, double> h = {
        {"Grand_Hotel", 10},
        {"City_Museum", 8},
        {"Botanical_Garden", 6},
        {"Old_Fort", 5},
        {"Art_Gallery", 4},
        {"Lake_View", 5},
        {"Heritage_Palace", 0}
    };

    string start = "Grand_Hotel";
    string goal = "Heritage_Palace";

    cout << "Starting Hotel     : " << start << "\n";
    cout << "Target Destination : " << goal << "\n\n";

    priority_queue<PQNode, vector<PQNode>, greater<PQNode>> pq;
    map<string, double> openMap;
    vector<string> closed;
    map<string, double> gScore;
    map<string, string> parent;

    for (const auto& kv : graph) gScore[kv.first] = numeric_limits<double>::infinity();
    gScore[start] = 0.0;
    pq.push({h[start], 0.0, start});
    openMap[start] = h[start];

    int iter = 0;
    bool found = false;

    while (!pq.empty()) {
        PQNode curr = pq.top();
        pq.pop();
        if (find(closed.begin(), closed.end(), curr.name) != closed.end()) continue;

        iter++;
        openMap.erase(curr.name);
        closed.push_back(curr.name);

        cout << "Iteration " << iter << ": Expanding '" << curr.name
             << "' (g=" << curr.g << ", h=" << h[curr.name] << ", f=" << curr.f << ")\n";

        if (curr.name == goal) {
            printOpen(openMap);
            printClosed(closed);
            cout << "\n";
            found = true;
            break;
        }

        for (const Edge& e : graph[curr.name]) {
            if (find(closed.begin(), closed.end(), e.to) != closed.end()) continue;
            double newG = curr.g + e.dist;
            if (newG < gScore[e.to]) {
                gScore[e.to] = newG;
                parent[e.to] = curr.name;
                double newF = newG + h[e.to];
                openMap[e.to] = newF;
                pq.push({newF, newG, e.to});
            }
        }

        printOpen(openMap);
        printClosed(closed);
        cout << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "FINAL RESULT\n";
    cout << "----------------------------------------\n\n";
    if (found) {
        vector<string> path;
        string c = goal;
        while (!c.empty()) {
            path.push_back(c);
            if (c == start) break;
            c = parent[c];
        }
        reverse(path.begin(), path.end());
        cout << "Recommended Route: ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << path[i];
        }
        cout << "\nTotal Distance   : " << gScore[goal] << " km\n";
    } else {
        cout << "No route found.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
