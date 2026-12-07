// Practical No: 53
// Practical Title: Electric Vehicle Route Planning with Charging Stations using ACO
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Minimize EV travel distance from Start to Destination while ensuring sufficient battery via charging stations.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct Road {
    int to;
    double dist;
    double energy;
};

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 53\n";
    cout << "EV ROUTE WITH CHARGING STATIONS (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (Battery-Constrained)\n\n";

    vector<string> names = {
        "Start_Depot", "City_A", "CS_1(Charge)", "City_B", "CS_2(Charge)", "City_C", "Destination"
    };
    vector<bool> isCharger = {false, false, true, false, true, false, false};
    int n = static_cast<int>(names.size());

    double batteryCap = 40.0; // Max battery capacity (kWh)
    vector<vector<Road>> graph(n);
    auto addEdge = [&](int u, int v, double d, double e) {
        graph[u].push_back({v, d, e});
        graph[v].push_back({u, d, e});
    };

    // Direct shortcuts consume high energy; routes via charging stations recharge battery to 40 kWh
    addEdge(0, 1, 15, 22);
    addEdge(0, 2, 18, 25);
    addEdge(1, 3, 20, 28); // Note: 22+28 = 50 > 40 -> cannot reach City_B directly without charging!
    addEdge(1, 2, 10, 14);
    addEdge(2, 3, 14, 18);
    addEdge(2, 4, 22, 30);
    addEdge(3, 5, 16, 22); // Need CS_2 if low on battery
    addEdge(3, 4, 10, 14);
    addEdge(4, 5, 12, 16);
    addEdge(4, 6, 20, 26);
    addEdge(5, 6, 14, 18);

    int start = 0, goal = 6;
    int nAnts = 25, iterations = 40;
    double alpha = 1.0, beta = 2.0, rho = 0.35, Q = 100.0;

    vector<vector<double>> pher(n, vector<double>(n, 1.0));
    vector<int> bestPath;
    double bestDist = 1e9;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> validPaths;
        vector<double> validDists;

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> vis(n, false);
            vector<int> path = {start};
            vis[start] = true;
            int curr = start;
            double remBattery = batteryCap;
            double totalDist = 0.0;

            while (curr != goal && path.size() < 12) {
                vector<Road> cands;
                vector<double> probs;
                double sumP = 0.0;
                for (const Road& r : graph[curr]) {
                    if (!vis[r.to] && remBattery >= r.energy) {
                        double p = pow(pher[curr][r.to], alpha) * pow(1.0 / r.dist, beta);
                        cands.push_back(r);
                        probs.push_back(p);
                        sumP += p;
                    }
                }
                if (cands.empty()) break;
                double rVal = randDouble() * sumP, cum = 0.0;
                int chosen = 0;
                for (int k = 0; k < static_cast<int>(cands.size()); ++k) {
                    cum += probs[k];
                    if (cum >= rVal) { chosen = k; break; }
                }
                totalDist += cands[chosen].dist;
                remBattery -= cands[chosen].energy;
                curr = cands[chosen].to;
                if (isCharger[curr]) remBattery = batteryCap; // Full recharge at charging station
                vis[curr] = true;
                path.push_back(curr);
            }

            if (curr == goal) {
                validPaths.push_back(path);
                validDists.push_back(totalDist);
                if (totalDist < bestDist) {
                    bestDist = totalDist;
                    bestPath = path;
                }
            }
        }

        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) pher[i][j] *= (1.0 - rho);

        for (int p = 0; p < static_cast<int>(validPaths.size()); ++p) {
            double dep = Q / validDists[p];
            for (int k = 0; k + 1 < static_cast<int>(validPaths[p].size()); ++k) {
                int u = validPaths[p][k], v = validPaths[p][k + 1];
                pher[u][v] += dep;
                pher[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Feasible Distance: "
                 << fixed << setprecision(1) << bestDist << " km\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED EV ROUTE WITH CHARGING\n";
    cout << "----------------------------------------\n";
    cout << "Battery Capacity: " << batteryCap << " kWh\nRoute: ";
    for (int i = 0; i < static_cast<int>(bestPath.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << names[bestPath[i]];
    }
    cout << "\nTotal Travelling Distance: " << fixed << setprecision(1) << bestDist << " km\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
