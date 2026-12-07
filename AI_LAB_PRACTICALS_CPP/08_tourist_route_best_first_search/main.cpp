// Practical No: 08
// Practical Title: Tourist Route Recommendation using Greedy Best First Search
// Algorithm Used: Greedy Best First Search (GBFS)
// Objective: Recommend a tourist route from hotel to destination selecting nodes purely by heuristic h(n).

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>

using namespace std;

struct Edge {
    string to;
    double dist;
};

struct GBFSNode {
    double h;
    string name;
    bool operator>(const GBFSNode& other) const {
        return h > other.h;
    }
};

double computeRouteDistance(const map<string, vector<Edge>>& graph, const vector<string>& path) {
    double total = 0.0;
    for (int i = 0; i + 1 < static_cast<int>(path.size()); ++i) {
        for (const Edge& e : graph.at(path[i])) {
            if (e.to == path[i + 1]) {
                total += e.dist;
                break;
            }
        }
    }
    return total;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 08\n";
    cout << "TOURIST ROUTE (GREEDY BEST FIRST SEARCH)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Greedy Best First Search (f(n) = h(n))\n\n";

    map<string, vector<Edge>> graph = {
        {"Grand_Hotel", {{"City_Museum", 3}, {"Botanical_Garden", 8}}},
        {"City_Museum", {{"Grand_Hotel", 3}, {"Old_Fort", 4}, {"Art_Gallery", 6}}},
        {"Botanical_Garden", {{"Grand_Hotel", 8}, {"Lake_View", 4}, {"Art_Gallery", 5}}},
        {"Old_Fort", {{"City_Museum", 4}, {"Heritage_Palace", 5}}},
        {"Art_Gallery", {{"City_Museum", 6}, {"Botanical_Garden", 5}, {"Heritage_Palace", 4}}},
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

    priority_queue<GBFSNode, vector<GBFSNode>, greater<GBFSNode>> pq;
    set<string> inOpenOrVisited;
    vector<string> visitedOrder;
    map<string, string> parent;

    pq.push({h[start], start});
    inOpenOrVisited.insert(start);

    bool found = false;
    int iter = 0;

    while (!pq.empty()) {
        GBFSNode curr = pq.top();
        pq.pop();
        iter++;
        visitedOrder.push_back(curr.name);

        cout << "Iteration " << iter << ": Visiting '" << curr.name << "' (h=" << curr.h << ")\n";

        if (curr.name == goal) {
            found = true;
            break;
        }

        for (const Edge& e : graph[curr.name]) {
            if (inOpenOrVisited.find(e.to) == inOpenOrVisited.end()) {
                inOpenOrVisited.insert(e.to);
                parent[e.to] = curr.name;
                pq.push({h[e.to], e.to});
            }
        }
    }

    cout << "\n----------------------------------------\n";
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

        cout << "Visited Nodes : ";
        for (int i = 0; i < static_cast<int>(visitedOrder.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << visitedOrder[i];
        }
        cout << "\nGBFS Route    : ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << path[i];
        }
        cout << "\nRoute Distance: " << fixed << setprecision(1) << computeRouteDistance(graph, path) << " km\n";
        cout << "Note: GBFS uses only h(n), so it is fast but not guaranteed shortest.\n";
    } else {
        cout << "Destination unreachable.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
