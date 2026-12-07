// Practical No: 24
// Practical Title: Optimal Employee-Task Assignment using Genetic Algorithm
// Algorithm Used: Genetic Algorithm (Order Crossover + Swap Mutation)
// Objective: Assign 8 tasks to 8 employees (1-to-1) to maximize total team productivity.

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

int calcProductivity(const vector<int>& chrom, const vector<vector<int>>& compat) {
    int total = 0;
    for (int e = 0; e < static_cast<int>(chrom.size()); ++e) {
        total += compat[e][chrom[e]];
    }
    return total;
}

vector<int> orderCrossover(const vector<int>& p1, const vector<int>& p2) {
    int n = static_cast<int>(p1.size());
    int a = randInt(0, n - 1), b = randInt(0, n - 1);
    if (a > b) swap(a, b);
    vector<int> child(n, -1);
    vector<bool> used(n, false);
    for (int i = a; i <= b; ++i) {
        child[i] = p1[i];
        used[p1[i]] = true;
    }
    int idx = 0;
    for (int i = 0; i < n; ++i) {
        if (!used[p2[i]]) {
            while (child[idx] != -1) idx++;
            child[idx] = p2[i];
        }
    }
    return child;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 24\n";
    cout << "EMPLOYEE-TASK ASSIGNMENT (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm (Permutation Encoding)\n\n";

    vector<vector<int>> compat = {
        {9, 4, 6, 3, 7, 5, 8, 2},
        {5, 8, 4, 9, 3, 6, 5, 7},
        {6, 3, 9, 5, 8, 4, 7, 6},
        {4, 7, 5, 8, 6, 9, 3, 5},
        {8, 6, 7, 4, 9, 5, 6, 4},
        {3, 9, 5, 6, 4, 8, 7, 5},
        {7, 5, 8, 6, 5, 4, 9, 6},
        {4, 6, 3, 7, 5, 6, 4, 9}
    };

    int n = 8, popSize = 40, generations = 80;
    vector<vector<int>> pop(popSize, vector<int>(n));
    for (int i = 0; i < popSize; ++i) {
        for (int j = 0; j < n; ++j) pop[i][j] = j;
        for (int j = n - 1; j > 0; --j) swap(pop[i][j], pop[i][randInt(0, j)]);
    }

    vector<int> bestChrom;
    int bestScore = -1;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<int> scores(popSize);
        for (int i = 0; i < popSize; ++i) {
            scores[i] = calcProductivity(pop[i], compat);
            if (scores[i] > bestScore) {
                bestScore = scores[i];
                bestChrom = pop[i];
            }
        }
        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Generation " << setw(2) << gen << " | Best Productivity Score: " << bestScore << "\n";
        }

        vector<vector<int>> nextPop = {bestChrom};
        while (static_cast<int>(nextPop.size()) < popSize) {
            auto select = [&]() {
                int best = randInt(0, popSize - 1);
                for (int k = 1; k < 3; ++k) {
                    int c = randInt(0, popSize - 1);
                    if (scores[c] > scores[best]) best = c;
                }
                return best;
            };
            vector<int> child = orderCrossover(pop[select()], pop[select()]);
            if (randDouble() < 0.2) swap(child[randInt(0, n - 1)], child[randInt(0, n - 1)]);
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMAL EMPLOYEE-TASK ALLOCATION\n";
    cout << "----------------------------------------\n";
    cout << left << setw(12) << "Employee" << setw(12) << "Task" << "Productivity\n";
    cout << "------------------------------------\n";
    for (int e = 0; e < n; ++e) {
        cout << left << setw(12) << ("Emp_" + to_string(e + 1))
             << setw(12) << ("Task_" + to_string(bestChrom[e] + 1))
             << compat[e][bestChrom[e]] << "\n";
    }
    cout << "\nTotal Productivity Score: " << bestScore << " / 80\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
