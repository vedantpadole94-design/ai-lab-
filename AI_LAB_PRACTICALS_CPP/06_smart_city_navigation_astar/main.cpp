// Practical No: 06
// Practical Title: Smart City Navigation System using A* Search
// Algorithm Used: A* Search Algorithm
// Objective: Find the optimal route between source and destination using road distances and straight-line heuristics.

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct Road {
    string to;
    double dist;
};

struct Node {
    double f;
    double g;
    string name;
    bool operator>(const Node& o) const {
        return f > o.f;
    }
};

void printListMap(const map<string, double>& m) {
    cout << "OPEN LIST  : [";
    bool first = true;
    for (const auto& kv : m) {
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
    cout << "PRACTICAL 06\n";
    cout << "SMART CITY NAVIGATION SYSTEM (A*)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: A* Search (f(n) = g(n) + h(n))\n\n";

    map<string, vector<Road>> city = {
        {"City_Center", {{"Tech_Park", 4}, {"Metro_Hub", 3}}},
        {"Tech_Park", {{"City_Center", 4}, {"University", 5}, {"Mall", 6}}},
        {"Metro_Hub", {{"City_Center", 3}, {"Mall", 4}, {"Harbor", 7}}},
        {"University", {{"Tech_Park", 5}, {"Airport", 6}}},
        {"Mall", {{"Tech_Park", 6}, {"Metro_Hub", 4}, {"Airport", 5}}},
        {"Harbor", {{"Metro_Hub", 7}, {"Airport", 3}}},
        {"Airport", {{"University", 6}, {"Mall", 5}, {"Harbor", 3}}}
    };

    map<string, double> heuristic = {
        {"City_Center", 11},
        {"Tech_Park", 8},
        {"Metro_Hub", 8},
        {"University", 5},
        {"Mall", 4},
        {"Harbor", 3},
        {"Airport", 0}
    };

    string start = "City_Center";
    string goal = "Airport";

    cout << "Source Location      : " << start << "\n";
    cout << "Destination Location : " << goal << "\n\n";

    priority_queue<Node, vector<Node>, greater<Node>> pq;
    map<string, double> openMap;
    vector<string> closedList;
    map<string, double> gScore;
    map<string, string> parent;

    for (const auto& kv : city) {
        gScore[kv.first] = numeric_limits<double>::infinity();
    }
    gScore[start] = 0.0;
    pq.push({heuristic[start], 0.0, start});
    openMap[start] = heuristic[start];

    int iter = 0;
    bool found = false;

    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();

        if (find(closedList.begin(), closedList.end(), curr.name) != closedList.end()) {
            continue;
        }

        iter++;
        openMap.erase(curr.name);
        closedList.push_back(curr.name);

        cout << "Iteration " << iter << ": Expanding '" << curr.name
             << "' (g=" << curr.g << ", h=" << heuristic[curr.name] << ", f=" << curr.f << ")\n";

        if (curr.name == goal) {
            printListMap(openMap);
            printClosed(closedList);
            cout << "\n";
            found = true;
            break;
        }

        for (const Road& r : city[curr.name]) {
            if (find(closedList.begin(), closedList.end(), r.to) != closedList.end()) continue;
            double newG = curr.g + r.dist;
            if (newG < gScore[r.to]) {
                gScore[r.to] = newG;
                parent[r.to] = curr.name;
                double newF = newG + heuristic[r.to];
                openMap[r.to] = newF;
                pq.push({newF, newG, r.to});
            }
        }

        printListMap(openMap);
        printClosed(closedList);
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
        cout << "Optimal Route: ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << path[i];
        }
        cout << "\n\nTotal Travel Distance: " << gScore[goal] << " km\n";
    } else {
        cout << "Destination is unreachable.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
