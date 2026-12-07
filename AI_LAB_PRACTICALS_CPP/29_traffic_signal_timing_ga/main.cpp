// Practical No: 29
// Practical Title: Traffic Signal Green Duration Optimization using Genetic Algorithm
// Algorithm Used: Real-Valued Genetic Algorithm
// Objective: Optimize green durations for 4 traffic signals within bounds to minimize average vehicle waiting time.

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

double avgWaitingTime(const vector<double>& greens, const vector<double>& volumes, double cycle = 120.0) {
    double totalWait = 0.0, totalVol = 0.0;
    for (double v : volumes) totalVol += v;

    for (int i = 0; i < static_cast<int>(greens.size()); ++i) {
        double red = max(10.0, cycle - greens[i]);
        double demandGreen = (volumes[i] / totalVol) * cycle * 0.85;
        double overflow = max(0.0, demandGreen - greens[i]) * 2.5;
        double wait = (red * red) / (2.0 * cycle) + overflow;
        totalWait += wait * volumes[i];
    }
    return totalWait / totalVol;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 29\n";
    cout << "TRAFFIC SIGNAL TIMING (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Real-Valued Genetic Algorithm\n\n";

    vector<string> names = {"Signal_North", "Signal_East", "Signal_South", "Signal_West"};
    vector<double> volumes = {450, 720, 310, 580};
    double minG = 15.0, maxG = 75.0;

    vector<double> initial = {30.0, 30.0, 30.0, 30.0};
    double initialWait = avgWaitingTime(initial, volumes);

    int popSize = 40, generations = 80;
    vector<vector<double>> pop(popSize, vector<double>(4));
    for (int i = 0; i < popSize; ++i) {
        for (int j = 0; j < 4; ++j) pop[i][j] = minG + randDouble() * (maxG - minG);
    }

    vector<double> best = initial;
    double bestWait = numeric_limits<double>::infinity();

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> waits(popSize), fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            waits[i] = avgWaitingTime(pop[i], volumes);
            fits[i] = 1.0 / (1.0 + waits[i]);
            if (waits[i] < bestWait) {
                bestWait = waits[i];
                best = pop[i];
            }
        }
        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Generation " << setw(2) << gen << " | Best Avg Waiting Time: "
                 << fixed << setprecision(2) << bestWait << " sec\n";
        }

        vector<vector<double>> nextPop = {best};
        while (static_cast<int>(nextPop.size()) < popSize) {
            auto select = [&]() {
                int b = randInt(0, popSize - 1);
                for (int k = 1; k < 3; ++k) {
                    int c = randInt(0, popSize - 1);
                    if (fits[c] > fits[b]) b = c;
                }
                return b;
            };
            const auto& p1 = pop[select()];
            const auto& p2 = pop[select()];
            double alpha = randDouble();
            vector<double> child(4);
            for (int j = 0; j < 4; ++j) {
                child[j] = alpha * p1[j] + (1.0 - alpha) * p2[j];
                if (randDouble() < 0.25) child[j] += (randDouble() * 12.0 - 6.0);
                child[j] = max(minG, min(maxG, child[j]));
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "INITIAL vs OPTIMIZED SIGNAL TIMINGS\n";
    cout << "----------------------------------------\n";
    cout << left << setw(14) << "Signal" << setw(10) << "Volume"
         << setw(14) << "Initial(s)" << "Optimized(s)\n";
    cout << "--------------------------------------------------\n";
    for (int i = 0; i < 4; ++i) {
        cout << left << setw(14) << names[i] << setw(10) << static_cast<int>(volumes[i])
             << setw(14) << fixed << setprecision(2) << initial[i] << best[i] << "\n";
    }
    double pct = ((initialWait - bestWait) / initialWait) * 100.0;
    cout << "\nInitial Avg Waiting Time   : " << fixed << setprecision(2) << initialWait << " sec\n";
    cout << "Optimized Avg Waiting Time : " << bestWait << " sec (" << setprecision(1) << pct << "% reduction)\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
