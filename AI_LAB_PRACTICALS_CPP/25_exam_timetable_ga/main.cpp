// Practical No: 25
// Practical Title: Examination Timetable Optimization using Genetic Algorithm
// Algorithm Used: Genetic Algorithm
// Objective: Schedule 10 subjects across 5 days (3 slots/day) minimizing conflicts among shared-student subjects.

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

int countConflicts(const vector<int>& tt, const vector<pair<int, int>>& conflicts) {
    int c = 0;
    for (const auto& p : conflicts) {
        if (tt[p.first] == tt[p.second]) c++;
    }
    return c;
}

double calcFitness(const vector<int>& tt, const vector<pair<int, int>>& conflicts) {
    int conf = countConflicts(tt, conflicts);
    set<int> days;
    for (int slot : tt) days.insert(slot / 3);
    return 1.0 / (1.0 + conf * 10.0) + 0.01 * static_cast<double>(days.size());
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 25\n";
    cout << "EXAM TIMETABLE OPTIMIZATION (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm\n\n";

    vector<string> subjects = {
        "AI", "CN", "DBMS", "OS", "ML",
        "Cloud", "CyberSec", "IoT", "DataSci", "Compiler"
    };
    vector<string> slotNames;
    for (int d = 1; d <= 5; ++d) {
        for (int s = 1; s <= 3; ++s) {
            slotNames.push_back("Day " + to_string(d) + " - Slot " + to_string(s));
        }
    }

    vector<pair<int, int>> conflicts = {
        {0, 4}, {0, 2}, {1, 3}, {1, 6}, {2, 8},
        {3, 9}, {4, 8}, {5, 6}, {5, 7}, {6, 7},
        {0, 8}, {2, 5}, {3, 7}
    };

    int nSubj = static_cast<int>(subjects.size());
    int nSlots = static_cast<int>(slotNames.size());
    int popSize = 50, generations = 80;

    vector<vector<int>> pop(popSize, vector<int>(nSubj));
    for (int i = 0; i < popSize; ++i) {
        for (int j = 0; j < nSubj; ++j) pop[i][j] = randInt(0, nSlots - 1);
    }

    vector<int> bestTT;
    double bestFit = -1.0;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            fits[i] = calcFitness(pop[i], conflicts);
            if (fits[i] > bestFit) {
                bestFit = fits[i];
                bestTT = pop[i];
            }
        }
        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Generation " << setw(2) << gen << " | Conflicts: "
                 << countConflicts(bestTT, conflicts)
                 << " | Best Fitness: " << fixed << setprecision(4) << bestFit << "\n";
        }

        vector<vector<int>> nextPop = {bestTT};
        while (static_cast<int>(nextPop.size()) < popSize) {
            auto select = [&]() {
                int best = randInt(0, popSize - 1);
                for (int k = 1; k < 3; ++k) {
                    int c = randInt(0, popSize - 1);
                    if (fits[c] > fits[best]) best = c;
                }
                return best;
            };
            const vector<int>& p1 = pop[select()];
            const vector<int>& p2 = pop[select()];
            int pt = randInt(1, nSubj - 1);
            vector<int> child(nSubj);
            for (int j = 0; j < nSubj; ++j) child[j] = (j < pt) ? p1[j] : p2[j];
            for (int j = 0; j < nSubj; ++j) {
                if (randDouble() < 0.15) child[j] = randInt(0, nSlots - 1);
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED EXAMINATION TIMETABLE\n";
    cout << "----------------------------------------\n";
    cout << left << setw(12) << "Subject" << "Assigned Slot\n";
    cout << "--------------------------------\n";
    for (int i = 0; i < nSubj; ++i) {
        cout << left << setw(12) << subjects[i] << slotNames[bestTT[i]] << "\n";
    }
    cout << "\nTotal Student Conflicts : " << countConflicts(bestTT, conflicts) << "\n";
    cout << "Final Fitness Score     : " << fixed << setprecision(4) << bestFit << "\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
