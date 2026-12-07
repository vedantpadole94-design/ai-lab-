// Practical No: 28
// Practical Title: Cloud Task-to-VM Allocation using Genetic Algorithm
// Algorithm Used: Genetic Algorithm
// Objective: Allocate 20 tasks to 10 VMs minimizing load imbalance and wastage while penalizing overloaded VMs.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct EvalVM {
    double fitness;
    double imbalance;
    double wastage;
    double penalty;
    vector<double> cpuU;
    vector<double> memU;
};

EvalVM evalAllocation(const vector<int>& chrom, const vector<pair<int, int>>& tasks,
                      const vector<pair<int, int>>& vms) {
    int nVMs = static_cast<int>(vms.size());
    vector<double> cpuUsed(nVMs, 0.0), memUsed(nVMs, 0.0);
    for (int t = 0; t < static_cast<int>(chrom.size()); ++t) {
        cpuUsed[chrom[t]] += tasks[t].first;
        memUsed[chrom[t]] += tasks[t].second;
    }

    EvalVM res;
    res.cpuU.resize(nVMs);
    res.memU.resize(nVMs);
    res.penalty = 0.0;
    double sumCpu = 0.0, sumMem = 0.0;

    for (int i = 0; i < nVMs; ++i) {
        res.cpuU[i] = cpuUsed[i] / vms[i].first;
        res.memU[i] = memUsed[i] / vms[i].second;
        sumCpu += res.cpuU[i];
        sumMem += res.memU[i];
        if (res.cpuU[i] > 1.0) res.penalty += (res.cpuU[i] - 1.0) * 100.0;
        if (res.memU[i] > 1.0) res.penalty += (res.memU[i] - 1.0) * 100.0;
    }

    double avgCpu = sumCpu / nVMs, avgMem = sumMem / nVMs;
    res.imbalance = 0.0;
    res.wastage = 0.0;
    for (int i = 0; i < nVMs; ++i) {
        res.imbalance += fabs(res.cpuU[i] - avgCpu) + fabs(res.memU[i] - avgMem);
        res.wastage += fabs(res.cpuU[i] - res.memU[i]);
    }
    res.fitness = 1.0 / (1.0 + res.imbalance + res.wastage + res.penalty);
    return res;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 28\n";
    cout << "CLOUD TASK-TO-VM ALLOCATION (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm (10 VMs, 20 Tasks)\n\n";

    vector<pair<int, int>> vms(10, {16, 32});
    vector<pair<int, int>> tasks(20);
    for (int t = 0; t < 20; ++t) {
        tasks[t] = {randInt(2, 6), randInt(4, 12)};
    }

    // Round-robin baseline
    vector<int> base(20);
    for (int t = 0; t < 20; ++t) base[t] = t % 10;
    EvalVM baseEval = evalAllocation(base, tasks, vms);

    int popSize = 50, generations = 100;
    vector<vector<int>> pop(popSize, vector<int>(20));
    for (int i = 0; i < popSize; ++i) {
        for (int t = 0; t < 20; ++t) pop[i][t] = randInt(0, 9);
    }

    vector<int> bestChrom;
    EvalVM bestEval;
    bestEval.fitness = -1.0;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            EvalVM ev = evalAllocation(pop[i], tasks, vms);
            fits[i] = ev.fitness;
            if (ev.fitness > bestEval.fitness) {
                bestEval = ev;
                bestChrom = pop[i];
            }
        }
        if (gen == 1 || gen % 25 == 0 || gen == generations) {
            cout << "Generation " << setw(3) << gen << " | Fitness: " << fixed << setprecision(4) << bestEval.fitness
                 << " | Imbalance: " << setprecision(3) << bestEval.imbalance
                 << " | Penalty: " << setprecision(2) << bestEval.penalty << "\n";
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
            const auto& p1 = pop[select()];
            const auto& p2 = pop[select()];
            int pt = randInt(1, 19);
            vector<int> child(20);
            for (int t = 0; t < 20; ++t) {
                child[t] = (t < pt) ? p1[t] : p2[t];
                if (randDouble() < 0.1) child[t] = randInt(0, 9);
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED VM RESOURCE UTILIZATION\n";
    cout << "----------------------------------------\n";
    for (int i = 0; i < 10; ++i) {
        cout << "  VM-" << setw(2) << setfill('0') << (i + 1) << setfill(' ')
             << " | CPU: " << setw(5) << fixed << setprecision(1) << bestEval.cpuU[i] * 100.0 << "%"
             << " | Mem: " << setw(5) << bestEval.memU[i] * 100.0 << "% | Tasks: [";
        bool first = true;
        for (int t = 0; t < 20; ++t) {
            if (bestChrom[t] == i) {
                if (!first) cout << ", ";
                cout << "T" << t;
                first = false;
            }
        }
        cout << "]\n";
    }

    cout << "\n--- BEFORE vs AFTER OPTIMIZATION ---\n";
    cout << fixed << setprecision(3);
    cout << "  Baseline (Round-Robin) -> Imbalance: " << baseEval.imbalance << ", Wastage: " << baseEval.wastage << ", Penalty: " << baseEval.penalty << "\n";
    cout << "  GA Optimized           -> Imbalance: " << bestEval.imbalance << ", Wastage: " << bestEval.wastage << ", Penalty: " << bestEval.penalty << "\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
