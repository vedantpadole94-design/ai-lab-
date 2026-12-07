// Problem 05: Municipal Water Supply Network Connectivity
// Algorithm: DFS and BFS Reachability & Unreachable Junction Detection

#include <iostream>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <vector>

using namespace std;

void printVec(const string& lbl, const vector<int>& v, const vector<string>& names) {
    cout << lbl << "[";
    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        if (i > 0) cout << ", ";
        cout << names[v[i]];
    }
    cout << "]\n";
}

void runSearch(const vector<vector<int>>& g, const vector<string>& names, int src, int tgt, bool useBFS) {
    cout << "\n--- " << (useBFS ? "BFS" : "DFS") << " CONNECTIVITY CHECK (" << names[src] << " -> " << names[tgt] << ") ---\n";
    set<int> vis;
    vector<int> closed, foundPath;
    queue<vector<int>> q;
    stack<vector<int>> st;

    if (useBFS) { q.push({src}); vis.insert(src); }
    else st.push({src});

    int iter = 0;
    while ((useBFS && !q.empty()) || (!useBFS && !st.empty())) {
        vector<int> path;
        if (useBFS) { path = q.front(); q.pop(); }
        else { path = st.top(); st.pop(); if (vis.count(path.back())) continue; vis.insert(path.back()); }

        int u = path.back();
        iter++;
        closed.push_back(u);
        if (u == tgt && foundPath.empty()) foundPath = path;

        if (useBFS) {
            for (int v : g[u]) if (!vis.count(v)) { vis.insert(v); auto np = path; np.push_back(v); q.push(np); }
        } else {
            for (int i = static_cast<int>(g[u].size()) - 1; i >= 0; --i) {
                int v = g[u][i];
                if (!vis.count(v)) { auto np = path; np.push_back(v); st.push(np); }
            }
        }

        vector<int> openSnap;
        if (useBFS) { auto t = q; while (!t.empty()) { openSnap.push_back(t.front().back()); t.pop(); } }
        else { auto t = st; while (!t.empty()) { openSnap.push_back(t.top().back()); t.pop(); } }
        cout << "Iteration " << iter << " (" << names[u] << "):\n";
        printVec("  OPEN   : ", openSnap, names);
        printVec("  CLOSED : ", closed, names);
    }

    cout << "Path Exists? : " << (foundPath.empty() ? "NO" : "YES") << "\n";
    if (!foundPath.empty()) printVec("Path         : ", foundPath, names);

    vector<int> unreach;
    for (int i = 0; i < static_cast<int>(names.size()); ++i) {
        if (!vis.count(i)) unreach.push_back(i);
    }
    printVec("Unreachable  : ", unreach, names);
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 05: Municipal Water Supply Connectivity\n";
    cout << "====================================================\n";

    vector<string> names = {
        "Main_Reservoir", "J1", "J2", "J3", "J4", "J5", "J6",
        "Residential_East", "Residential_South", "J7", "Residential_North"
    };
    vector<vector<int>> g(names.size());
    auto pipe = [&](int u, int v) { g[u].push_back(v); g[v].push_back(u); };
    pipe(0, 1); pipe(0, 2); pipe(1, 3); pipe(1, 4); pipe(2, 4);
    pipe(3, 5); pipe(4, 6); pipe(5, 7); pipe(6, 8);
    pipe(9, 10); // Isolated segment

    runSearch(g, names, 0, 8, false);
    runSearch(g, names, 0, 8, true);
    runSearch(g, names, 0, 10, true);
    return 0;
}
