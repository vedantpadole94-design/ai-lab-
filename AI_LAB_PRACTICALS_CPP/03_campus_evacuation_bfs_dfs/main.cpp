// Practical No: 03
// Practical Title: Campus Evacuation Route Finder using BFS and DFS
// Algorithm Used: Breadth-First Search (BFS) and Depth-First Search (DFS)
// Objective: Find evacuation routes in a campus graph and compare BFS vs DFS paths and shortest-edge optimality.

#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <vector>

using namespace std;

pair<vector<string>, vector<string>> bfsEvacuation(
    const map<string, vector<string>>& graph, const string& start, const string& goal) {
    queue<vector<string>> q;
    set<string> visited;
    vector<string> traversalOrder;

    q.push({start});
    visited.insert(start);

    while (!q.empty()) {
        vector<string> path = q.front();
        q.pop();
        string curr = path.back();
        traversalOrder.push_back(curr);

        if (curr == goal) {
            return {path, traversalOrder};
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
    return {{}, traversalOrder};
}

pair<vector<string>, vector<string>> dfsEvacuation(
    const map<string, vector<string>>& graph, const string& start, const string& goal) {
    stack<vector<string>> st;
    set<string> visited;
    vector<string> traversalOrder;

    st.push({start});

    while (!st.empty()) {
        vector<string> path = st.top();
        st.pop();
        string curr = path.back();

        if (visited.find(curr) != visited.end()) continue;
        visited.insert(curr);
        traversalOrder.push_back(curr);

        if (curr == goal) {
            return {path, traversalOrder};
        }

        const vector<string>& neighbors = graph.at(curr);
        for (int i = static_cast<int>(neighbors.size()) - 1; i >= 0; --i) {
            if (visited.find(neighbors[i]) == visited.end()) {
                vector<string> nextPath = path;
                nextPath.push_back(neighbors[i]);
                st.push(nextPath);
            }
        }
    }
    return {{}, traversalOrder};
}

void printSequence(const string& label, const vector<string>& seq) {
    cout << label;
    if (seq.empty()) {
        cout << "None\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(seq.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << seq[i];
    }
    cout << "\n";
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 03\n";
    cout << "CAMPUS EVACUATION ROUTE FINDER\n";
    cout << "========================================\n\n";
    cout << "Algorithms: BFS (Queue) and DFS (Stack)\n\n";

    map<string, vector<string>> campusGraph = {
        {"Computer_Block", {"Library", "Physics_Lab", "Admin_Block"}},
        {"Library", {"Computer_Block", "Cafeteria", "Auditorium"}},
        {"Physics_Lab", {"Computer_Block", "Chemistry_Lab"}},
        {"Admin_Block", {"Computer_Block", "Main_Gate", "Auditorium"}},
        {"Chemistry_Lab", {"Physics_Lab", "Hostel_Block"}},
        {"Cafeteria", {"Library", "Sports_Ground"}},
        {"Auditorium", {"Library", "Admin_Block", "Assembly_Point"}},
        {"Main_Gate", {"Admin_Block", "Assembly_Point"}},
        {"Hostel_Block", {"Chemistry_Lab", "Sports_Ground"}},
        {"Sports_Ground", {"Cafeteria", "Hostel_Block", "Assembly_Point"}},
        {"Assembly_Point", {"Auditorium", "Main_Gate", "Sports_Ground"}}
    };

    string source = "Chemistry_Lab";
    string safePoint = "Assembly_Point";

    if (campusGraph.find(source) == campusGraph.end() || campusGraph.find(safePoint) == campusGraph.end()) {
        cout << "Error: Invalid building name.\n";
        return 1;
    }

    cout << "Source Building      : " << source << "\n";
    cout << "Safe Assembly Point  : " << safePoint << "\n\n";

    auto bfsRes = bfsEvacuation(campusGraph, source, safePoint);
    auto dfsRes = dfsEvacuation(campusGraph, source, safePoint);

    cout << "--- BFS RESULTS ---\n";
    printSequence("Traversal Sequence : ", bfsRes.second);
    printSequence("Evacuation Path    : ", bfsRes.first);
    cout << "Path Edges         : " << (bfsRes.first.empty() ? -1 : static_cast<int>(bfsRes.first.size()) - 1) << "\n\n";

    cout << "--- DFS RESULTS ---\n";
    printSequence("Traversal Sequence : ", dfsRes.second);
    printSequence("Evacuation Path    : ", dfsRes.first);
    cout << "Path Edges         : " << (dfsRes.first.empty() ? -1 : static_cast<int>(dfsRes.first.size()) - 1) << "\n\n";

    cout << "----------------------------------------\n";
    cout << "COMPARISON\n";
    cout << "----------------------------------------\n";
    if (!bfsRes.first.empty() && !dfsRes.first.empty()) {
        int bfsEdges = static_cast<int>(bfsRes.first.size()) - 1;
        int dfsEdges = static_cast<int>(dfsRes.first.size()) - 1;
        cout << "BFS Edges: " << bfsEdges << " | DFS Edges: " << dfsEdges << "\n";
        cout << "Shortest Path Algorithm (fewer edges): "
             << (bfsEdges <= dfsEdges ? "BFS (Breadth-First Search)" : "DFS") << "\n";
        cout << "Note: BFS explores level-by-level, so it ALWAYS guarantees the shortest unweighted path.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
