// Practical No: 49
// Practical Title: Communication Network Routing using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Identify a minimum-cost path between source and destination across 10 routers using ACO.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct Link {
    int to;
    double cost;
    double delay;
    double total() const { return cost + delay; }
};

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 49\n";
    cout << "COMMUNICATION NETWORK ROUTING (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (10 Routers)\n\n";

    vector<vector<Link>> net = {
        {{1, 4, 2}, {2, 2, 3}, {3, 7, 1}},             // R1 (0)
        {{0, 4, 2}, {4, 5, 2}, {5, 8, 4}},             // R2 (1)
        {{0, 2, 3}, {3, 3, 2}, {4, 6, 3}, {6, 9, 2}},  // R3 (2)
        {{0, 7, 1}, {2, 3, 2}, {6, 4, 2}},             // R4 (3)
        {{1, 5, 2}, {2, 6, 3}, {5, 2, 1}, {7, 7, 3}},  // R5 (4)
        {{1, 8, 4}, {4, 2, 1}, {7, 3, 2}, {8, 6, 2}},  // R6 (5)
        {{2, 9, 2}, {3, 4, 2}, {7, 5, 2}, {8, 8, 3}},  // R7 (6)
        {{4, 7, 3}, {5, 3, 2}, {6, 5, 2}, {9, 4, 2}},  // R8 (7)
        {{5, 6, 2}, {6, 8, 3}, {9, 3, 1}},             // R9 (8)
        {{7, 4, 2}, {8, 3, 1}}                         // R10 (9)
    };

    int n = 10, src = 0, dst = 9;
    int nAnts = 25, iterations = 40;
    double alpha = 1.0, beta = 2.0, rho = 0.35, Q = 100.0;

    vector<vector<double>> pher(n, vector<double>(n, 1.0));
    vector<int> bestPath;
    double bestTotal = 1e9, bestCost = 0.0, bestDelay = 0.0;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> paths;
        vector<double> totals;

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> vis(n, false);
            vector<int> path = {src};
            vis[src] = true;
            int curr = src;
            double cSum = 0.0, dSum = 0.0;

            while (curr != dst && path.size() < 15) {
                vector<Link> cands;
                vector<double> probs;
                double sumP = 0.0;
                for (const Link& l : net[curr]) {
                    if (!vis[l.to]) {
                        double p = pow(pher[curr][l.to], alpha) * pow(1.0 / l.total(), beta);
                        cands.push_back(l);
                        probs.push_back(p);
                        sumP += p;
                    }
                }
                if (cands.empty()) break;
                double r = randDouble() * sumP, cum = 0.0;
                int chosen = 0;
                for (int k = 0; k < static_cast<int>(cands.size()); ++k) {
                    cum += probs[k];
                    if (cum >= r) { chosen = k; break; }
                }
                cSum += cands[chosen].cost;
                dSum += cands[chosen].delay;
                curr = cands[chosen].to;
                path.push_back(curr);
                vis[curr] = true;
            }

            if (curr == dst) {
                double tot = cSum + dSum;
                paths.push_back(path);
                totals.push_back(tot);
                if (tot < bestTotal) {
                    bestTotal = tot;
                    bestCost = cSum;
                    bestDelay = dSum;
                    bestPath = path;
                }
            }
        }

        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) pher[i][j] *= (1.0 - rho);

        for (int p = 0; p < static_cast<int>(paths.size()); ++p) {
            double dep = Q / totals[p];
            for (int k = 0; k + 1 < static_cast<int>(paths[p].size()); ++k) {
                int u = paths[p][k], v = paths[p][k + 1];
                pher[u][v] += dep;
                pher[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Routing Cost (Cost+Delay): "
                 << fixed << setprecision(1) << bestTotal << "\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED NETWORK PATH (ACO)\n";
    cout << "----------------------------------------\n";
    cout << "Path: ";
    for (int i = 0; i < static_cast<int>(bestPath.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << "R" << (bestPath[i] + 1);
    }
    cout << "\nTransmission Cost : " << bestCost << "\n";
    cout << "Transmission Delay: " << bestDelay << " ms\n";
    cout << "Total Routing Cost: " << bestTotal << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
