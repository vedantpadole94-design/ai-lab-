// Practical No: 27
// Practical Title: Manufacturing Production Scheduling (Makespan) using Genetic Algorithm
// Algorithm Used: Genetic Algorithm (Operation-Based Permutation + POX Crossover)
// Objective: Minimize makespan for 5 products across 3 machines respecting dependencies and availability.

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct OpSpec {
    int machine;
    int duration;
};

struct OpLog {
    string opName;
    int machine;
    int start;
    int end;
};

int evaluateMakespan(const vector<int>& chrom, const vector<vector<OpSpec>>& jobs,
                     const vector<int>& machineAvail, vector<OpLog>& log) {
    int nJobs = static_cast<int>(jobs.size());
    vector<int> nextOp(nJobs, 0), jobReady(nJobs, 0);
    vector<int> machReady = machineAvail;
    log.clear();

    for (int j : chrom) {
        int opIdx = nextOp[j];
        int mach = jobs[j][opIdx].machine;
        int dur = jobs[j][opIdx].duration;
        int startT = max(jobReady[j], machReady[mach]);
        int endT = startT + dur;
        jobReady[j] = endT;
        machReady[mach] = endT;
        nextOp[j]++;
        log.push_back({"P" + to_string(j + 1) + "-Op" + to_string(opIdx + 1), mach + 1, startT, endT});
    }
    return *max_element(jobReady.begin(), jobReady.end());
}

vector<int> poxCrossover(const vector<int>& p1, const vector<int>& p2, int nJobs) {
    vector<bool> chosen(nJobs, false);
    chosen[randInt(0, nJobs - 1)] = true;
    chosen[randInt(0, nJobs - 1)] = true;

    int len = static_cast<int>(p1.size());
    vector<int> child(len, -1);
    for (int i = 0; i < len; ++i) {
        if (chosen[p1[i]]) child[i] = p1[i];
    }
    int idx = 0;
    for (int g : p2) {
        if (!chosen[g]) {
            while (child[idx] != -1) idx++;
            child[idx] = g;
        }
    }
    return child;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 27\n";
    cout << "PRODUCTION SCHEDULING (GA - MAKESPAN)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm (POX Crossover)\n\n";

    // 5 products, each with 3 sequential operations on machines 0..2
    vector<vector<OpSpec>> jobs = {
        {{0, 3}, {1, 2}, {2, 4}},
        {{1, 4}, {0, 3}, {2, 2}},
        {{2, 3}, {0, 2}, {1, 3}},
        {{0, 2}, {2, 4}, {1, 3}},
        {{1, 3}, {2, 2}, {0, 4}}
    };
    vector<int> machineAvail = {0, 1, 0};

    vector<int> base;
    for (int j = 0; j < static_cast<int>(jobs.size()); ++j) {
        for (int k = 0; k < static_cast<int>(jobs[j].size()); ++k) base.push_back(j);
    }
    int len = static_cast<int>(base.size());
    int popSize = 40, generations = 80;

    vector<vector<int>> pop(popSize, base);
    for (int i = 0; i < popSize; ++i) {
        for (int j = len - 1; j > 0; --j) swap(pop[i][j], pop[i][randInt(0, j)]);
    }

    vector<int> bestChrom;
    vector<OpLog> bestLog;
    int bestMakespan = 1000000;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<int> makespans(popSize);
        vector<double> fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            vector<OpLog> log;
            makespans[i] = evaluateMakespan(pop[i], jobs, machineAvail, log);
            fits[i] = 1.0 / makespans[i];
            if (makespans[i] < bestMakespan) {
                bestMakespan = makespans[i];
                bestChrom = pop[i];
                bestLog = log;
            }
        }
        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Generation " << setw(2) << gen << " | Best Makespan: " << bestMakespan << " units\n";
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
            vector<int> child = poxCrossover(pop[select()], pop[select()], static_cast<int>(jobs.size()));
            if (randDouble() < 0.25) swap(child[randInt(0, len - 1)], child[randInt(0, len - 1)]);
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED PRODUCTION SCHEDULE\n";
    cout << "----------------------------------------\n";
    cout << left << setw(12) << "Operation" << setw(10) << "Machine" << setw(8) << "Start" << "End\n";
    cout << "-------------------------------------\n";
    for (const auto& entry : bestLog) {
        cout << left << setw(12) << entry.opName << setw(10) << ("M" + to_string(entry.machine))
             << setw(8) << entry.start << entry.end << "\n";
    }
    cout << "\nMinimum Makespan Found: " << bestMakespan << " units\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
