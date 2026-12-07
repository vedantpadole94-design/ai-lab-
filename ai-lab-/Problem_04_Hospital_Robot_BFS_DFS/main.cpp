// Problem 04: Hospital Medicine Delivery Robot
// Algorithm: BFS and DFS Comparison (Nodes Explored & Route)

#include <iostream>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <vector>

using namespace std;

void printNodes(const string& label, const vector<int>& v, const vector<string>& names) {
    cout << label << "[";
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        if (i > 0) cout << ", ";
        cout << names[v[i]];
    }
    cout << "]\n";
}

vector<int> bfsRobot(const vector<vector<int>>& g, const vector<string>& names, int s, int t, int& explored) {
    cout << "--- BFS TRACE ---\n";
    queue<vector<int>> q;
    set<int> seen;
    vector<int> closed;
    q.push({s});
    seen.insert(s);
    int iter = 0;
    explored = 0;

    while (!q.empty()) {
        iter++;
        auto path = q.front(); q.pop();
        int u = path.back();
        closed.push_back(u);
        explored++;

        if (u != t) {
            for (int v : g[u]) {
                if (!seen.count(v)) {
                    seen.insert(v);
                    auto np = path; np.push_back(v); q.push(np);
                }
            }
        }
        vector<int> openSnap;
        queue<vector<int>> tmp = q;
        while (!tmp.empty()) { openSnap.push_back(tmp.front().back()); tmp.pop(); }
        cout << "Iteration " << iter << " (" << names[u] << "):\n";
        printNodes("  OPEN   : ", openSnap, names);
        printNodes("  CLOSED : ", closed, names);
        if (u == t) return path;
    }
    return {};
}

vector<int> dfsRobot(const vector<vector<int>>& g, const vector<string>& names, int s, int t, int& explored) {
    cout << "\n--- DFS TRACE ---\n";
    stack<vector<int>> st;
    set<int> vis;
    vector<int> closed;
    st.push({s});
    int iter = 0;
    explored = 0;

    while (!st.empty()) {
        auto path = st.top(); st.pop();
        int u = path.back();
        if (vis.count(u)) continue;
        iter++;
        vis.insert(u);
        closed.push_back(u);
        explored++;

        if (u != t) {
            for (int i = static_cast<int>(g[u].size()) - 1; i >= 0; --i) {
                int v = g[u][i];
                if (!vis.count(v)) { auto np = path; np.push_back(v); st.push(np); }
            }
        }
        vector<int> openSnap;
        stack<vector<int>> tmp = st;
        while (!tmp.empty()) { openSnap.push_back(tmp.top().back()); tmp.pop(); }
        cout << "Iteration " << iter << " (" << names[u] << "):\n";
        printNodes("  OPEN   : ", openSnap, names);
        printNodes("  CLOSED : ", closed, names);
        if (u == t) return path;
    }
    return {};
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 04: Hospital Delivery Robot (BFS vs DFS)\n";
    cout << "====================================================\n\n";

    vector<string> names = {
        "Pharmacy", "Reception", "Main_Corridor", "Lobby", "Lift_1",
        "Emergency_Ward", "Corridor_B", "Lift_2", "Floor2_Corridor",
        "ICU", "General_Ward", "Pediatric_Ward", "Patient_Room_204"
    };
    vector<vector<int>> g(names.size());
    auto link = [&](int u, int v) { g[u].push_back(v); g[v].push_back(u); };
    link(0, 1); link(0, 2); link(1, 3); link(1, 4);
    link(2, 5); link(2, 6); link(3, 7); link(4, 8);
    link(5, 9); link(6, 7); link(6, 10); link(7, 8);
    link(8, 11); link(8, 12);

    int bfsExp = 0, dfsExp = 0;
    auto bfsP = bfsRobot(g, names, 0, 12, bfsExp);
    auto dfsP = dfsRobot(g, names, 0, 12, dfsExp);

    cout << "\n----------------------------------------------------\n";
    printNodes("BFS Final Route : ", bfsP, names);
    cout << "BFS Nodes Explored: " << bfsExp << " | Steps: " << (bfsP.size() - 1) << "\n";
    printNodes("DFS Final Route : ", dfsP, names);
    cout << "DFS Nodes Explored: " << dfsExp << " | Steps: " << (dfsP.size() - 1) << "\n";
    return 0;
}
