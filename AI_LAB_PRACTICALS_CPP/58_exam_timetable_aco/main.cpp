// Practical No: 58
// Practical Title: Examination Timetable Optimization using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Schedule subjects across available time slots minimizing conflicts between subjects having common students.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

int countConflicts(const vector<int>& tt, const vector<pair<int, int>>& conflicts) {
    int c = 0;
    for (const auto& p : conflicts) {
        if (tt[p.first] == tt[p.second]) c++;
    }
    return c;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 58\n";
    cout << "EXAMINATION TIMETABLE (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (ACO)\n\n";

    vector<string> subjects = {
        "AI", "CN", "DBMS", "OS", "ML",
        "Cloud", "CyberSec", "IoT", "DataSci", "Compiler"
    };
    vector<string> slots;
    for (int d = 1; d <= 5; ++d)
        for (int s = 1; s <= 3; ++s)
            slots.push_back("Day " + to_string(d) + " - Slot " + to_string(s));

    vector<pair<int, int>> conflicts = {
        {0, 4}, {0, 2}, {1, 3}, {1, 6}, {2, 8},
        {3, 9}, {4, 8}, {5, 6}, {5, 7}, {6, 7},
        {0, 8}, {2, 5}, {3, 7}
    };

    int nSubj = static_cast<int>(subjects.size());
    int nSlots = static_cast<int>(slots.size());
    int nAnts = 25, iterations = 40;
    double alpha = 1.0, beta = 2.0, rho = 0.3;

    vector<vector<double>> pher(nSubj, vector<double>(nSlots, 1.0));
    vector<int> bestTT(nSubj, 0);
    int bestConflicts = 1000000;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> antTT(nAnts, vector<int>(nSubj, -1));
        vector<int> antConf(nAnts, 0);

        for (int a = 0; a < nAnts; ++a) {
            for (int subj = 0; subj < nSubj; ++subj) {
                vector<double> probs(nSlots, 0.0);
                double sumP = 0.0;
                for (int sl = 0; sl < nSlots; ++sl) {
                    // Count conflicts with already-assigned subjects if placed in 'sl'
                    int localConf = 0;
                    for (const auto& p : conflicts) {
                        int other = -1;
                        if (p.first == subj) other = p.second;
                        else if (p.second == subj) other = p.first;
                        if (other != -1 && other < subj && antTT[a][other] == sl) {
                            localConf++;
                        }
                    }
                    double heur = 1.0 / (1.0 + localConf * 10.0);
                    probs[sl] = pow(pher[subj][sl], alpha) * pow(heur, beta);
                    sumP += probs[sl];
                }
                double r = randDouble() * sumP, cum = 0.0;
                int chosen = 0;
                for (int sl = 0; sl < nSlots; ++sl) {
                    cum += probs[sl];
                    if (cum >= r) { chosen = sl; break; }
                }
                antTT[a][subj] = chosen;
            }
            antConf[a] = countConflicts(antTT[a], conflicts);
            if (antConf[a] < bestConflicts) {
                bestConflicts = antConf[a];
                bestTT = antTT[a];
            }
        }

        for (int s = 0; s < nSubj; ++s)
            for (int sl = 0; sl < nSlots; ++sl) pher[s][sl] = max(0.1, pher[s][sl] * (1.0 - rho));

        for (int a = 0; a < nAnts; ++a) {
            double dep = 1.0 / (1.0 + antConf[a]);
            for (int s = 0; s < nSubj; ++s) pher[s][antTT[a][s]] += dep;
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Conflicts: " << bestConflicts << "\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED EXAMINATION TIMETABLE (ACO)\n";
    cout << "----------------------------------------\n";
    cout << left << setw(12) << "Subject" << "Assigned Slot\n";
    cout << "--------------------------------\n";
    for (int i = 0; i < nSubj; ++i) {
        cout << left << setw(12) << subjects[i] << slots[bestTT[i]] << "\n";
    }
    cout << "\nTotal Examination Conflicts: " << bestConflicts << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
