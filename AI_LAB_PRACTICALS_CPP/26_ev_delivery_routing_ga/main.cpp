// Practical No: 26
// Practical Title: Electric Vehicle Fleet Delivery Optimization using Genetic Algorithm
// Algorithm Used: Genetic Algorithm (Permutation + Route-Splitting Decoder)
// Objective: Minimize total energy consumption of 10 EVs serving 30 customers while respecting capacity and battery limits.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

struct Point { double x, y; };

int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

double dist(const Point& a, const Point& b) {
    return sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y));
}

struct EvalResult {
    double obj;
    double energy;
    double penalty;
    vector<vector<int>> routes;
    vector<double> routeEnergy;
};

EvalResult evaluateEV(const vector<int>& order, const Point& depot,
                      const vector<Point>& coords, const vector<int>& demands,
                      int numEVs, int evCap, double evBattery, double energyPerKm) {
    EvalResult res;
    res.routes.assign(numEVs, {});
    res.routeEnergy.assign(numEVs, 0.0);
    res.energy = 0.0;
    res.penalty = 0.0;

    int evIdx = 0, currLoad = 0;
    double currEnergy = 0.0;
    Point prev = depot;

    for (int c : order) {
        double stepD = dist(prev, coords[c]);
        double retD = dist(coords[c], depot);
        if ((currLoad + demands[c] > evCap || currEnergy + (stepD + retD) * energyPerKm > evBattery) &&
            evIdx < numEVs - 1) {
            if (!res.routes[evIdx].empty()) {
                currEnergy += dist(prev, depot) * energyPerKm;
                res.routeEnergy[evIdx] = currEnergy;
                res.energy += currEnergy;
            }
            evIdx++;
            currLoad = 0;
            currEnergy = 0.0;
            prev = depot;
            stepD = dist(prev, coords[c]);
        }
        res.routes[evIdx].push_back(c);
        currLoad += demands[c];
        currEnergy += stepD * energyPerKm;
        prev = coords[c];
    }

    if (!res.routes[evIdx].empty()) {
        currEnergy += dist(prev, depot) * energyPerKm;
        res.routeEnergy[evIdx] = currEnergy;
        res.energy += currEnergy;
    }

    for (int i = 0; i < numEVs; ++i) {
        int load = 0;
        for (int c : res.routes[i]) load += demands[c];
        if (load > evCap) res.penalty += (load - evCap) * 50.0;
        if (res.routeEnergy[i] > evBattery) res.penalty += (res.routeEnergy[i] - evBattery) * 50.0;
    }
    res.obj = res.energy + res.penalty;
    return res;
}

vector<int> orderCrossover(const vector<int>& p1, const vector<int>& p2) {
    int n = static_cast<int>(p1.size());
    int a = randInt(0, n - 1), b = randInt(0, n - 1);
    if (a > b) swap(a, b);
    vector<int> child(n, -1);
    vector<bool> used(n, false);
    for (int i = a; i <= b; ++i) {
        child[i] = p1[i];
        used[p1[i]] = true;
    }
    int idx = 0;
    for (int i = 0; i < n; ++i) {
        if (!used[p2[i]]) {
            while (child[idx] != -1) idx++;
            child[idx] = p2[i];
        }
    }
    return child;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 26\n";
    cout << "EV FLEET DELIVERY ROUTING (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm (10 EVs, 30 Customers)\n\n";

    Point depot = {50, 50};
    int nCust = 30, nEVs = 10, evCap = 60;
    double evBattery = 150.0, energyPerKm = 0.6;

    vector<Point> coords(nCust);
    vector<int> demands(nCust);
    for (int i = 0; i < nCust; ++i) {
        coords[i] = {static_cast<double>(randInt(5, 95)), static_cast<double>(randInt(5, 95))};
        demands[i] = randInt(8, 18);
    }

    int popSize = 50, generations = 100;
    vector<vector<int>> pop(popSize, vector<int>(nCust));
    for (int i = 0; i < popSize; ++i) {
        for (int j = 0; j < nCust; ++j) pop[i][j] = j;
        for (int j = nCust - 1; j > 0; --j) swap(pop[i][j], pop[i][randInt(0, j)]);
    }

    vector<int> bestChrom;
    EvalResult bestRes;
    bestRes.obj = numeric_limits<double>::infinity();

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> objs(popSize), fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            EvalResult er = evaluateEV(pop[i], depot, coords, demands, nEVs, evCap, evBattery, energyPerKm);
            objs[i] = er.obj;
            fits[i] = 1.0 / (1.0 + er.obj);
            if (er.obj < bestRes.obj) {
                bestRes = er;
                bestChrom = pop[i];
            }
        }
        if (gen == 1 || gen % 25 == 0 || gen == generations) {
            cout << "Generation " << setw(3) << gen << " | Total Energy: "
                 << fixed << setprecision(2) << bestRes.energy
                 << " kWh | Penalty: " << bestRes.penalty << "\n";
        }

        vector<vector<int>> nextPop = {bestChrom};
        while (static_cast<int>(nextPop.size()) < popSize) {
            auto select = [&]() {
                int best = randInt(0, popSize - 1);
                for (int k = 1; k < 3; ++k) {
                    int c = randInt(0, popSize - 1);
                    if (fits[c] > fits[best]) best = c;
                }
                return best;
            };
            vector<int> child = orderCrossover(pop[select()], pop[select()]);
            if (randDouble() < 0.25) swap(child[randInt(0, nCust - 1)], child[randInt(0, nCust - 1)]);
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED EV FLEET DELIVERY ROUTES\n";
    cout << "----------------------------------------\n";
    int served = 0;
    for (int e = 0; e < nEVs; ++e) {
        int load = 0;
        for (int c : bestRes.routes[e]) load += demands[c];
        served += static_cast<int>(bestRes.routes[e].size());
        cout << "  EV-" << setw(2) << setfill('0') << (e + 1) << setfill(' ')
             << " | Load: " << setw(2) << load << "/" << evCap << " kg"
             << " | Energy: " << setw(6) << fixed << setprecision(2) << bestRes.routeEnergy[e]
             << "/" << evBattery << " kWh | Customers: [";
        for (int k = 0; k < static_cast<int>(bestRes.routes[e].size()); ++k) {
            if (k > 0) cout << ", ";
            cout << "C" << (bestRes.routes[e][k] + 1);
        }
        cout << "]\n";
    }
    cout << "\nCustomers Served   : " << served << " / " << nCust << "\n";
    cout << "Total Fleet Energy : " << fixed << setprecision(2) << bestRes.energy << " kWh\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
