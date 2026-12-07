// Practical No: 54
// Practical Title: Water Distribution Pipeline Network Design using ACO
// Algorithm Used: Ant Colony Optimization (Spanning Tree Construction)
// Objective: Connect a central reservoir to all residential areas at minimum pipeline installation cost.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct PipeEdge {
    int u, v;
    double cost;
};

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 54\n";
    cout << "WATER PIPELINE NETWORK DESIGN (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (Connected Spanning Network)\n\n";

    vector<string> nodes = {
        "Reservoir", "Area_1", "Area_2", "Area_3", "Area_4", "Area_5", "Area_6"
    };
    int n = static_cast<int>(nodes.size());

    vector<PipeEdge> edges = {
        {0, 1, 12}, {0, 2, 15}, {0, 3, 20},
        {1, 2, 8},  {1, 4, 14}, {2, 3, 10},
        {2, 4, 9},  {2, 5, 16}, {3, 5, 11},
        {3, 6, 18}, {4, 5, 7},  {5, 6, 9}
    };
    int m = static_cast<int>(edges.size());

    int nAnts = 20, iterations = 40;
    double alpha = 1.0, beta = 2.5, rho = 0.35, Q = 100.0;
    vector<double> pher(m, 1.0);

    vector<int> bestEdges;
    double bestCost = 1e9;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> antTrees(nAnts);
        vector<double> antCosts(nAnts, 0.0);

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> connected(n, false);
            connected[0] = true; // Start from Reservoir
            int connCount = 1;

            while (connCount < n) {
                vector<int> candIdx;
                vector<double> probs;
                double sumP = 0.0;
                for (int e = 0; e < m; ++e) {
                    bool uIn = connected[edges[e].u];
                    bool vIn = connected[edges[e].v];
                    if (uIn != vIn) { // Frontier edge expanding tree
                        double p = pow(pher[e], alpha) * pow(1.0 / edges[e].cost, beta);
                        candIdx.push_back(e);
                        probs.push_back(p);
                        sumP += p;
                    }
                }
                if (candIdx.empty()) break;
                double r = randDouble() * sumP, cum = 0.0;
                int chosen = candIdx[0];
                for (int k = 0; k < static_cast<int>(candIdx.size()); ++k) {
                    cum += probs[k];
                    if (cum >= r) { chosen = candIdx[k]; break; }
                }
                antTrees[a].push_back(chosen);
                antCosts[a] += edges[chosen].cost;
                connected[edges[chosen].u] = true;
                connected[edges[chosen].v] = true;
                connCount++;
            }

            if (connCount == n && antCosts[a] < bestCost) {
                bestCost = antCosts[a];
                bestEdges = antTrees[a];
            }
        }

        for (int e = 0; e < m; ++e) pher[e] *= (1.0 - rho);
        for (int a = 0; a < nAnts; ++a) {
            double dep = Q / antCosts[a];
            for (int eIdx : antTrees[a]) pher[eIdx] += dep;
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Network Cost: $"
                 << fixed << setprecision(2) << bestCost << "k\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED PIPELINE NETWORK (ACO)\n";
    cout << "----------------------------------------\n";
    for (int eIdx : bestEdges) {
        cout << "  " << left << setw(10) << nodes[edges[eIdx].u] << " <---> "
             << setw(10) << nodes[edges[eIdx].v]
             << " | Cost: $" << fixed << setprecision(1) << edges[eIdx].cost << "k\n";
    }
    cout << "\nTotal Locations Connected : " << n << " / " << n << "\n";
    cout << "Minimum Installation Cost : $" << fixed << setprecision(2) << bestCost << "k\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
