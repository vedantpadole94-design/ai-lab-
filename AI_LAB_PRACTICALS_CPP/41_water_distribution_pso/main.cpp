// Practical No: 41
// Practical Title: Municipal Water Distribution Optimization using PSO
// Algorithm Used: Particle Swarm Optimization (PSO)
// Objective: Supply water to 5 residential areas meeting minimum demands within pipeline capacities at minimum pumping energy.

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct AreaFlowEval {
    double obj;
    double totalEnergy;
    double penalty;
    vector<double> delivered;
};

// 5 residential areas, each reachable by 2 pipelines (Primary & Secondary) -> 10 flow variables
AreaFlowEval evalWater(const vector<double>& flows, const vector<double>& demands,
                       const vector<double>& pipeCap, const vector<double>& pipeEnergyCost) {
    AreaFlowEval res;
    res.delivered.assign(5, 0.0);
    res.totalEnergy = 0.0;
    res.penalty = 0.0;

    for (int i = 0; i < 10; ++i) {
        double f = max(0.0, flows[i]);
        if (f > pipeCap[i]) {
            res.penalty += (f - pipeCap[i]) * 50.0;
        }
        res.totalEnergy += f * pipeEnergyCost[i];
        res.delivered[i / 2] += f;
    }

    for (int a = 0; a < 5; ++a) {
        if (res.delivered[a] < demands[a]) {
            res.penalty += (demands[a] - res.delivered[a]) * 100.0;
        }
    }
    res.obj = res.totalEnergy + res.penalty;
    return res;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 41\n";
    cout << "WATER DISTRIBUTION OPTIMIZATION (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (PSO)\n\n";

    vector<string> areas = {"Area_North", "Area_South", "Area_East", "Area_West", "Area_Central"};
    vector<double> demands = {120.0, 150.0, 100.0, 140.0, 180.0}; // kL/day

    // 2 pipelines per area: Primary (low energy cost, limited cap) & Secondary (higher pump energy)
    vector<double> pipeCap = {90, 100, 110, 100, 75, 80, 100, 90, 130, 100};
    vector<double> pipeEnergyCost = {1.2, 2.1, 1.4, 2.3, 1.1, 2.0, 1.3, 2.2, 1.5, 2.4}; // kWh/kL

    int dim = 10, nParticles = 35, iterations = 100;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(dim));
    vector<vector<double>> vel(nParticles, vector<double>(dim));
    vector<vector<double>> pBestPos(nParticles, vector<double>(dim));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos(dim);
    AreaFlowEval gBestEval;
    gBestEval.obj = 1e12;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < dim; ++d) {
            pos[i][d] = randDouble() * pipeCap[d];
            vel[i][d] = -5.0 + randDouble() * 10.0;
        }
        pBestPos[i] = pos[i];
        AreaFlowEval ev = evalWater(pos[i], demands, pipeCap, pipeEnergyCost);
        pBestVal[i] = ev.obj;
        if (ev.obj < gBestEval.obj) {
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
                pos[i][d] = max(0.0, min(pipeCap[d], pos[i][d] + vel[i][d]));
            }
            AreaFlowEval ev = evalWater(pos[i], demands, pipeCap, pipeEnergyCost);
            if (ev.obj < pBestVal[i]) {
                pBestVal[i] = ev.obj;
                pBestPos[i] = pos[i];
                if (ev.obj < gBestEval.obj) {
                    gBestEval = ev;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 25 == 0 || it == iterations) {
            cout << "Iteration " << setw(3) << it << " | Pumping Energy: "
                 << fixed << setprecision(2) << gBestEval.totalEnergy
                 << " kWh | Penalty: " << gBestEval.penalty << "\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED WATER DISTRIBUTION PLAN\n";
    cout << "----------------------------------------\n";
    cout << left << setw(14) << "Area" << setw(10) << "Demand" << setw(12) << "Primary"
         << setw(12) << "Secondary" << "Total Sent\n";
    cout << "----------------------------------------------------------\n";
    for (int a = 0; a < 5; ++a) {
        cout << left << setw(14) << areas[a]
             << setw(10) << fixed << setprecision(1) << demands[a]
             << setw(12) << gBestPos[2 * a]
             << setw(12) << gBestPos[2 * a + 1]
             << gBestEval.delivered[a] << "\n";
    }
    cout << "\nTotal Pumping Energy : " << fixed << setprecision(2) << gBestEval.totalEnergy << " kWh\n";
    cout << "Demand/Cap Violations: " << (gBestEval.penalty < 1e-3 ? "None" : "Present") << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
