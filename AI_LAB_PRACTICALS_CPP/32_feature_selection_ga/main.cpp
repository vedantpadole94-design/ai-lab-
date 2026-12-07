// Practical No: 32
// Practical Title: Feature Selection for ML Dataset using Genetic Algorithm
// Algorithm Used: Binary Genetic Algorithm + Gaussian Naive Bayes Classifier
// Objective: Select an optimal subset out of 20 features maximizing classification accuracy while minimizing feature count.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

double randNormal() {
    double u1 = max(1e-7, randDouble());
    double u2 = randDouble();
    return sqrt(-2.0 * log(u1)) * cos(2.0 * 3.14159265358979323846 * u2);
}

void buildDataset(vector<vector<double>>& X, vector<int>& y, int nSamples, int nFeatures) {
    X.assign(nSamples, vector<double>(nFeatures, 0.0));
    y.assign(nSamples, 0);
    double w[6] = {2.2, -1.8, 1.9, -2.0, 1.5, 1.7};

    for (int i = 0; i < nSamples; ++i) {
        for (int f = 0; f < nFeatures; ++f) X[i][f] = randNormal();
        double logit = 0.0;
        for (int f = 0; f < 6; ++f) logit += X[i][f] * w[f];
        logit += randNormal() * 0.5;
        y[i] = (logit > 0.0) ? 1 : 0;
        // Features 6..9 are redundant noisy copies of 0..3; 10..19 are pure noise
        for (int f = 0; f < 4; ++f) {
            X[i][6 + f] = X[i][f] * 0.8 + randNormal() * 0.4;
        }
    }
}

double gaussianNBAccuracy(const vector<vector<double>>& X, const vector<int>& y,
                          int split, const vector<int>& mask) {
    vector<int> sel;
    for (int f = 0; f < static_cast<int>(mask.size()); ++f) {
        if (mask[f] == 1) sel.push_back(f);
    }
    if (sel.empty()) return 0.0;

    int k = static_cast<int>(sel.size());
    vector<double> mean0(k, 0.0), mean1(k, 0.0), var0(k, 0.0), var1(k, 0.0);
    int cnt0 = 0, cnt1 = 0;

    for (int i = 0; i < split; ++i) {
        if (y[i] == 0) { cnt0++; for (int j = 0; j < k; ++j) mean0[j] += X[i][sel[j]]; }
        else           { cnt1++; for (int j = 0; j < k; ++j) mean1[j] += X[i][sel[j]]; }
    }
    if (cnt0 == 0 || cnt1 == 0) return 0.0;
    for (int j = 0; j < k; ++j) { mean0[j] /= cnt0; mean1[j] /= cnt1; }

    for (int i = 0; i < split; ++i) {
        for (int j = 0; j < k; ++j) {
            double v = X[i][sel[j]];
            if (y[i] == 0) var0[j] += (v - mean0[j]) * (v - mean0[j]);
            else           var1[j] += (v - mean1[j]) * (v - mean1[j]);
        }
    }
    for (int j = 0; j < k; ++j) {
        var0[j] = var0[j] / cnt0 + 1e-6;
        var1[j] = var1[j] / cnt1 + 1e-6;
    }

    int correct = 0;
    int testCount = static_cast<int>(X.size()) - split;
    for (int i = split; i < static_cast<int>(X.size()); ++i) {
        double lp0 = log(static_cast<double>(cnt0) / split);
        double lp1 = log(static_cast<double>(cnt1) / split);
        for (int j = 0; j < k; ++j) {
            double v = X[i][sel[j]];
            lp0 -= 0.5 * (log(2.0 * 3.14159265358979323846 * var0[j]) + (v - mean0[j]) * (v - mean0[j]) / var0[j]);
            lp1 -= 0.5 * (log(2.0 * 3.14159265358979323846 * var1[j]) + (v - mean1[j]) * (v - mean1[j]) / var1[j]);
        }
        int pred = (lp1 > lp0) ? 1 : 0;
        if (pred == y[i]) correct++;
    }
    return static_cast<double>(correct) / testCount;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 32\n";
    cout << "FEATURE SELECTION (GENETIC ALGORITHM)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Binary Genetic Algorithm + Gaussian Naive Bayes\n\n";

    int nSamples = 200, nFeatures = 20;
    int split = 140;
    vector<vector<double>> X;
    vector<int> y;
    buildDataset(X, y, nSamples, nFeatures);

    vector<int> allMask(nFeatures, 1);
    double allAcc = gaussianNBAccuracy(X, y, split, allMask);
    cout << "Dataset: 200 samples, 20 features (6 informative, 4 redundant, 10 noise)\n";
    cout << "Baseline (All 20 Features) Test Accuracy: " << fixed << setprecision(2) << allAcc * 100.0 << "%\n\n";

    int popSize = 40, generations = 50;
    vector<vector<int>> pop(popSize, vector<int>(nFeatures));
    for (int i = 0; i < popSize; ++i) {
        for (int f = 0; f < nFeatures; ++f) pop[i][f] = randInt(0, 1);
        pop[i][randInt(0, nFeatures - 1)] = 1;
    }

    vector<int> bestMask = allMask;
    double bestFit = -1e9, bestAcc = 0.0;
    int bestCount = 20;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            int cnt = 0;
            for (int b : pop[i]) cnt += b;
            double acc = gaussianNBAccuracy(X, y, split, pop[i]);
            fits[i] = (cnt == 0) ? -1.0 : (acc - 0.006 * cnt);
            if (fits[i] > bestFit) {
                bestFit = fits[i];
                bestMask = pop[i];
                bestAcc = acc;
                bestCount = cnt;
            }
        }
        if (gen == 1 || gen % 10 == 0 || gen == generations) {
            cout << "Generation " << setw(2) << gen << " | Best Acc: "
                 << fixed << setprecision(2) << bestAcc * 100.0
                 << "% | Selected Features: " << bestCount << "/20\n";
        }

        vector<vector<int>> nextPop = {bestMask};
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
            int pt = randInt(1, nFeatures - 1);
            vector<int> child(nFeatures);
            int sum = 0;
            for (int f = 0; f < nFeatures; ++f) {
                child[f] = (f < pt) ? p1[f] : p2[f];
                if (randDouble() < 0.08) child[f] = 1 - child[f];
                sum += child[f];
            }
            if (sum == 0) child[randInt(0, nFeatures - 1)] = 1;
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "FEATURE SELECTION COMPARISON\n";
    cout << "----------------------------------------\n";
    cout << "Binary Mask       : ";
    for (int b : bestMask) cout << b;
    cout << "\nSelected Indices  : [";
    bool first = true;
    for (int f = 0; f < nFeatures; ++f) {
        if (bestMask[f]) { if (!first) cout << ", "; cout << f; first = false; }
    }
    cout << "]\nAll 20 Features   : " << fixed << setprecision(2) << allAcc * 100.0 << "% accuracy\n";
    cout << "GA Selected (" << bestCount << ")   : " << bestAcc * 100.0 << "% accuracy\n";
    cout << "Note: GA returns the best subset found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
