// Practical No: 19
// Practical Title: Manufacturing Job Shop Scheduling using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Schedule job operations on machines with no machine overlap and strict precedence ordering.

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Operation {
    string name;
    string job;
    string machine;
    int duration;
    int prevOpIdx; // -1 if first operation in job
};

bool intervalsOverlap(int s1, int d1, int s2, int d2) {
    return max(s1, s2) < min(s1 + d1, s2 + d2);
}

bool isStartValid(int opIdx, int startT, const vector<int>& startTimes,
                  const vector<Operation>& ops) {
    int prev = ops[opIdx].prevOpIdx;
    if (prev != -1) {
        if (startT < startTimes[prev] + ops[prev].duration) return false;
    }
    for (int i = 0; i < opIdx; ++i) {
        if (ops[i].machine == ops[opIdx].machine) {
            if (intervalsOverlap(startT, ops[opIdx].duration, startTimes[i], ops[i].duration)) {
                return false;
            }
        }
    }
    return true;
}

bool solveJobShopCSP(int opIdx, int maxTime, vector<int>& startTimes,
                     const vector<Operation>& ops) {
    if (opIdx == static_cast<int>(ops.size())) return true;

    for (int t = 0; t <= maxTime - ops[opIdx].duration; ++t) {
        if (isStartValid(opIdx, t, startTimes, ops)) {
            startTimes[opIdx] = t;
            if (solveJobShopCSP(opIdx + 1, maxTime, startTimes, ops)) return true;
            startTimes[opIdx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 19\n";
    cout << "JOB SHOP SCHEDULING (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<Operation> ops = {
        {"J1_Op1", "Job_1", "M1", 3, -1},
        {"J1_Op2", "Job_1", "M2", 2, 0},
        {"J2_Op1", "Job_2", "M2", 4, -1},
        {"J2_Op2", "Job_2", "M3", 3, 2},
        {"J3_Op1", "Job_3", "M1", 2, -1},
        {"J3_Op2", "Job_3", "M3", 2, 4}
    };

    int n = static_cast<int>(ops.size());
    int maxTime = 10;
    vector<int> startTimes(n, -1);

    if (solveJobShopCSP(0, maxTime, startTimes, ops)) {
        cout << left << setw(10) << "Op" << setw(8) << "Job" << setw(9) << "Machine"
             << setw(7) << "Start" << setw(10) << "Duration" << "End\n";
        cout << "--------------------------------------------------\n";
        int makespan = 0;
        for (int i = 0; i < n; ++i) {
            int endT = startTimes[i] + ops[i].duration;
            makespan = max(makespan, endT);
            cout << left << setw(10) << ops[i].name << setw(8) << ops[i].job
                 << setw(9) << ops[i].machine << setw(7) << startTimes[i]
                 << setw(10) << ops[i].duration << endT << "\n";
        }
        cout << "\nTotal Makespan: " << makespan << " time units\n";
        cout << "Constraint Verification: PASSED (Precedence & machine exclusivity satisfied)\n";
    } else {
        cout << "No valid schedule found within time horizon.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
