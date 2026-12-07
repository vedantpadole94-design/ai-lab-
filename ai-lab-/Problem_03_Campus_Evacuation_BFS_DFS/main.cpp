// Problem 03: University Campus Evacuation Route Finder
// Algorithm: BFS (Queue) and DFS (Stack) on Undirected Campus Graph

#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <vector>

using namespace std;

void printList(const string& label, const vector<int>& nodes, const vector<string>& names) {
    cout << label << "[";
    for (int i = 0; i < static_cast<int>(nodes.size()); ++i) {
        if (i > 0) cout << ", ";
        cout << names[nodes[i]];
    }
    cout << "]\n";
}

vector<int> runBFS(const vector<vector<int>>& graph, const vector<string>& names,
                   int start, int goal, vector<int>& visitedOrder) {
    cout << "--- BFS ITERATIONS ---\n";
    queue<vector<int>> q;
    set<int> inQueueOrVisited;
    vector<int> closed;

    q.push({start});
    inQueueOrVisited.insert(start);

    int iter = 0;
    while (!q.empty()) {
        iter++;
        vector<int> path = q.front();
        q.pop();
        int curr = path.back();
        closed.push_back(curr);
        visitedOrder.push_back(curr);

        if (curr != goal) {
            for (int nbr : graph[curr]) {
                if (inQueueOrVisited.find(nbr) == inQueueOrVisited.end()) {
                    inQueueOrVisited.insert(nbr);
                    vector<int> np = path;
                    np.push_back(nbr);
                    q.push(np);
                }
            }
        }

        // Snapshot of OPEN queue
        vector<int> openSnap;
        queue<vector<int>> tmp = q;
        while (!tmp.empty()) { openSnap.push_back(tmp.front().back()); tmp.pop(); }

        cout << "Iteration " << iter << " (Expanded " << names[curr] << "):\n";
        printList("  OPEN   : ", openSnap, names);
        printList("  CLOSED : ", closed, names);
        if (curr == goal) return path;
    }
    return {};
}

vector<int> runDFS(const vector<vector<int>>& graph, const vector<string>& names,
                   int start, int goal, vector<int>& visitedOrder) {
    cout << "\n--- DFS ITERATIONS ---\n";
    stack<vector<int>> st;
    set<int> visited;
    vector<int> closed;

    st.push({start});
    int iter = 0;

    while (!st.empty()) {
        vector<int> path = st.top();
        st.pop();
        int curr = path.back();
        if (visited.count(curr)) continue;

        iter++;
        visited.insert(curr);
        closed.push_back(curr);
        visitedOrder.push_back(curr);

        if (curr != goal) {
            for (int i = static_cast<int>(graph[curr].size()) - 1; i >= 0; --i) {
                int nbr = graph[curr][i];
                if (!visited.count(nbr)) {
                    vector<int> np = path;
                    np.push_back(nbr);
                    st.push(np);
                }
            }
        }

        vector<int> openSnap;
        stack<vector<int>> tmp = st;
        while (!tmp.empty()) { openSnap.push_back(tmp.top().back()); tmp.pop(); }

        cout << "Iteration " << iter << " (Expanded " << names[curr] << "):\n";
        printList("  OPEN   : ", openSnap, names);
        printList("  CLOSED : ", closed, names);
        if (curr == goal) return path;
    }
    return {};
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 03: Campus Evacuation Route Finder (BFS/DFS)\n";
    cout << "====================================================\n\n";

    vector<string> names = {
        "Chemistry_Lab", "Physics_Lab", "Hostel_Block", "Computer_Block",
        "Library", "Admin_Block", "Cafeteria", "Sports_Ground",
        "Auditorium", "Main_Gate", "Assembly_Point"
    };
    int n = static_cast<int>(names.size());
    vector<vector<int>> graph(n);
    auto addCorridor = [&](int u, int v) { graph[u].push_back(v); graph[v].push_back(u); };
    addCorridor(0, 1); addCorridor(0, 2); addCorridor(1, 3);
    addCorridor(3, 4); addCorridor(3, 5); addCorridor(4, 6);
    addCorridor(4, 8); addCorridor(5, 8); addCorridor(5, 9);
    addCorridor(2, 7); addCorridor(6, 7); addCorridor(7, 10);
    addCorridor(8, 10); addCorridor(9, 10);

    int start = 0, goal = 10;
    vector<int> bfsVisited, dfsVisited;
    vector<int> bfsPath = runBFS(graph, names, start, goal, bfsVisited);
    vector<int> dfsPath = runDFS(graph, names, start, goal, dfsVisited);

    cout << "\n----------------------------------------------------\n";
    cout << "COMPARISON\n";
    cout << "----------------------------------------------------\n";
    printList("BFS Path : ", bfsPath, names);
    cout << "BFS Edges: " << (bfsPath.size() - 1) << "\n";
    printList("DFS Path : ", dfsPath, names);
    cout << "DFS Edges: " << (dfsPath.size() - 1) << "\n";
    cout << "Shortest Path Algorithm (in edges): "
         << (bfsPath.size() <= dfsPath.size() ? "BFS" : "DFS") << "\n";
    return 0;
}
