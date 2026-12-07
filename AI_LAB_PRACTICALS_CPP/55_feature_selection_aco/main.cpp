// Practical No: 55
// Practical Title: Feature Selection using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO) + Gaussian Naive Bayes Classifier
// Objective: Identify an optimal subset out of 20 features maximizing classification accuracy with fewer features.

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
        for (int f = 0; f < 4; ++f) X[i][6 + f] = X[i][f] * 0.8 + randNormal() * 0.4;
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
        if (((lp1 > lp0) ? 1 : 0) == y[i]) correct++;
    }
    return static_cast<double>(correct) / testCount;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 55\n";
    cout << "FEATURE SELECTION (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization + Gaussian Naive Bayes\n\n";

    int nSamples = 200, nFeatures = 20, split = 140;
    vector<vector<double>> X;
    vector<int> y;
    buildDataset(X, y, nSamples, nFeatures);

    vector<int> allMask(nFeatures, 1);
    double allAcc = gaussianNBAccuracy(X, y, split, allMask);
    cout << "Baseline (All 20 Features) Test Accuracy: " << fixed << setprecision(2) << allAcc * 100.0 << "%\n\n";

    // Heuristic importance: single-feature classification accuracy
    vector<double> heur(nFeatures, 0.5);
    for (int f = 0; f < nFeatures; ++f) {
        vector<int> m(nFeatures, 0);
        m[f] = 1;
        heur[f] = max(0.1, gaussianNBAccuracy(X, y, split, m));
    }

    int nAnts = 25, iterations = 35, subsetSize = 7;
    double alpha = 1.0, beta = 1.5, rho = 0.3;
    vector<double> pher(nFeatures, 1.0);

    vector<int> bestMask = allMask;
    double bestFit = -1e9, bestAcc = 0.0;
    int bestCount = 20;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> antMasks(nAnts, vector<int>(nFeatures, 0));
        vector<double> antFits(nAnts, 0.0);

        for (int a = 0; a < nAnts; ++a) {
            int kTarget = randInt(4, subsetSize + 2);
            vector<bool> chosen(nFeatures, false);
            for (int step = 0; step < kTarget; ++step) {
                vector<int> cands;
                vector<double> probs;
                double sumP = 0.0;
                for (int f = 0; f < nFeatures; ++f) {
                    if (!chosen[f]) {
                        double p = pow(pher[f], alpha) * pow(heur[f], beta);
                        cands.push_back(f);
                        probs.push_back(p);
                        sumP += p;
                    }
                }
                double r = randDouble() * sumP, cum = 0.0;
                int sel = cands[0];
                for (int i = 0; i < static_cast<int>(cands.size()); ++i) {
                    cum += probs[i];
                    if (cum >= r) { sel = cands[i]; break; }
                }
                chosen[sel] = true;
                antMasks[a][sel] = 1;
            }

            double acc = gaussianNBAccuracy(X, y, split, antMasks[a]);
            int cnt = 0;
            for (int b : antMasks[a]) cnt += b;
            double fit = acc - 0.006 * cnt;
            antFits[a] = fit;
            if (fit > bestFit) {
                bestFit = fit;
                bestMask = antMasks[a];
                bestAcc = acc;
                bestCount = cnt;
            }
        }

        for (int f = 0; f < nFeatures; ++f) pher[f] = max(0.1, pher[f] * (1.0 - rho));
        for (int a = 0; a < nAnts; ++a) {
            if (antFits[a] > 0.7) {
                for (int f = 0; f < nFeatures; ++f) {
                    if (antMasks[a][f] == 1) pher[f] += antFits[a] * 0.5;
                }
            }
        }

        if (it == 1 || it % 7 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Acc: " << fixed << setprecision(2)
                 << bestAcc * 100.0 << "% | Selected: " << bestCount << "/20\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "ACO FEATURE SELECTION RESULT\n";
    cout << "----------------------------------------\n";
    cout << "Selected Indices : [";
    bool first = true;
    for (int f = 0; f < nFeatures; ++f) {
        if (bestMask[f]) { if (!first) cout << ", "; cout << f; first = false; }
    }
    cout << "]\nAll 20 Features  : " << fixed << setprecision(2) << allAcc * 100.0 << "% accuracy\n";
    cout << "ACO Selected (" << bestCount << ") : " << bestAcc * 100.0 << "% accuracy\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
