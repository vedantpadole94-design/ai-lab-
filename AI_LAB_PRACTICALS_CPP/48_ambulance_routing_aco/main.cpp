// Practical No: 48
// Practical Title: Ambulance Route Optimization using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Find the shortest-time route from Hospital to an Emergency Location across city intersections.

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
    double timeMin;
};

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 48\n";
    cout << "AMBULANCE ROUTE OPTIMIZATION (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (ACO)\n\n";

    vector<string> nodes = {
        "Hospital", "Int_1", "Int_2", "Int_3", "Int_4", "Int_5", "Int_6", "Emergency_Site"
    };
    int n = static_cast<int>(nodes.size());

    vector<vector<Road>> graph(n);
    auto addEdge = [&](int u, int v, double t) {
        graph[u].push_back({v, t});
        graph[v].push_back({u, t});
    };
    addEdge(0, 1, 3.0); addEdge(0, 2, 5.0);
    addEdge(1, 3, 4.0); addEdge(1, 4, 6.0);
    addEdge(2, 3, 2.0); addEdge(2, 5, 4.0);
    addEdge(3, 4, 3.0); addEdge(3, 6, 5.0);
    addEdge(4, 7, 6.0); addEdge(5, 6, 3.0);
    addEdge(6, 7, 3.0); addEdge(5, 7, 7.0);

    int start = 0, goal = 7;
    int nAnts = 20, iterations = 40;
    double alpha = 1.0, beta = 2.0, rho = 0.35, Q = 50.0;

    vector<vector<double>> pher(n, vector<double>(n, 1.0));
    vector<int> bestPath;
    double bestTime = 1e9;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> validPaths;
        vector<double> validTimes;

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> vis(n, false);
            vector<int> path = {start};
            vis[start] = true;
            int curr = start;
            double totalT = 0.0;

            while (curr != goal && path.size() < 15) {
                vector<int> cands;
                vector<double> weights;
                double sumW = 0.0;
                for (const Road& r : graph[curr]) {
                    if (!vis[r.to]) {
                        double w = pow(pher[curr][r.to], alpha) * pow(1.0 / r.timeMin, beta);
                        cands.push_back(r.to);
                        weights.push_back(w);
                        sumW += w;
                    }
                }
                if (cands.empty()) break;

                double rVal = randDouble() * sumW, cum = 0.0;
                int chosenIdx = 0;
                for (int k = 0; k < static_cast<int>(cands.size()); ++k) {
                    cum += weights[k];
                    if (cum >= rVal) { chosenIdx = k; break; }
                }
                int nxt = cands[chosenIdx];
                for (const Road& r : graph[curr]) {
                    if (r.to == nxt) { totalT += r.timeMin; break; }
                }
                path.push_back(nxt);
                vis[nxt] = true;
                curr = nxt;
            }

            if (curr == goal) {
                validPaths.push_back(path);
                validTimes.push_back(totalT);
                if (totalT < bestTime) {
                    bestTime = totalT;
                    bestPath = path;
                }
            }
        }

        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) pher[i][j] *= (1.0 - rho);

        for (int p = 0; p < static_cast<int>(validPaths.size()); ++p) {
            double dep = Q / validTimes[p];
            for (int k = 0; k + 1 < static_cast<int>(validPaths[p].size()); ++k) {
                int u = validPaths[p][k], v = validPaths[p][k + 1];
                pher[u][v] += dep;
                pher[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Travel Time: "
                 << fixed << setprecision(1) << bestTime << " min\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED AMBULANCE ROUTE\n";
    cout << "----------------------------------------\n";
    cout << "Route: ";
    for (int i = 0; i < static_cast<int>(bestPath.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << nodes[bestPath[i]];
    }
    cout << "\nEstimated Travelling Time: " << fixed << setprecision(1) << bestTime << " minutes\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
