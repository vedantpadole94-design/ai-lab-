// Practical No: 34
// Practical Title: Wireless Sensor Network (WSN) Placement using Genetic Algorithm
// Algorithm Used: Genetic Algorithm
// Objective: Optimize sensor positions and active count to maximize coverage while minimizing sensors and overlap.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

struct SensorGene {
    int active;
    double x;
    double y;
};

struct WSNEval {
    double fitness;
    double coveragePct;
    int activeCount;
    double overlapPct;
};

WSNEval evalWSN(const vector<SensorGene>& chrom, double radius, const vector<pair<double, double>>& grid) {
    vector<pair<double, double>> active;
    for (const auto& s : chrom) {
        if (s.active == 1) active.push_back({s.x, s.y});
    }
    if (active.empty()) return {-1e9, 0.0, 0, 0.0};

    int covered = 0;
    int overlapSum = 0;
    for (const auto& pt : grid) {
        int hits = 0;
        for (const auto& s : active) {
            double dx = pt.first - s.first;
            double dy = pt.second - s.second;
            if (sqrt(dx * dx + dy * dy) <= radius) hits++;
        }
        if (hits >= 1) covered++;
        if (hits > 1) overlapSum += (hits - 1);
    }

    double covPct = (100.0 * covered) / grid.size();
    double ovPct = (100.0 * overlapSum) / grid.size();
    int actCnt = static_cast<int>(active.size());
    double fit = covPct - 2.5 * actCnt - 0.35 * ovPct;
    return {fit, covPct, actCnt, ovPct};
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 34\n";
    cout << "WSN SENSOR PLACEMENT (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm (100x100m Area, Radius=25m)\n\n";

    double area = 100.0, radius = 25.0;
    int maxSensors = 10;

    vector<pair<double, double>> grid;
    for (int i = 0; i <= 20; ++i) {
        for (int j = 0; j <= 20; ++j) {
            grid.push_back({i * 5.0, j * 5.0});
        }
    }

    int popSize = 40, generations = 80;
    vector<vector<SensorGene>> pop(popSize, vector<SensorGene>(maxSensors));
    for (int i = 0; i < popSize; ++i) {
        for (int s = 0; s < maxSensors; ++s) {
            pop[i][s] = {randInt(0, 1), randDouble() * area, randDouble() * area};
        }
    }

    vector<SensorGene> bestChrom;
    WSNEval bestEval = {-1e9, 0.0, 0, 0.0};

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            WSNEval ev = evalWSN(pop[i], radius, grid);
            fits[i] = ev.fitness;
            if (ev.fitness > bestEval.fitness) {
                bestEval = ev;
                bestChrom = pop[i];
            }
        }
        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Generation " << setw(2) << gen << " | Coverage: "
                 << fixed << setprecision(1) << bestEval.coveragePct
                 << "% | Active Sensors: " << bestEval.activeCount
                 << " | Overlap Index: " << bestEval.overlapPct << "\n";
        }

        vector<vector<SensorGene>> nextPop = {bestChrom};
        while (static_cast<int>(nextPop.size()) < popSize) {
            auto select = [&]() {
                int b = randInt(0, popSize - 1);
                for (int k = 1; k < 3; ++k) {
                    int c = randInt(0, popSize - 1);
                    if (fits[c] > fits[b]) b = c;
                }
                return b;
            };
            const auto& p1 = pop[select()];
            const auto& p2 = pop[select()];
            int pt = randInt(1, maxSensors - 1);
            vector<SensorGene> child(maxSensors);
            for (int s = 0; s < maxSensors; ++s) {
                child[s] = (s < pt) ? p1[s] : p2[s];
                if (randDouble() < 0.12) child[s].active = 1 - child[s].active;
                if (randDouble() < 0.25) {
                    child[s].x = max(0.0, min(area, child[s].x + (randDouble() * 20.0 - 10.0)));
                    child[s].y = max(0.0, min(area, child[s].y + (randDouble() * 20.0 - 10.0)));
                }
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED SENSOR PLACEMENT\n";
    cout << "----------------------------------------\n";
    int idx = 1;
    for (const auto& s : bestChrom) {
        if (s.active == 1) {
            cout << "  Sensor " << setw(2) << idx++ << ": (x=" << fixed << setprecision(1)
                 << s.x << ", y=" << s.y << ")\n";
        }
    }
    cout << "\nActive Sensors : " << bestEval.activeCount << " / " << maxSensors << "\n";
    cout << "Area Coverage  : " << fixed << setprecision(2) << bestEval.coveragePct << "%\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
