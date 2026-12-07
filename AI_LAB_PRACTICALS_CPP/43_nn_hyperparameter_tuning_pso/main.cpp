// Practical No: 43
// Practical Title: Neural Network Hyperparameter Optimization using PSO
// Algorithm Used: Particle Swarm Optimization (PSO) + Lightweight C++ MLP
// Objective: Optimize learning rate, hidden neurons, batch size, and hidden layers to maximize validation accuracy.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct HyperParams {
    double lr;
    int layers;
    int neurons;
    int batchSize;
};

void buildRingDataset(vector<vector<double>>& X, vector<int>& y, int n) {
    X.assign(n, vector<double>(2));
    y.assign(n, 0);
    for (int i = 0; i < n; ++i) {
        double x1 = -1.5 + 3.0 * randDouble();
        double x2 = -1.5 + 3.0 * randDouble();
        X[i][0] = x1;
        X[i][1] = x2;
        double r2 = x1 * x1 + x2 * x2;
        y[i] = (r2 > 0.45 && r2 < 1.65) ? 1 : 0;
    }
}

double evaluateMLP(const HyperParams& hp, const vector<vector<double>>& X, const vector<int>& y, int split) {
    vector<int> dims = {2};
    for (int l = 0; l < hp.layers; ++l) dims.push_back(hp.neurons);
    dims.push_back(1);

    int L = static_cast<int>(dims.size()) - 1;
    vector<vector<vector<double>>> W(L);
    vector<vector<double>> B(L);

    unsigned int seed = 101;
    auto detRand = [&]() {
        seed = seed * 1103515245u + 12345u;
        return static_cast<double>((seed >> 16) & 0x7fff) / 32767.0;
    };

    for (int l = 0; l < L; ++l) {
        double scale = sqrt(2.0 / dims[l]);
        W[l].assign(dims[l], vector<double>(dims[l + 1]));
        B[l].assign(dims[l + 1], 0.0);
        for (int i = 0; i < dims[l]; ++i)
            for (int j = 0; j < dims[l + 1]; ++j)
                W[l][i][j] = (detRand() * 2.0 - 1.0) * scale;
    }

    for (int ep = 0; ep < 35; ++ep) {
        for (int start = 0; start < split; start += hp.batchSize) {
            int end = min(split, start + hp.batchSize);
            int bCount = end - start;
            vector<vector<vector<double>>> dW(L);
            vector<vector<double>> dB(L);
            for (int l = 0; l < L; ++l) {
                dW[l].assign(dims[l], vector<double>(dims[l + 1], 0.0));
                dB[l].assign(dims[l + 1], 0.0);
            }
            for (int s = start; s < end; ++s) {
                vector<vector<double>> act(L + 1), zVals(L);
                act[0] = X[s];
                for (int l = 0; l < L; ++l) {
                    zVals[l].assign(dims[l + 1], 0.0);
                    act[l + 1].assign(dims[l + 1], 0.0);
                    for (int j = 0; j < dims[l + 1]; ++j) {
                        double z = B[l][j];
                        for (int i = 0; i < dims[l]; ++i) z += act[l][i] * W[l][i][j];
                        zVals[l][j] = z;
                        act[l + 1][j] = (l < L - 1) ? max(0.0, z) : (1.0 / (1.0 + exp(-max(-20.0, min(20.0, z)))));
                    }
                }
                vector<double> delta = {act[L][0] - static_cast<double>(y[s])};
                for (int l = L - 1; l >= 0; --l) {
                    vector<double> nextDelta(dims[l], 0.0);
                    for (int j = 0; j < dims[l + 1]; ++j) {
                        dB[l][j] += delta[j];
                        for (int i = 0; i < dims[l]; ++i) {
                            dW[l][i][j] += act[l][i] * delta[j];
                            if (l > 0 && zVals[l - 1][i] > 0.0) nextDelta[i] += delta[j] * W[l][i][j];
                        }
                    }
                    delta = nextDelta;
                }
            }
            for (int l = 0; l < L; ++l) {
                for (int j = 0; j < dims[l + 1]; ++j) {
                    B[l][j] -= hp.lr * (dB[l][j] / bCount);
                    for (int i = 0; i < dims[l]; ++i) W[l][i][j] -= hp.lr * (dW[l][i][j] / bCount);
                }
            }
        }
    }

    int correct = 0;
    for (int s = split; s < static_cast<int>(X.size()); ++s) {
        vector<double> a = X[s];
        for (int l = 0; l < L; ++l) {
            vector<double> nxt(dims[l + 1], 0.0);
            for (int j = 0; j < dims[l + 1]; ++j) {
                double z = B[l][j];
                for (int i = 0; i < dims[l]; ++i) z += a[i] * W[l][i][j];
                nxt[j] = (l < L - 1) ? max(0.0, z) : (1.0 / (1.0 + exp(-max(-20.0, min(20.0, z)))));
            }
            a = nxt;
        }
        if (((a[0] >= 0.5) ? 1 : 0) == y[s]) correct++;
    }
    return static_cast<double>(correct) / (static_cast<int>(X.size()) - split);
}

HyperParams decodeParticle(const vector<double>& p) {
    // [lr in 0.005..0.12, layers in 1..3, neurons in 6..20, batch in 8..40]
    double lr = max(0.005, min(0.12, p[0]));
    int layers = max(1, min(3, static_cast<int>(round(p[1]))));
    int neurons = max(6, min(20, static_cast<int>(round(p[2]))));
    int batch = max(8, min(40, static_cast<int>(round(p[3]))));
    return {lr, layers, neurons, batch};
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 43\n";
    cout << "NN HYPERPARAMETER TUNING (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization + Lightweight C++ MLP\n\n";

    vector<vector<double>> X;
    vector<int> y;
    buildRingDataset(X, y, 180);
    int split = 120;

    HyperParams baseline = {0.01, 1, 6, 40};
    double baseAcc = evaluateMLP(baseline, X, y, split);
    cout << "Baseline HP : LR=" << baseline.lr << ", Layers=" << baseline.layers
         << ", Neurons=" << baseline.neurons << ", Batch=" << baseline.batchSize << "\n";
    cout << "Baseline Val Accuracy: " << fixed << setprecision(2) << baseAcc * 100.0 << "%\n\n";

    double lo[4] = {0.005, 1.0, 6.0, 8.0};
    double hi[4] = {0.12, 3.0, 20.0, 40.0};
    int nParticles = 10, iterations = 8;
    double w = 0.6, c1 = 1.4, c2 = 1.4;

    vector<vector<double>> pos(nParticles, vector<double>(4));
    vector<vector<double>> vel(nParticles, vector<double>(4));
    vector<vector<double>> pBestPos(nParticles, vector<double>(4));
    vector<double> pBestAcc(nParticles);

    vector<double> gBestPos(4);
    double gBestAcc = -1.0;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < 4; ++d) {
            pos[i][d] = lo[d] + randDouble() * (hi[d] - lo[d]);
            vel[i][d] = (randDouble() - 0.5) * (hi[d] - lo[d]) * 0.2;
        }
        pBestPos[i] = pos[i];
        pBestAcc[i] = evaluateMLP(decodeParticle(pos[i]), X, y, split);
        if (pBestAcc[i] > gBestAcc) {
            gBestAcc = pBestAcc[i];
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < 4; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] = max(lo[d], min(hi[d], pos[i][d] + vel[i][d]));
            }
            double acc = evaluateMLP(decodeParticle(pos[i]), X, y, split);
            if (acc > pBestAcc[i]) {
                pBestAcc[i] = acc;
                pBestPos[i] = pos[i];
                if (acc > gBestAcc) {
                    gBestAcc = acc;
                    gBestPos = pos[i];
                }
            }
        }
        HyperParams cur = decodeParticle(gBestPos);
        cout << "Iteration " << it << " | gBest Val Acc: " << fixed << setprecision(2) << gBestAcc * 100.0
             << "% (LR=" << setprecision(3) << cur.lr << ", Layers=" << cur.layers
             << ", Neurons=" << cur.neurons << ", Batch=" << cur.batchSize << ")\n";
    }

    HyperParams opt = decodeParticle(gBestPos);
    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED HYPERPARAMETERS (PSO)\n";
    cout << "----------------------------------------\n";
    cout << "Learning Rate      : " << fixed << setprecision(4) << opt.lr << "\n";
    cout << "Hidden Layers      : " << opt.layers << "\n";
    cout << "Hidden Neurons     : " << opt.neurons << "\n";
    cout << "Batch Size         : " << opt.batchSize << "\n";
    cout << "Baseline Accuracy  : " << setprecision(2) << baseAcc * 100.0 << "%\n";
    cout << "Optimized Accuracy : " << gBestAcc * 100.0 << "%\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
