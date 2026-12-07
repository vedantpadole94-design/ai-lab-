// Practical No: 20
// Practical Title: Logistics Delivery Assignment using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Assign 10 delivery locations to 5 vehicles satisfying carrying capacities and time windows.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Vehicle {
    string name;
    int capacity;
    int winStart;
    int winEnd;
};

struct Location {
    string name;
    int weight;
    int winStart;
    int winEnd;
};

bool isDeliveryValid(int locIdx, int vehIdx, const vector<int>& assign,
                     const vector<Location>& locs, const vector<Vehicle>& vehicles) {
    // Time window overlap check
    if (max(locs[locIdx].winStart, vehicles[vehIdx].winStart) >=
        min(locs[locIdx].winEnd, vehicles[vehIdx].winEnd)) {
        return false;
    }
    // Capacity check
    int load = locs[locIdx].weight;
    for (int i = 0; i < locIdx; ++i) {
        if (assign[i] == vehIdx) load += locs[i].weight;
    }
    return load <= vehicles[vehIdx].capacity;
}

bool solveDeliveryCSP(int locIdx, int numLocs, vector<int>& assign,
                      const vector<Location>& locs, const vector<Vehicle>& vehicles) {
    if (locIdx == numLocs) return true;

    for (int v = 0; v < static_cast<int>(vehicles.size()); ++v) {
        if (isDeliveryValid(locIdx, v, assign, locs, vehicles)) {
            assign[locIdx] = v;
            if (solveDeliveryCSP(locIdx + 1, numLocs, assign, locs, vehicles)) return true;
            assign[locIdx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 20\n";
    cout << "LOGISTICS DELIVERY ASSIGNMENT (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<Vehicle> vehicles = {
        {"Vehicle_1", 50, 8, 14},
        {"Vehicle_2", 60, 9, 17},
        {"Vehicle_3", 45, 10, 18},
        {"Vehicle_4", 55, 8, 13},
        {"Vehicle_5", 65, 12, 20}
    };

    vector<Location> locs = {
        {"Loc_01", 20, 8, 11},  {"Loc_02", 25, 9, 12},
        {"Loc_03", 15, 10, 13}, {"Loc_04", 30, 13, 16},
        {"Loc_05", 20, 14, 18}, {"Loc_06", 25, 8, 12},
        {"Loc_07", 15, 15, 19}, {"Loc_08", 30, 9, 14},
        {"Loc_09", 20, 11, 15}, {"Loc_10", 25, 16, 20}
    };

    int n = static_cast<int>(locs.size());
    vector<int> assign(n, -1);

    if (solveDeliveryCSP(0, n, assign, locs, vehicles)) {
        cout << "--- VEHICLE-TO-DELIVERY ASSIGNMENT ---\n";
        for (int v = 0; v < static_cast<int>(vehicles.size()); ++v) {
            int load = 0;
            cout << "  " << vehicles[v].name << " (Win " << vehicles[v].winStart
                 << "-" << vehicles[v].winEnd << "h): ";
            bool first = true;
            for (int l = 0; l < n; ++l) {
                if (assign[l] == v) {
                    if (!first) cout << ", ";
                    cout << locs[l].name << "(" << locs[l].weight << "kg)";
                    load += locs[l].weight;
                    first = false;
                }
            }
            if (first) cout << "None";
            cout << " | Load: " << load << "/" << vehicles[v].capacity << " kg\n";
        }
        cout << "\nConstraint Verification: PASSED (All capacities & delivery windows satisfied)\n";
    } else {
        cout << "No valid delivery assignment found.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
