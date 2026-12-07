// Practical No: 30
// Practical Title: Economic Load Dispatch using Genetic Algorithm
// Algorithm Used: Genetic Algorithm with Demand-Repair Operator
// Objective: Determine generation output of 5 generators meeting demand at minimum total operating cost.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

struct GenSpec {
    double pMin, pMax, a, b, c;
};

vector<double> repairDemand(vector<double> p, const vector<GenSpec>& gens, double demand) {
    int n = static_cast<int>(gens.size());
    for (int i = 0; i < n; ++i) p[i] = max(gens[i].pMin, min(gens[i].pMax, p[i]));

    for (int iter = 0; iter < 25; ++iter) {
        double sum = 0.0;
        for (double v : p) sum += v;
        double diff = demand - sum;
        if (fabs(diff) < 1e-4) break;

        vector<double> slack(n, 0.0);
        double totalSlack = 0.0;
        for (int i = 0; i < n; ++i) {
            slack[i] = (diff > 0) ? (gens[i].pMax - p[i]) : (p[i] - gens[i].pMin);
            totalSlack += slack[i];
        }
        if (totalSlack < 1e-9) break;
        for (int i = 0; i < n; ++i) {
            p[i] += diff * (slack[i] / totalSlack);
            p[i] = max(gens[i].pMin, min(gens[i].pMax, p[i]));
        }
    }
    return p;
}

double calcCost(const vector<double>& p, const vector<GenSpec>& gens, double demand, double& pureCost) {
    pureCost = 0.0;
    double sum = 0.0;
    for (int i = 0; i < static_cast<int>(gens.size()); ++i) {
        pureCost += gens[i].a * p[i] * p[i] + gens[i].b * p[i] + gens[i].c;
        sum += p[i];
    }
    return pureCost + fabs(sum - demand) * 1000.0;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 30\n";
    cout << "ECONOMIC LOAD DISPATCH (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm (5 Generators)\n\n";

    vector<GenSpec> gens = {
        {20, 120, 0.015, 18.0, 120.0},
        {15, 100, 0.020, 16.0, 100.0},
        {25, 140, 0.012, 20.0, 150.0},
        {10,  80, 0.025, 15.0,  90.0},
        {30, 150, 0.010, 22.0, 180.0}
    };
    double demand = 350.0;
    int n = static_cast<int>(gens.size());
    int popSize = 50, generations = 100;

    vector<vector<double>> pop(popSize, vector<double>(n));
    for (int i = 0; i < popSize; ++i) {
        for (int j = 0; j < n; ++j) pop[i][j] = gens[j].pMin + randDouble() * (gens[j].pMax - gens[j].pMin);
        pop[i] = repairDemand(pop[i], gens, demand);
    }

    vector<double> best;
    double bestObj = numeric_limits<double>::infinity();
    double bestCost = 0.0;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> objs(popSize), fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            double pure = 0.0;
            objs[i] = calcCost(pop[i], gens, demand, pure);
            fits[i] = 1.0 / (1.0 + objs[i]);
            if (objs[i] < bestObj) {
                bestObj = objs[i];
                bestCost = pure;
                best = pop[i];
            }
        }
        if (gen == 1 || gen % 25 == 0 || gen == generations) {
            double totalP = 0.0;
            for (double v : best) totalP += v;
            cout << "Generation " << setw(3) << gen << " | Best Cost: $"
                 << fixed << setprecision(2) << bestCost << "/hr | Output: " << totalP << " MW\n";
        }

        vector<vector<double>> nextPop = {best};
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
            double alpha = randDouble();
            vector<double> child(n);
            for (int j = 0; j < n; ++j) {
                child[j] = alpha * p1[j] + (1.0 - alpha) * p2[j];
                if (randDouble() < 0.2) child[j] += (randDouble() * 20.0 - 10.0);
            }
            nextPop.push_back(repairDemand(child, gens, demand));
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMAL ECONOMIC LOAD DISPATCH\n";
    cout << "----------------------------------------\n";
    cout << left << setw(10) << "Unit" << setw(10) << "Min(MW)" << setw(10) << "Max(MW)"
         << setw(14) << "Output(MW)" << "Cost($/hr)\n";
    cout << "--------------------------------------------------------\n";
    double totalMW = 0.0;
    for (int i = 0; i < n; ++i) {
        double p = best[i];
        totalMW += p;
        double c = gens[i].a * p * p + gens[i].b * p + gens[i].c;
        cout << left << setw(10) << ("Gen_" + to_string(i + 1))
             << setw(10) << fixed << setprecision(1) << gens[i].pMin
             << setw(10) << gens[i].pMax
             << setw(14) << setprecision(2) << p
             << "$" << c << "\n";
    }
    cout << "\nTotal Generated Power : " << fixed << setprecision(2) << totalMW << " MW (Demand: " << demand << " MW)\n";
    cout << "Minimum Total Cost    : $" << bestCost << "/hr\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
