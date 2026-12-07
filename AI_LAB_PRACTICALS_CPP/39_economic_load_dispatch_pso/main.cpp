// Practical No: 39
// Practical Title: Economic Load Dispatch using PSO
// Algorithm Used: Particle Swarm Optimization (PSO)
// Objective: Determine power output of 5 generators meeting demand at minimum cost within min/max capacities.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct GenSpec {
    double pMin, pMax, a, b, c;
};

vector<double> repairPower(vector<double> p, const vector<GenSpec>& gens, double demand) {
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
            p[i] = max(gens[i].pMin, min(gens[i].pMax, p[i] + diff * (slack[i] / totalSlack)));
        }
    }
    return p;
}

double evalDispatch(const vector<double>& p, const vector<GenSpec>& gens, double demand, double& pureCost) {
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
    cout << "PRACTICAL 39\n";
    cout << "ECONOMIC LOAD DISPATCH (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (PSO)\n\n";

    vector<GenSpec> gens = {
        {20, 120, 0.015, 18.0, 120.0},
        {15, 100, 0.020, 16.0, 100.0},
        {25, 140, 0.012, 20.0, 150.0},
        {10,  80, 0.025, 15.0,  90.0},
        {30, 150, 0.010, 22.0, 180.0}
    };
    double demand = 350.0;
    int dim = 5, nParticles = 30, iterations = 80;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(dim));
    vector<vector<double>> vel(nParticles, vector<double>(dim));
    vector<vector<double>> pBestPos(nParticles, vector<double>(dim));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos(dim);
    double gBestVal = 1e12, gBestCost = 0.0;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < dim; ++d) {
            pos[i][d] = gens[d].pMin + randDouble() * (gens[d].pMax - gens[d].pMin);
            vel[i][d] = -5.0 + randDouble() * 10.0;
        }
        pos[i] = repairPower(pos[i], gens, demand);
        pBestPos[i] = pos[i];
        double pure = 0.0;
        pBestVal[i] = evalDispatch(pos[i], gens, demand, pure);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            gBestCost = pure;
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < dim; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] += vel[i][d];
            }
            pos[i] = repairPower(pos[i], gens, demand);
            double pure = 0.0;
            double val = evalDispatch(pos[i], gens, demand, pure);
            if (val < pBestVal[i]) {
                pBestVal[i] = val;
                pBestPos[i] = pos[i];
                if (val < gBestVal) {
                    gBestVal = val;
                    gBestCost = pure;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 20 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Cost: $" << fixed << setprecision(2) << gBestCost << "/hr\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "MINIMUM-COST GENERATION SCHEDULE (PSO)\n";
    cout << "----------------------------------------\n";
    cout << left << setw(10) << "Unit" << setw(10) << "Min(MW)" << setw(10) << "Max(MW)"
         << setw(14) << "Output(MW)" << "Cost($/hr)\n";
    cout << "--------------------------------------------------------\n";
    double totalP = 0.0;
    for (int d = 0; d < dim; ++d) {
        double p = gBestPos[d];
        totalP += p;
        double c = gens[d].a * p * p + gens[d].b * p + gens[d].c;
        cout << left << setw(10) << ("Gen_" + to_string(d + 1))
             << setw(10) << fixed << setprecision(1) << gens[d].pMin
             << setw(10) << gens[d].pMax
             << setw(14) << setprecision(2) << p << "$" << c << "\n";
    }
    cout << "\nTotal Power Output : " << fixed << setprecision(2) << totalP << " MW (Demand: " << demand << " MW)\n";
    cout << "Minimum Total Cost : $" << gBestCost << "/hr\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
