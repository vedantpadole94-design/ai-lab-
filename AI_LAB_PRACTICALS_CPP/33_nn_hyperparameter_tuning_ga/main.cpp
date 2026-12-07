// Practical No: 33
// Practical Title: Neural Network Hyperparameter Optimization using Genetic Algorithm
// Algorithm Used: Genetic Algorithm + Lightweight Multi-Layer Perceptron (C++)
// Objective: Optimize learning rate, hidden layers, neurons, and batch size to maximize validation accuracy.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

struct HyperParams {
    double lr;
    int layers;
    int neurons;
    int batchSize;
};

// Reproducible 2D concentric-ring dataset generated in C++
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

// Train a small feed-forward MLP (ReLU hidden layers, Sigmoid output) on the sample dataset
double evaluateMLP(const HyperParams& hp, const vector<vector<double>>& X, const vector<int>& y, int split) {
    // Deterministic weight initialization per evaluation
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
        for (int i = 0; i < dims[l]; ++i) {
            for (int j = 0; j < dims[l + 1]; ++j) {
                W[l][i][j] = (detRand() * 2.0 - 1.0) * scale;
            }
        }
    }

    int epochs = 35;
    for (int ep = 0; ep < epochs; ++ep) {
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
                vector<vector<double>> act(L + 1);
                vector<vector<double>> zVals(L);
                act[0] = X[s];

                for (int l = 0; l < L; ++l) {
                    zVals[l].assign(dims[l + 1], 0.0);
                    act[l + 1].assign(dims[l + 1], 0.0);
                    for (int j = 0; j < dims[l + 1]; ++j) {
                        double z = B[l][j];
                        for (int i = 0; i < dims[l]; ++i) z += act[l][i] * W[l][i][j];
                        zVals[l][j] = z;
                        if (l < L - 1) act[l + 1][j] = max(0.0, z);
                        else act[l + 1][j] = 1.0 / (1.0 + exp(-max(-20.0, min(20.0, z))));
                    }
                }

                vector<double> delta = {act[L][0] - static_cast<double>(y[s])};
                for (int l = L - 1; l >= 0; --l) {
                    vector<double> nextDelta(dims[l], 0.0);
                    for (int j = 0; j < dims[l + 1]; ++j) {
                        dB[l][j] += delta[j];
                        for (int i = 0; i < dims[l]; ++i) {
                            dW[l][i][j] += act[l][i] * delta[j];
                            if (l > 0 && zVals[l - 1][i] > 0.0) {
                                nextDelta[i] += delta[j] * W[l][i][j];
                            }
                        }
                    }
                    delta = nextDelta;
                }
            }

            for (int l = 0; l < L; ++l) {
                for (int j = 0; j < dims[l + 1]; ++j) {
                    B[l][j] -= hp.lr * (dB[l][j] / bCount);
                    for (int i = 0; i < dims[l]; ++i) {
                        W[l][i][j] -= hp.lr * (dW[l][i][j] / bCount);
                    }
                }
            }
        }
    }

    int correct = 0;
    int valCount = static_cast<int>(X.size()) - split;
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
        int pred = (a[0] >= 0.5) ? 1 : 0;
        if (pred == y[s]) correct++;
    }
    return static_cast<double>(correct) / valCount;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 33\n";
    cout << "NN HYPERPARAMETER TUNING (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm + Lightweight C++ MLP\n\n";

    vector<vector<double>> X;
    vector<int> y;
    buildRingDataset(X, y, 180);
    int split = 120;

    vector<double> lrChoices = {0.01, 0.03, 0.05, 0.1};
    vector<int> layerChoices = {1, 2, 3};
    vector<int> neuronChoices = {6, 10, 14, 18};
    vector<int> batchChoices = {12, 24, 40};

    HyperParams baseline = {0.01, 1, 6, 40};
    double baseAcc = evaluateMLP(baseline, X, y, split);
    cout << "Baseline HP : LR=" << baseline.lr << ", Layers=" << baseline.layers
         << ", Neurons=" << baseline.neurons << ", Batch=" << baseline.batchSize << "\n";
    cout << "Baseline Val Accuracy: " << fixed << setprecision(2) << baseAcc * 100.0 << "%\n\n";

    int popSize = 10, generations = 8;
    vector<HyperParams> pop(popSize);
    for (int i = 0; i < popSize; ++i) {
        pop[i] = {
            lrChoices[randInt(0, 3)],
            layerChoices[randInt(0, 2)],
            neuronChoices[randInt(0, 3)],
            batchChoices[randInt(0, 2)]
        };
    }

    HyperParams bestHP = baseline;
    double bestAcc = -1.0;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> accs(popSize);
        for (int i = 0; i < popSize; ++i) {
            accs[i] = evaluateMLP(pop[i], X, y, split);
            if (accs[i] > bestAcc) {
                bestAcc = accs[i];
                bestHP = pop[i];
            }
        }
        cout << "Generation " << gen << " | Best Val Acc: " << fixed << setprecision(2) << bestAcc * 100.0
             << "% (LR=" << bestHP.lr << ", Layers=" << bestHP.layers
             << ", Neurons=" << bestHP.neurons << ", Batch=" << bestHP.batchSize << ")\n";

        vector<HyperParams> nextPop = {bestHP};
        while (static_cast<int>(nextPop.size()) < popSize) {
            auto select = [&]() {
                int b = randInt(0, popSize - 1);
                for (int k = 1; k < 3; ++k) {
                    int c = randInt(0, popSize - 1);
                    if (accs[c] > accs[b]) b = c;
                }
                return b;
            };
            HyperParams p1 = pop[select()], p2 = pop[select()];
            HyperParams child = {
                randDouble() < 0.5 ? p1.lr : p2.lr,
                randDouble() < 0.5 ? p1.layers : p2.layers,
                randDouble() < 0.5 ? p1.neurons : p2.neurons,
                randDouble() < 0.5 ? p1.batchSize : p2.batchSize
            };
            if (randDouble() < 0.35) {
                int g = randInt(0, 3);
                if (g == 0) child.lr = lrChoices[randInt(0, 3)];
                if (g == 1) child.layers = layerChoices[randInt(0, 2)];
                if (g == 2) child.neurons = neuronChoices[randInt(0, 3)];
                if (g == 3) child.batchSize = batchChoices[randInt(0, 2)];
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED HYPERPARAMETERS\n";
    cout << "----------------------------------------\n";
    cout << "Learning Rate     : " << bestHP.lr << "\n";
    cout << "Hidden Layers     : " << bestHP.layers << "\n";
    cout << "Neurons per Layer : " << bestHP.neurons << "\n";
    cout << "Batch Size        : " << bestHP.batchSize << "\n";
    cout << "Baseline Accuracy : " << fixed << setprecision(2) << baseAcc * 100.0 << "%\n";
    cout << "Optimized Accuracy: " << bestAcc * 100.0 << "%\n";
    cout << "Note: Trained on an internal 180-sample 2D ring dataset; GA finds best combination seen.\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
