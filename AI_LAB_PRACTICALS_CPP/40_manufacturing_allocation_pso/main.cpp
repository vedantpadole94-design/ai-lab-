// Practical No: 40
// Practical Title: Manufacturing Production Allocation using PSO
// Algorithm Used: Particle Swarm Optimization (PSO)
// Objective: Allocate product manufacturing batches across machines minimizing cost and completion time within machine capacities.

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct ProdEval {
    double fitness, cost, makespan, capViolation;
    vector<vector<double>> alloc;
    vector<double> machineHours;
};

ProdEval evalProd(const vector<double>& pos, int nProd, int nMach,
                  const vector<double>& demand,
                  const vector<vector<double>>& procTime,
                  const vector<vector<double>>& prodCost,
                  const vector<double>& machCap) {
    ProdEval res;
    res.alloc.assign(nProd, vector<double>(nMach, 0.0));
    for (int p = 0; p < nProd; ++p) {
        double rowSum = 0.0;
        for (int m = 0; m < nMach; ++m) {
            res.alloc[p][m] = max(0.0, pos[p * nMach + m]);
            rowSum += res.alloc[p][m];
        }
        for (int m = 0; m < nMach; ++m) {
            res.alloc[p][m] = (rowSum < 1e-9) ? (demand[p] / nMach) : (res.alloc[p][m] * demand[p] / rowSum);
        }
    }

    res.machineHours.assign(nMach, 0.0);
    res.cost = 0.0;
    for (int p = 0; p < nProd; ++p) {
        for (int m = 0; m < nMach; ++m) {
            res.cost += res.alloc[p][m] * prodCost[p][m];
            res.machineHours[m] += res.alloc[p][m] * procTime[p][m];
        }
    }

    res.makespan = *max_element(res.machineHours.begin(), res.machineHours.end());
    res.capViolation = 0.0;
    for (int m = 0; m < nMach; ++m) {
        res.capViolation += max(0.0, res.machineHours[m] - machCap[m]);
    }
    res.fitness = res.cost + 15.0 * res.makespan + 500.0 * res.capViolation;
    return res;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 40\n";
    cout << "MANUFACTURING ALLOCATION (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (PSO)\n\n";

    int nProd = 4, nMach = 3;
    vector<double> demand = {100.0, 80.0, 120.0, 90.0};
    vector<double> machCap = {160.0, 150.0, 170.0};
    vector<vector<double>> procTime = {
        {0.8, 1.1, 0.9}, {1.2, 0.7, 1.0}, {0.9, 1.0, 0.8}, {1.1, 0.9, 1.2}
    };
    vector<vector<double>> prodCost = {
        {10.0, 14.0, 12.0}, {15.0, 9.0, 13.0}, {11.0, 13.0, 10.0}, {14.0, 11.0, 15.0}
    };

    int dim = nProd * nMach, nParticles = 35, iterations = 80;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(dim));
    vector<vector<double>> vel(nParticles, vector<double>(dim));
    vector<vector<double>> pBestPos(nParticles, vector<double>(dim));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos(dim);
    ProdEval gBestEval;
    gBestEval.fitness = 1e12;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < dim; ++d) {
            pos[i][d] = 0.1 + randDouble() * 0.9;
            vel[i][d] = -0.1 + randDouble() * 0.2;
        }
        pBestPos[i] = pos[i];
        ProdEval ev = evalProd(pos[i], nProd, nMach, demand, procTime, prodCost, machCap);
        pBestVal[i] = ev.fitness;
        if (ev.fitness < gBestEval.fitness) {
            gBestEval = ev;
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < dim; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] = max(0.0, min(2.0, pos[i][d] + vel[i][d]));
            }
            ProdEval ev = evalProd(pos[i], nProd, nMach, demand, procTime, prodCost, machCap);
            if (ev.fitness < pBestVal[i]) {
                pBestVal[i] = ev.fitness;
                pBestPos[i] = pos[i];
                if (ev.fitness < gBestEval.fitness) {
                    gBestEval = ev;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 20 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Cost: $" << fixed << setprecision(2) << gBestEval.cost
                 << " | Makespan: " << gBestEval.makespan << "h | Cap Violation: " << gBestEval.capViolation << "\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED PRODUCTION PLAN (UNITS)\n";
    cout << "----------------------------------------\n";
    cout << left << setw(10) << "Product" << setw(11) << "Machine 1" << setw(11) << "Machine 2"
         << setw(11) << "Machine 3" << "Demand\n";
    cout << "--------------------------------------------------\n";
    for (int p = 0; p < nProd; ++p) {
        cout << left << setw(10) << ("Prod_" + to_string(p + 1))
             << setw(11) << fixed << setprecision(1) << gBestEval.alloc[p][0]
             << setw(11) << gBestEval.alloc[p][1]
             << setw(11) << gBestEval.alloc[p][2]
             << static_cast<int>(demand[p]) << "\n";
    }
    cout << "\nMachine Hours Used vs Capacity:\n";
    for (int m = 0; m < nMach; ++m) {
        cout << "  Machine " << (m + 1) << ": " << fixed << setprecision(2)
             << gBestEval.machineHours[m] << " / " << machCap[m] << " hrs\n";
    }
    cout << "\nTotal Production Cost : $" << fixed << setprecision(2) << gBestEval.cost << "\n";
    cout << "Completion Time       : " << gBestEval.makespan << " hrs\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
