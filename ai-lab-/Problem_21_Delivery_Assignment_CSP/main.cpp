// Problem 21: Logistics Delivery Assignment using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Vehicle { string name; int cap, wStart, wEnd; };
struct Delivery { string name; int weight, wStart, wEnd; };

bool checkDelivery(int lIdx, int vIdx, const vector<int>& assign,
                   const vector<Delivery>& locs, const vector<Vehicle>& vehs, string& msg) {
    if (max(locs[lIdx].wStart, vehs[vIdx].wStart) >= min(locs[lIdx].wEnd, vehs[vIdx].wEnd)) {
        msg = "FAIL (time window mismatch)";
        return false;
    }
    int load = locs[lIdx].weight;
    for (int i = 0; i < lIdx; ++i) if (assign[i] == vIdx) load += locs[i].weight;
    if (load > vehs[vIdx].cap) {
        msg = "FAIL (exceeds capacity " + to_string(load) + " > " + to_string(vehs[vIdx].cap) + ")";
        return false;
    }
    msg = "PASS (load=" + to_string(load) + "/" + to_string(vehs[vIdx].cap) + ")";
    return true;
}

bool solveDeliv(int idx, const vector<Delivery>& locs, const vector<Vehicle>& vehs,
                vector<int>& assign, int& step) {
    if (idx == static_cast<int>(locs.size())) return true;
    cout << "Step " << ++step << " | Variable: " << locs[idx].name
         << " (Wt=" << locs[idx].weight << "kg, Win=" << locs[idx].wStart << "-" << locs[idx].wEnd
         << ") | Domain: [V1..V5]\n";

    for (int v = 0; v < static_cast<int>(vehs.size()); ++v) {
        string msg;
        bool ok = checkDelivery(idx, v, assign, locs, vehs, msg);
        cout << "  Try " << vehs[v].name << " -> " << msg << "\n";
        if (ok) {
            assign[idx] = v;
            cout << "  Assign: " << locs[idx].name << " = " << vehs[v].name << "\n";
            if (solveDeliv(idx + 1, locs, vehs, assign, step)) return true;
            assign[idx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 21: Logistics Delivery Assignment (CSP)\n";
    cout << "====================================================\n\n";

    vector<Vehicle> vehs = {
        {"Vehicle_1", 50, 8, 14}, {"Vehicle_2", 60, 9, 17}, {"Vehicle_3", 45, 10, 18},
        {"Vehicle_4", 55, 8, 13}, {"Vehicle_5", 65, 12, 20}
    };
    vector<Delivery> locs = {
        {"Loc_01", 20, 8, 11}, {"Loc_02", 25, 9, 12}, {"Loc_03", 15, 10, 13},
        {"Loc_04", 30, 13, 16}, {"Loc_05", 20, 14, 18}, {"Loc_06", 25, 8, 12},
        {"Loc_07", 15, 15, 19}, {"Loc_08", 30, 9, 14}, {"Loc_09", 20, 11, 15},
        {"Loc_10", 25, 16, 20}
    };
    vector<int> assign(locs.size(), -1);
    int step = 0;

    if (solveDeliv(0, locs, vehs, assign, step)) {
        cout << "\n--- VALID DELIVERY ASSIGNMENT ---\n";
        for (int i = 0; i < static_cast<int>(locs.size()); ++i) {
            cout << "  " << locs[i].name << " -> " << vehs[assign[i]].name << "\n";
        }
    }
    return 0;
}
