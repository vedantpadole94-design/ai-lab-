// Practical No: 01
// Practical Title: Emergency Ambulance Dispatch using Heuristic Search
// Algorithm Used: A* Search Algorithm
// Objective: Find the fastest ambulance route from station S to accident site G and print OPEN/CLOSED lists per iteration.

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Coord {
    double x;
    double y;
};

struct Edge {
    string to;
    double timeMinutes;
};

struct OpenNode {
    double f;
    double g;
    string name;
    bool operator>(const OpenNode& other) const {
        return f > other.f;
    }
};

double euclideanHeuristic(const Coord& a, const Coord& b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

void printOpenList(const map<string, double>& openMap) {
    cout << "OPEN LIST  : [";
    bool first = true;
    for (const auto& entry : openMap) {
        if (!first) cout << ", ";
        cout << entry.first << "(f=" << fixed << setprecision(2) << entry.second << ")";
        first = false;
    }
    cout << "]\n";
}

void printClosedList(const vector<string>& closedList) {
    cout << "CLOSED LIST: [";
    for (int i = 0; i < static_cast<int>(closedList.size()); ++i) {
        if (i > 0) cout << ", ";
        cout << closedList[i];
    }
    cout << "]\n";
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 01\n";
    cout << "EMERGENCY AMBULANCE DISPATCH\n";
    cout << "========================================\n\n";
    cout << "Algorithm: A* Search\n\n";

    // 2D GPS coordinates (xi, yi)
    map<string, Coord> coords = {
        {"S", {0.0, 0.0}},
        {"A", {2.0, 1.0}},
        {"B", {1.0, 3.0}},
        {"C", {4.0, 2.0}},
        {"D", {3.0, 5.0}},
        {"E", {6.0, 4.0}},
        {"G", {7.0, 6.0}}
    };

    // Weighted undirected road network (travel time in minutes)
    map<string, vector<Edge>> graph = {
        {"S", {{"A", 3.0}, {"B", 4.0}}},
        {"A", {{"S", 3.0}, {"C", 3.0}, {"D", 5.0}}},
        {"B", {{"S", 4.0}, {"D", 3.0}}},
        {"C", {{"A", 3.0}, {"E", 4.0}}},
        {"D", {{"A", 5.0}, {"B", 3.0}, {"E", 3.0}, {"G", 6.0}}},
        {"E", {{"C", 4.0}, {"D", 3.0}, {"G", 4.0}}},
        {"G", {{"D", 6.0}, {"E", 4.0}}}
    };

    string start = "S";
    string goal = "G";

    if (graph.find(start) == graph.end() || graph.find(goal) == graph.end()) {
        cout << "Error: Invalid start or goal node.\n";
        return 1;
    }

    cout << "Starting Node: " << start << "\n";
    cout << "Goal Node    : " << goal << "\n\n";

    priority_queue<OpenNode, vector<OpenNode>, greater<OpenNode>> pq;
    map<string, double> openMap;
    vector<string> closedList;
    map<string, double> gScore;
    map<string, string> parent;

    for (const auto& kv : coords) {
        gScore[kv.first] = numeric_limits<double>::infinity();
    }

    double hStart = euclideanHeuristic(coords[start], coords[goal]);
    gScore[start] = 0.0;
    pq.push({hStart, 0.0, start});
    openMap[start] = hStart;

    int iteration = 0;
    bool found = false;

    while (!pq.empty()) {
        OpenNode current = pq.top();
        pq.pop();

        // Skip if already processed in CLOSED list
        if (find(closedList.begin(), closedList.end(), current.name) != closedList.end()) {
            continue;
        }

        iteration++;
        openMap.erase(current.name);
        closedList.push_back(current.name);

        cout << "Iteration " << iteration << ": Expanding '" << current.name
             << "' (g=" << fixed << setprecision(2) << current.g
             << ", f=" << current.f << ")\n";

        if (current.name == goal) {
            printOpenList(openMap);
            printClosedList(closedList);
            cout << "\n";
            found = true;
            break;
        }

        for (const Edge& edge : graph[current.name]) {
            if (find(closedList.begin(), closedList.end(), edge.to) != closedList.end()) {
                continue;
            }
            double tentativeG = current.g + edge.timeMinutes;
            if (tentativeG < gScore[edge.to]) {
                gScore[edge.to] = tentativeG;
                parent[edge.to] = current.name;
                double fVal = tentativeG + euclideanHeuristic(coords[edge.to], coords[goal]);
                openMap[edge.to] = fVal;
                pq.push({fVal, tentativeG, edge.to});
            }
        }

        printOpenList(openMap);
        printClosedList(closedList);
        cout << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "FINAL RESULT\n";
    cout << "----------------------------------------\n\n";

    if (found) {
        vector<string> path;
        string curr = goal;
        while (!curr.empty()) {
            path.push_back(curr);
            if (curr == start) break;
            curr = parent[curr];
        }
        reverse(path.begin(), path.end());

        cout << "Optimal Path: ";
        for (int i = 0; i < static_cast<int>(path.size()); ++i) {
            if (i > 0) cout << " -> ";
            cout << path[i];
        }
        cout << "\n\nTotal Travel Time: " << fixed << setprecision(2) << gScore[goal] << " minutes\n";
    } else {
        cout << "No valid route found between " << start << " and " << goal << ".\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
