// Practical No: 04
// Practical Title: Hospital Medicine Delivery Robot using BFS and DFS
// Algorithm Used: Breadth-First Search (BFS) and Depth-First Search (DFS)
// Objective: Find a route from Pharmacy to Patient Room and compare nodes explored by BFS and DFS.

#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <vector>

using namespace std;

pair<vector<string>, vector<string>> bfsHospital(
    const map<string, vector<string>>& graph, const string& start, const string& goal) {
    queue<vector<string>> q;
    set<string> visited;
    vector<string> explored;

    q.push({start});
    visited.insert(start);

    while (!q.empty()) {
        vector<string> path = q.front();
        q.pop();
        string curr = path.back();
        explored.push_back(curr);

        if (curr == goal) return {path, explored};

        for (const string& nbr : graph.at(curr)) {
            if (visited.find(nbr) == visited.end()) {
                visited.insert(nbr);
                vector<string> nextPath = path;
                nextPath.push_back(nbr);
                q.push(nextPath);
            }
        }
    }
    return {{}, explored};
}

pair<vector<string>, vector<string>> dfsHospital(
    const map<string, vector<string>>& graph, const string& start, const string& goal) {
    stack<vector<string>> st;
    set<string> visited;
    vector<string> explored;

    st.push({start});

    while (!st.empty()) {
        vector<string> path = st.top();
        st.pop();
        string curr = path.back();

        if (visited.find(curr) != visited.end()) continue;
        visited.insert(curr);
        explored.push_back(curr);

        if (curr == goal) return {path, explored};

        const vector<string>& nbrs = graph.at(curr);
        for (int i = static_cast<int>(nbrs.size()) - 1; i >= 0; --i) {
            if (visited.find(nbrs[i]) == visited.end()) {
                vector<string> nextPath = path;
                nextPath.push_back(nbrs[i]);
                st.push(nextPath);
            }
        }
    }
    return {{}, explored};
}

void printList(const string& title, const vector<string>& items) {
    cout << title;
    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << items[i];
    }
    cout << "\n";
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 04\n";
    cout << "HOSPITAL DELIVERY ROBOT (BFS & DFS)\n";
    cout << "========================================\n\n";
    cout << "Algorithms: BFS and DFS\n\n";

    map<string, vector<string>> hospital = {
        {"Pharmacy", {"Reception", "Main_Corridor"}},
        {"Reception", {"Pharmacy", "Lobby", "Lift_1"}},
        {"Main_Corridor", {"Pharmacy", "Emergency_Ward", "Corridor_B"}},
        {"Lobby", {"Reception", "Lift_2"}},
        {"Lift_1", {"Reception", "Floor2_Corridor"}},
        {"Emergency_Ward", {"Main_Corridor", "ICU"}},
        {"Corridor_B", {"Main_Corridor", "Lift_2", "General_Ward"}},
        {"Lift_2", {"Lobby", "Corridor_B", "Floor2_Corridor"}},
        {"Floor2_Corridor", {"Lift_1", "Lift_2", "Pediatric_Ward", "Patient_Room_204"}},
        {"ICU", {"Emergency_Ward"}},
        {"General_Ward", {"Corridor_B"}},
        {"Pediatric_Ward", {"Floor2_Corridor"}},
        {"Patient_Room_204", {"Floor2_Corridor"}}
    };

    string start = "Pharmacy";
    string goal = "Patient_Room_204";

    cout << "Start Location : " << start << "\n";
    cout << "Target Location: " << goal << "\n\n";

    auto bfsRes = bfsHospital(hospital, start, goal);
    auto dfsRes = dfsHospital(hospital, start, goal);

    cout << "--- BFS RESULT ---\n";
    printList("Visited Locations : ", bfsRes.second);
    printList("Final Route       : ", bfsRes.first);
    cout << "Nodes Explored    : " << bfsRes.second.size() << "\n\n";

    cout << "--- DFS RESULT ---\n";
    printList("Visited Locations : ", dfsRes.second);
    printList("Final Route       : ", dfsRes.first);
    cout << "Nodes Explored    : " << dfsRes.second.size() << "\n\n";

    cout << "----------------------------------------\n";
    cout << "COMPARISON\n";
    cout << "----------------------------------------\n";
    cout << "BFS Explored: " << bfsRes.second.size() << " nodes | Steps: "
         << (bfsRes.first.empty() ? 0 : static_cast<int>(bfsRes.first.size()) - 1) << "\n";
    cout << "DFS Explored: " << dfsRes.second.size() << " nodes | Steps: "
         << (dfsRes.first.empty() ? 0 : static_cast<int>(dfsRes.first.size()) - 1) << "\n";

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
