// Practical No: 36
// Practical Title: Electric Vehicle Fleet Delivery Optimization using PSO
// Algorithm Used: Particle Swarm Optimization (Priority-Key Encoding)
// Objective: Minimize total energy consumption of 10 EVs serving 30 customers while obeying capacity and battery limits.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

struct Point { double x, y; };

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double dist(const Point& a, const Point& b) { return sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y)); }

struct EVEval {
    double obj, energy, penalty;
    vector<vector<int>> routes;
    vector<double> routeEnergy;
};

EVEval decodeEV(const vector<double>& pos, const Point& depot,
                const vector<Point>& coords, const vector<int>& demands,
                int nEVs, int evCap, double evBat, double ePerKm) {
    int n = static_cast<int>(pos.size());
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return pos[a] < pos[b]; });

    EVEval res;
    res.routes.assign(nEVs, {});
    res.routeEnergy.assign(nEVs, 0.0);
    res.energy = 0.0;
    res.penalty = 0.0;

    int ev = 0, load = 0;
    double curE = 0.0;
    Point prev = depot;

    for (int c : order) {
        double dStep = dist(prev, coords[c]);
        double dRet = dist(coords[c], depot);
        if ((load + demands[c] > evCap || curE + (dStep + dRet) * ePerKm > evBat) && ev < nEVs - 1) {
            if (!res.routes[ev].empty()) {
                curE += dist(prev, depot) * ePerKm;
                res.routeEnergy[ev] = curE;
                res.energy += curE;
            }
            ev++;
            load = 0;
            curE = 0.0;
            prev = depot;
            dStep = dist(prev, coords[c]);
        }
        res.routes[ev].push_back(c);
        load += demands[c];
        curE += dStep * ePerKm;
        prev = coords[c];
    }
    if (!res.routes[ev].empty()) {
        curE += dist(prev, depot) * ePerKm;
        res.routeEnergy[ev] = curE;
        res.energy += curE;
    }

    for (int i = 0; i < nEVs; ++i) {
        int l = 0;
        for (int c : res.routes[i]) l += demands[c];
        if (l > evCap) res.penalty += (l - evCap) * 50.0;
        if (res.routeEnergy[i] > evBat) res.penalty += (res.routeEnergy[i] - evBat) * 50.0;
    }
    res.obj = res.energy + res.penalty;
    return res;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 36\n";
    cout << "EV FLEET DELIVERY ROUTING (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: PSO with Priority-Key Route Decoding\n\n";

    Point depot = {50, 50};
    int nCust = 30, nEVs = 10, evCap = 60;
    double evBat = 150.0, ePerKm = 0.6;

    vector<Point> coords(nCust);
    vector<int> demands(nCust);
    for (int i = 0; i < nCust; ++i) {
        coords[i] = {static_cast<double>(randInt(5, 95)), static_cast<double>(randInt(5, 95))};
        demands[i] = randInt(8, 18);
    }

    // Sequential unoptimized baseline
    vector<double> basePos(nCust);
    for (int i = 0; i < nCust; ++i) basePos[i] = static_cast<double>(i) / nCust;
    EVEval baseEval = decodeEV(basePos, depot, coords, demands, nEVs, evCap, evBat, ePerKm);

    int nParticles = 30, iterations = 80;
    double w = 0.7, c1 = 1.5, c2 = 1.5;
    vector<vector<double>> pos(nParticles, vector<double>(nCust));
    vector<vector<double>> vel(nParticles, vector<double>(nCust));
    vector<vector<double>> pBestPos(nParticles, vector<double>(nCust));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos(nCust);
    EVEval gBestEval;
    gBestEval.obj = 1e12;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < nCust; ++d) {
            pos[i][d] = randDouble();
            vel[i][d] = -0.2 + randDouble() * 0.4;
        }
        pBestPos[i] = pos[i];
        EVEval ev = decodeEV(pos[i], depot, coords, demands, nEVs, evCap, evBat, ePerKm);
        pBestVal[i] = ev.obj;
        if (ev.obj < gBestEval.obj) {
            gBestEval = ev;
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < nCust; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] = max(0.0, min(1.0, pos[i][d] + vel[i][d]));
            }
            EVEval ev = decodeEV(pos[i], depot, coords, demands, nEVs, evCap, evBat, ePerKm);
            if (ev.obj < pBestVal[i]) {
                pBestVal[i] = ev.obj;
                pBestPos[i] = pos[i];
                if (ev.obj < gBestEval.obj) {
                    gBestEval = ev;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 20 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Energy: "
                 << fixed << setprecision(2) << gBestEval.energy
                 << " kWh | Penalty: " << gBestEval.penalty << "\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED EV FLEET DELIVERY ROUTES\n";
    cout << "----------------------------------------\n";
    for (int e = 0; e < nEVs; ++e) {
        int load = 0;
        for (int c : gBestEval.routes[e]) load += demands[c];
        cout << "  EV-" << setw(2) << setfill('0') << (e + 1) << setfill(' ')
             << " | Load: " << setw(2) << load << "/" << evCap
             << " kg | Energy: " << setw(6) << fixed << setprecision(2) << gBestEval.routeEnergy[e]
             << "/" << evBat << " kWh | Customers: " << gBestEval.routes[e].size() << "\n";
    }

    cout << "\n--- BEFORE vs AFTER PSO OPTIMIZATION ---\n";
    cout << fixed << setprecision(2);
    cout << "  Before (Sequential) : " << baseEval.energy << " kWh (Penalty: " << baseEval.penalty << ")\n";
    cout << "  After (PSO)         : " << gBestEval.energy << " kWh (Penalty: " << gBestEval.penalty << ")\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
