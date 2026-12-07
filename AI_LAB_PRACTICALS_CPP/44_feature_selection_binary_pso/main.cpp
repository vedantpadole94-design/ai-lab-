// Practical No: 44
// Practical Title: Feature Selection using Binary PSO
// Algorithm Used: Binary Particle Swarm Optimization (Sigmoid Transfer Function) + Gaussian Naive Bayes
// Objective: Identify the most informative subset of 20 features maximizing accuracy while reducing feature count.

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
    cout << "PRACTICAL 44\n";
    cout << "FEATURE SELECTION (BINARY PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Binary PSO (Sigmoid Transfer Function)\n\n";

    int nSamples = 200, nFeatures = 20, split = 140;
    vector<vector<double>> X;
    vector<int> y;
    buildDataset(X, y, nSamples, nFeatures);

    vector<int> allMask(nFeatures, 1);
    double allAcc = gaussianNBAccuracy(X, y, split, allMask);
    cout << "Baseline (All 20 Features) Test Accuracy: " << fixed << setprecision(2) << allAcc * 100.0 << "%\n\n";

    int nParticles = 30, iterations = 50;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<int>> pos(nParticles, vector<int>(nFeatures));
    vector<vector<double>> vel(nParticles, vector<double>(nFeatures));
    vector<vector<int>> pBestPos(nParticles, vector<int>(nFeatures));
    vector<double> pBestFit(nParticles);

    vector<int> gBestPos(nFeatures, 1);
    double gBestFit = -1e9, gBestAcc = 0.0;
    int gBestCount = 20;

    auto evalFit = [&](const vector<int>& mask, double& accOut, int& cntOut) {
        cntOut = 0;
        for (int b : mask) cntOut += b;
        if (cntOut == 0) { accOut = 0.0; return -1.0; }
        accOut = gaussianNBAccuracy(X, y, split, mask);
        return accOut - 0.006 * cntOut;
    };

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < nFeatures; ++d) {
            pos[i][d] = randInt(0, 1);
            vel[i][d] = -2.0 + randDouble() * 4.0;
        }
        pBestPos[i] = pos[i];
        double acc; int cnt;
        pBestFit[i] = evalFit(pos[i], acc, cnt);
        if (pBestFit[i] > gBestFit) {
            gBestFit = pBestFit[i];
            gBestPos = pos[i];
            gBestAcc = acc;
            gBestCount = cnt;
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            int sum = 0;
            for (int d = 0; d < nFeatures; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                vel[i][d] = max(-4.0, min(4.0, vel[i][d]));
                double sigmoid = 1.0 / (1.0 + exp(-vel[i][d]));
                pos[i][d] = (randDouble() < sigmoid) ? 1 : 0;
                sum += pos[i][d];
            }
            if (sum == 0) pos[i][randInt(0, nFeatures - 1)] = 1;

            double acc; int cnt;
            double fit = evalFit(pos[i], acc, cnt);
            if (fit > pBestFit[i]) {
                pBestFit[i] = fit;
                pBestPos[i] = pos[i];
                if (fit > gBestFit) {
                    gBestFit = fit;
                    gBestPos = pos[i];
                    gBestAcc = acc;
                    gBestCount = cnt;
                }
            }
        }
        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | gBest Acc: " << fixed << setprecision(2)
                 << gBestAcc * 100.0 << "% | Features: " << gBestCount << "/20\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "BINARY PSO FEATURE SELECTION RESULT\n";
    cout << "----------------------------------------\n";
    cout << "Binary Vector    : ";
    for (int b : gBestPos) cout << b;
    cout << "\nSelected Features: [";
    bool first = true;
    for (int f = 0; f < nFeatures; ++f) {
        if (gBestPos[f]) { if (!first) cout << ", "; cout << f; first = false; }
    }
    cout << "]\nAll 20 Features  : " << fixed << setprecision(2) << allAcc * 100.0 << "% accuracy\n";
    cout << "BPSO Selected (" << gBestCount << "): " << gBestAcc * 100.0 << "% accuracy\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
