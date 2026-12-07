// Practical No: 37
// Practical Title: Cloud VM Resource Allocation using PSO
// Algorithm Used: Particle Swarm Optimization (PSO)
// Objective: Allocate 20 tasks among 10 VMs minimizing load imbalance and wastage while respecting VM capacity.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

struct VMEval {
    double cost, imbalance, wastage, penalty;
    vector<int> assign;
    vector<double> cpuU, memU;
};

VMEval evalVM(const vector<double>& pos, const vector<pair<int, int>>& tasks,
              const vector<pair<int, int>>& vms) {
    int nTasks = static_cast<int>(tasks.size());
    int nVMs = static_cast<int>(vms.size());

    VMEval res;
    res.assign.resize(nTasks);
    res.cpuU.assign(nVMs, 0.0);
    res.memU.assign(nVMs, 0.0);

    for (int t = 0; t < nTasks; ++t) {
        int vm = max(0, min(nVMs - 1, static_cast<int>(round(pos[t]))));
        res.assign[t] = vm;
        res.cpuU[vm] += tasks[t].first;
        res.memU[vm] += tasks[t].second;
    }

    double sumCpu = 0.0, sumMem = 0.0;
    res.penalty = 0.0;
    for (int v = 0; v < nVMs; ++v) {
        res.cpuU[v] /= vms[v].first;
        res.memU[v] /= vms[v].second;
        sumCpu += res.cpuU[v];
        sumMem += res.memU[v];
        if (res.cpuU[v] > 1.0) res.penalty += (res.cpuU[v] - 1.0) * 100.0;
        if (res.memU[v] > 1.0) res.penalty += (res.memU[v] - 1.0) * 100.0;
    }

    double avgCpu = sumCpu / nVMs, avgMem = sumMem / nVMs;
    res.imbalance = 0.0;
    res.wastage = 0.0;
    for (int v = 0; v < nVMs; ++v) {
        res.imbalance += fabs(res.cpuU[v] - avgCpu) + fabs(res.memU[v] - avgMem);
        res.wastage += fabs(res.cpuU[v] - res.memU[v]);
    }
    res.cost = res.imbalance + res.wastage + res.penalty;
    return res;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 37\n";
    cout << "CLOUD VM RESOURCE ALLOCATION (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (PSO)\n\n";

    vector<pair<int, int>> vms(10, {16, 32});
    vector<pair<int, int>> tasks(20);
    for (int t = 0; t < 20; ++t) tasks[t] = {randInt(2, 6), randInt(4, 12)};

    vector<double> basePos(20);
    for (int t = 0; t < 20; ++t) basePos[t] = static_cast<double>(t % 10);
    VMEval baseEval = evalVM(basePos, tasks, vms);

    int nParticles = 35, iterations = 80, dim = 20;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(dim));
    vector<vector<double>> vel(nParticles, vector<double>(dim));
    vector<vector<double>> pBestPos(nParticles, vector<double>(dim));
    vector<double> pBestCost(nParticles);

    vector<double> gBestPos(dim);
    VMEval gBestEval;
    gBestEval.cost = 1e9;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < dim; ++d) {
            pos[i][d] = randDouble() * 9.0;
            vel[i][d] = -1.0 + randDouble() * 2.0;
        }
        pBestPos[i] = pos[i];
        VMEval ev = evalVM(pos[i], tasks, vms);
        pBestCost[i] = ev.cost;
        if (ev.cost < gBestEval.cost) {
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
                pos[i][d] = max(0.0, min(9.0, pos[i][d] + vel[i][d]));
            }
            VMEval ev = evalVM(pos[i], tasks, vms);
            if (ev.cost < pBestCost[i]) {
                pBestCost[i] = ev.cost;
                pBestPos[i] = pos[i];
                if (ev.cost < gBestEval.cost) {
                    gBestEval = ev;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 20 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Cost: " << fixed << setprecision(3) << gBestEval.cost
                 << " | Imbalance: " << gBestEval.imbalance << " | Penalty: " << setprecision(2) << gBestEval.penalty << "\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED VM UTILIZATION\n";
    cout << "----------------------------------------\n";
    for (int v = 0; v < 10; ++v) {
        cout << "  VM-" << setw(2) << setfill('0') << (v + 1) << setfill(' ')
             << " | CPU: " << setw(5) << fixed << setprecision(1) << gBestEval.cpuU[v] * 100.0 << "%"
             << " | Mem: " << setw(5) << gBestEval.memU[v] * 100.0 << "% | Tasks: [";
        bool first = true;
        for (int t = 0; t < 20; ++t) {
            if (gBestEval.assign[t] == v) {
                if (!first) cout << ", ";
                cout << "T" << t;
                first = false;
            }
        }
        cout << "]\n";
    }

    cout << "\n--- BEFORE vs AFTER PSO ---\n";
    cout << fixed << setprecision(3);
    cout << "  Before (Round-Robin) -> Imbalance: " << baseEval.imbalance << ", Wastage: " << baseEval.wastage << ", Penalty: " << baseEval.penalty << "\n";
    cout << "  After (PSO)          -> Imbalance: " << gBestEval.imbalance << ", Wastage: " << gBestEval.wastage << ", Penalty: " << gBestEval.penalty << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
