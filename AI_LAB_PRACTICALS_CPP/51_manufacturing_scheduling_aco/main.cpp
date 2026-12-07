// Practical No: 51
// Practical Title: Manufacturing Job Scheduling using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Schedule 10 production jobs on 5 machines obeying job dependencies to minimize total completion time.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct JobSpec {
    int machine;    // 0..4
    int procTime;
    int prereqJob;  // -1 if no dependency
};

int evaluateJobSequence(const vector<int>& seq, const vector<JobSpec>& jobs, int nMachines,
                        vector<int>& startT, vector<int>& endT) {
    int nJobs = static_cast<int>(jobs.size());
    startT.assign(nJobs, 0);
    endT.assign(nJobs, 0);
    vector<int> machFree(nMachines, 0);

    for (int j : seq) {
        int preReady = (jobs[j].prereqJob == -1) ? 0 : endT[jobs[j].prereqJob];
        int st = max(preReady, machFree[jobs[j].machine]);
        int en = st + jobs[j].procTime;
        startT[j] = st;
        endT[j] = en;
        machFree[jobs[j].machine] = en;
    }
    return *max_element(endT.begin(), endT.end());
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 51\n";
    cout << "MANUFACTURING SCHEDULING (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (5 Machines, 10 Jobs)\n\n";

    // 10 jobs across 5 machines (0..4) with precedence dependencies
    vector<JobSpec> jobs = {
        {0, 4, -1}, // J0
        {1, 3, -1}, // J1
        {2, 5,  0}, // J2 depends on J0
        {3, 2,  1}, // J3 depends on J1
        {4, 6, -1}, // J4
        {0, 3,  2}, // J5 depends on J2
        {1, 4,  3}, // J6 depends on J3
        {2, 2,  4}, // J7 depends on J4
        {3, 5,  5}, // J8 depends on J5
        {4, 3,  6}  // J9 depends on J6
    };
    int nJobs = 10, nMachines = 5;
    int nAnts = 20, iterations = 40;
    double alpha = 1.0, beta = 2.0, rho = 0.35, Q = 100.0;

    // pher[step][job] represents desirability of scheduling job at position step
    vector<vector<double>> pher(nJobs, vector<double>(nJobs, 1.0));
    vector<int> bestSeq;
    int bestMakespan = 1000000;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> seqs(nAnts);
        vector<int> makespans(nAnts, 0);

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> done(nJobs, false);
            for (int step = 0; step < nJobs; ++step) {
                vector<int> eligible;
                vector<double> probs;
                double sumP = 0.0;
                for (int j = 0; j < nJobs; ++j) {
                    if (!done[j] && (jobs[j].prereqJob == -1 || done[jobs[j].prereqJob])) {
                        double p = pow(pher[step][j], alpha) * pow(1.0 / jobs[j].procTime, beta);
                        eligible.push_back(j);
                        probs.push_back(p);
                        sumP += p;
                    }
                }
                double r = randDouble() * sumP, cum = 0.0;
                int chosen = eligible[0];
                for (int k = 0; k < static_cast<int>(eligible.size()); ++k) {
                    cum += probs[k];
                    if (cum >= r) { chosen = eligible[k]; break; }
                }
                seqs[a].push_back(chosen);
                done[chosen] = true;
            }
            vector<int> sT, eT;
            makespans[a] = evaluateJobSequence(seqs[a], jobs, nMachines, sT, eT);
            if (makespans[a] < bestMakespan) {
                bestMakespan = makespans[a];
                bestSeq = seqs[a];
            }
        }

        for (int s = 0; s < nJobs; ++s)
            for (int j = 0; j < nJobs; ++j) pher[s][j] *= (1.0 - rho);

        for (int a = 0; a < nAnts; ++a) {
            double dep = Q / makespans[a];
            for (int s = 0; s < nJobs; ++s) {
                pher[s][seqs[a][s]] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Makespan: " << bestMakespan << " units\n";
        }
    }

    vector<int> startT, endT;
    evaluateJobSequence(bestSeq, jobs, nMachines, startT, endT);

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED JOB SEQUENCE (ACO)\n";
    cout << "----------------------------------------\n";
    cout << left << setw(8) << "Order" << setw(8) << "Job" << setw(10) << "Machine"
         << setw(8) << "Start" << "End\n";
    cout << "----------------------------------------\n";
    for (int i = 0; i < nJobs; ++i) {
        int j = bestSeq[i];
        cout << left << setw(8) << (i + 1) << setw(8) << ("Job_" + to_string(j + 1))
             << setw(10) << ("M" + to_string(jobs[j].machine + 1))
             << setw(8) << startT[j] << endT[j] << "\n";
    }
    cout << "\nMinimum Production Time (Makespan): " << bestMakespan << " units\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
