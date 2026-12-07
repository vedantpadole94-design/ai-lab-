// Practical No: 50
// Practical Title: Tourist Route Recommendation using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Visit 8 tourist attractions starting and ending at the hotel while minimizing total distance.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct Spot {
    string name;
    double x, y;
};

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 50\n";
    cout << "TOURIST ITINERARY RECOMMENDATION (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (8 Attractions + Hotel)\n\n";

    vector<Spot> spots = {
        {"Hotel", 0, 0},
        {"City_Museum", 4, 3},
        {"Old_Fort", 9, 2},
        {"Botanical_Garden", 12, 8},
        {"Lake_View", 8, 13},
        {"Art_Gallery", 3, 11},
        {"Science_Center", 15, 14},
        {"Heritage_Palace", 18, 6},
        {"Sunset_Point", 2, 6}
    };
    int n = static_cast<int>(spots.size());
    vector<vector<double>> dist(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double dx = spots[j].x - spots[i].x, dy = spots[j].y - spots[i].y;
            dist[i][j] = sqrt(dx * dx + dy * dy);
        }
    }

    int nAnts = 20, iterations = 50;
    double alpha = 1.0, beta = 2.5, rho = 0.4, Q = 100.0;
    vector<vector<double>> pher(n, vector<double>(n, 1.0));

    vector<int> bestTour;
    double bestDist = 1e9;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> tours(nAnts);
        vector<double> tourDists(nAnts, 0.0);

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> vis(n, false);
            int curr = 0;
            tours[a].push_back(curr);
            vis[curr] = true;

            for (int step = 1; step < n; ++step) {
                vector<double> probs(n, 0.0);
                double sumP = 0.0;
                for (int nxt = 0; nxt < n; ++nxt) {
                    if (!vis[nxt]) {
                        probs[nxt] = pow(pher[curr][nxt], alpha) * pow(1.0 / max(1e-6, dist[curr][nxt]), beta);
                        sumP += probs[nxt];
                    }
                }
                double r = randDouble() * sumP, cum = 0.0;
                int chosen = -1;
                for (int nxt = 0; nxt < n; ++nxt) {
                    if (!vis[nxt]) {
                        cum += probs[nxt];
                        if (cum >= r) { chosen = nxt; break; }
                    }
                }
                if (chosen == -1) {
                    for (int nxt = 0; nxt < n; ++nxt) if (!vis[nxt]) { chosen = nxt; break; }
                }
                tourDists[a] += dist[curr][chosen];
                tours[a].push_back(chosen);
                vis[chosen] = true;
                curr = chosen;
            }
            tourDists[a] += dist[curr][0];
            tours[a].push_back(0);

            if (tourDists[a] < bestDist) {
                bestDist = tourDists[a];
                bestTour = tours[a];
            }
        }

        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) pher[i][j] *= (1.0 - rho);

        for (int a = 0; a < nAnts; ++a) {
            double dep = Q / tourDists[a];
            for (int k = 0; k + 1 < static_cast<int>(tours[a].size()); ++k) {
                int u = tours[a][k], v = tours[a][k + 1];
                pher[u][v] += dep;
                pher[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Distance: "
                 << fixed << setprecision(2) << bestDist << " km\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED TOURIST ITINERARY\n";
    cout << "----------------------------------------\n";
    for (int i = 0; i < static_cast<int>(bestTour.size()); ++i) {
        cout << "  Stop " << i << ": " << spots[bestTour[i]].name << "\n";
    }
    cout << "\nMinimum Total Distance: " << fixed << setprecision(2) << bestDist << " km\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
