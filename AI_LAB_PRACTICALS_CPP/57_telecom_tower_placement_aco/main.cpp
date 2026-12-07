// Practical No: 57
// Practical Title: Telecom Communication Tower Placement using ACO
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Select tower locations maximizing geographical city coverage at minimum installation cost.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct TowerSite {
    double x, y;
    double radius;
    double cost;
};

struct TowerEval {
    double fitness;
    double coveragePct;
    double totalCost;
};

TowerEval evalTowers(const vector<int>& chosen, const vector<TowerSite>& sites,
                     const vector<pair<double, double>>& grid) {
    if (chosen.empty()) return {-1e9, 0.0, 0.0};
    int covered = 0;
    for (const auto& pt : grid) {
        bool hit = false;
        for (int idx : chosen) {
            double dx = pt.first - sites[idx].x;
            double dy = pt.second - sites[idx].y;
            if (sqrt(dx * dx + dy * dy) <= sites[idx].radius) {
                hit = true;
                break;
            }
        }
        if (hit) covered++;
    }
    double covPct = (100.0 * covered) / static_cast<double>(grid.size());
    double cost = 0.0;
    for (int idx : chosen) cost += sites[idx].cost;
    double fit = covPct - 0.15 * cost;
    return {fit, covPct, cost};
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 57\n";
    cout << "TELECOM TOWER PLACEMENT (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (ACO)\n\n";

    vector<TowerSite> sites = {
        {15, 15, 32, 45}, {50, 15, 34, 52}, {85, 18, 30, 42},
        {20, 50, 35, 55}, {50, 50, 38, 65}, {82, 52, 32, 48},
        {18, 84, 30, 44}, {52, 85, 34, 50}, {85, 85, 32, 46},
        {35, 35, 28, 38}, {68, 68, 28, 40}
    };
    int nSites = static_cast<int>(sites.size());

    vector<pair<double, double>> grid;
    for (int i = 0; i <= 20; ++i)
        for (int j = 0; j <= 20; ++j)
            grid.push_back({i * 5.0, j * 5.0});

    int nAnts = 25, iterations = 40;
    double alpha = 1.0, beta = 1.5, rho = 0.35;
    vector<double> pher(nSites, 1.0);

    vector<int> bestTowers;
    TowerEval bestEval = {-1e9, 0.0, 0.0};

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> antSets(nAnts);
        vector<double> antFits(nAnts);

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> picked(nSites, false);
            int targetCount = 4 + rand() % 4; // Choose 4 to 7 towers
            for (int step = 0; step < targetCount; ++step) {
                vector<int> cands;
                vector<double> probs;
                double sumP = 0.0;
                for (int s = 0; s < nSites; ++s) {
                    if (!picked[s]) {
                        double heur = (sites[s].radius * sites[s].radius) / sites[s].cost;
                        double p = pow(pher[s], alpha) * pow(heur, beta);
                        cands.push_back(s);
                        probs.push_back(p);
                        sumP += p;
                    }
                }
                double r = randDouble() * sumP, cum = 0.0;
                int chosen = cands[0];
                for (int k = 0; k < static_cast<int>(cands.size()); ++k) {
                    cum += probs[k];
                    if (cum >= r) { chosen = cands[k]; break; }
                }
                picked[chosen] = true;
                antSets[a].push_back(chosen);
            }

            TowerEval ev = evalTowers(antSets[a], sites, grid);
            antFits[a] = ev.fitness;
            if (ev.fitness > bestEval.fitness) {
                bestEval = ev;
                bestTowers = antSets[a];
            }
        }

        for (int s = 0; s < nSites; ++s) pher[s] = max(0.1, pher[s] * (1.0 - rho));
        for (int a = 0; a < nAnts; ++a) {
            if (antFits[a] > 0.0) {
                for (int s : antSets[a]) pher[s] += antFits[a] * 0.02;
            }
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Coverage: " << fixed << setprecision(1)
                 << bestEval.coveragePct << "% | Cost: $" << bestEval.totalCost << "k\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED TOWER PLACEMENT (ACO)\n";
    cout << "----------------------------------------\n";
    for (int idx : bestTowers) {
        cout << "  Tower Site #" << (idx + 1) << " | Pos: (" << sites[idx].x << ", " << sites[idx].y
             << ") | Radius: " << sites[idx].radius << "m | Cost: $" << sites[idx].cost << "k\n";
    }
    cout << "\nSelected Towers    : " << bestTowers.size() << " / " << nSites << "\n";
    cout << "Total Cost         : $" << fixed << setprecision(1) << bestEval.totalCost << "k\n";
    cout << "Coverage Achieved  : " << setprecision(2) << bestEval.coveragePct << "%\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
