// Practical No: 05
// Practical Title: Municipal Water Supply Network Connectivity
// Algorithm Used: Depth-First Search (DFS) and Breadth-First Search (BFS)
// Objective: Determine whether water can reach residential areas from the reservoir and identify unreachable junctions.

#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>

using namespace std;

void dfsHelper(const map<string, vector<string>>& graph, const string& curr, const string& target,
               set<string>& visited, vector<string>& visitOrder,
               vector<string>& currentPath, vector<string>& foundPath) {
    visited.insert(curr);
    visitOrder.push_back(curr);
    currentPath.push_back(curr);

    if (curr == target && foundPath.empty()) {
        foundPath = currentPath;
    }

    for (const string& nbr : graph.at(curr)) {
        if (visited.find(nbr) == visited.end()) {
            dfsHelper(graph, nbr, target, visited, visitOrder, currentPath, foundPath);
        }
    }
    currentPath.pop_back();
}

pair<vector<string>, vector<string>> bfsConnectivity(
    const map<string, vector<string>>& graph, const string& start, const string& target, set<string>& visited) {
    queue<vector<string>> q;
    vector<string> visitOrder;
    vector<string> foundPath;

    q.push({start});
    visited.insert(start);

    while (!q.empty()) {
        vector<string> path = q.front();
        q.pop();
        string curr = path.back();
        visitOrder.push_back(curr);

        if (curr == target && foundPath.empty()) {
            foundPath = path;
        }

        for (const string& nbr : graph.at(curr)) {
            if (visited.find(nbr) == visited.end()) {
                visited.insert(nbr);
                vector<string> nextPath = path;
                nextPath.push_back(nbr);
                q.push(nextPath);
            }
        }
    }
    return {foundPath, visitOrder};
}

void printVec(const vector<string>& v) {
    if (v.empty()) {
        cout << "None";
        return;
    }
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << v[i];
    }
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 05\n";
    cout << "WATER SUPPLY NETWORK CONNECTIVITY\n";
    cout << "========================================\n\n";
    cout << "Algorithms: DFS and BFS\n\n";

    // J7 and Residential_North are disconnected due to a closed/broken pipeline
    map<string, vector<string>> network = {
        {"Main_Reservoir", {"J1", "J2"}},
        {"J1", {"Main_Reservoir", "J3", "J4"}},
        {"J2", {"Main_Reservoir", "J4"}},
        {"J3", {"J1", "J5"}},
        {"J4", {"J1", "J2", "J6"}},
        {"J5", {"J3", "Residential_East"}},
        {"J6", {"J4", "Residential_South"}},
        {"Residential_East", {"J5"}},
        {"Residential_South", {"J6"}},
        {"J7", {"Residential_North"}},
        {"Residential_North", {"J7"}}
    };

    string source = "Main_Reservoir";
    vector<string> targets = {"Residential_South", "Residential_North"};

    for (const string& target : targets) {
        cout << "Checking Connectivity: " << source << " -> " << target << "\n";
        cout << "----------------------------------------\n";

        set<string> dfsVisited, bfsVisited;
        vector<string> dfsOrder, dfsCurrPath, dfsFoundPath;
        dfsHelper(network, source, target, dfsVisited, dfsOrder, dfsCurrPath, dfsFoundPath);

        auto bfsRes = bfsConnectivity(network, source, target, bfsVisited);

        cout << "DFS Path Exists? : " << (dfsFoundPath.empty() ? "NO" : "YES") << "\n";
        cout << "DFS Path         : ";
        printVec(dfsFoundPath);
        cout << "\nDFS Visited      : ";
        printVec(dfsOrder);
        cout << "\n\n";

        cout << "BFS Path Exists? : " << (bfsRes.first.empty() ? "NO" : "YES") << "\n";
        cout << "BFS Path         : ";
        printVec(bfsRes.first);
        cout << "\nBFS Visited      : ";
        printVec(bfsRes.second);
        cout << "\n\n";

        vector<string> unreachable;
        for (const auto& kv : network) {
            if (bfsVisited.find(kv.first) == bfsVisited.end()) {
                unreachable.push_back(kv.first);
            }
        }
        cout << "Unreachable Junctions: ";
        printVec(unreachable);
        cout << "\n\n";
    }

    cout << "Program Executed Successfully!\n";
    return 0;
}
