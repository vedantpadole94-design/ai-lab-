// Practical No: 56
// Practical Title: Medical Image Segmentation using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO) + Otsu's Between-Class Variance
// Objective: Use ACO to construct optimal pixel-intensity threshold pairs for segmenting a medical PGM image.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }
int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

void createMedicalPGM(const string& path, int rows, int cols) {
    ofstream out(path);
    out << "P2\n" << cols << " " << rows << "\n255\n";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            double dr = r - rows / 2.0, dc = c - cols / 2.0;
            int val = 35;
            if (dr * dr + dc * dc < 64.0) val = 125;
            if ((r - 10) * (r - 10) + (c - 11) * (c - 11) < 12) val = 215;
            val = max(0, min(255, val + randInt(-8, 8)));
            out << val << (c + 1 == cols ? "\n" : " ");
        }
    }
}

vector<vector<int>> readPGM(const string& path, int& rows, int& cols) {
    ifstream in(path);
    string magic; int maxV;
    in >> magic >> cols >> rows >> maxV;
    vector<vector<int>> img(rows, vector<int>(cols, 0));
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) in >> img[r][c];
    return img;
}

void writePGM(const string& path, const vector<vector<int>>& img) {
    int rows = static_cast<int>(img.size()), cols = static_cast<int>(img[0].size());
    ofstream out(path);
    out << "P2\n" << cols << " " << rows << "\n255\n";
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            out << img[r][c] << (c + 1 == cols ? "\n" : " ");
}

double otsuVariance(const vector<double>& hist, int t1, int t2) {
    if (t1 >= t2) return 0.0;
    double meanTotal = 0.0;
    for (int i = 0; i < 256; ++i) meanTotal += i * hist[i];
    int bounds[4] = {0, t1 + 1, t2 + 1, 256};
    double var = 0.0;
    for (int c = 0; c < 3; ++c) {
        double w = 0.0, mu = 0.0;
        for (int i = bounds[c]; i < bounds[c + 1]; ++i) {
            w += hist[i];
            mu += i * hist[i];
        }
        if (w > 1e-9) {
            mu /= w;
            var += w * (mu - meanTotal) * (mu - meanTotal);
        }
    }
    return var;
}

void printAscii(const string& title, const vector<vector<int>>& img) {
    cout << title << "\n";
    const string ramp = " .:-=+*#%@";
    for (const auto& row : img) {
        cout << "  ";
        for (int px : row) cout << ramp[(px * 9) / 255];
        cout << "\n";
    }
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 56\n";
    cout << "MEDICAL IMAGE SEGMENTATION (ACO - OTSU)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization + Otsu Thresholding\n\n";

    string origPath = "../outputs/56_original.pgm";
    string segPath = "../outputs/56_segmented.pgm";
    ofstream testOut(origPath);
    if (!testOut) {
        origPath = "56_original.pgm";
        segPath = "56_segmented.pgm";
    } else {
        testOut.close();
    }

    int rows = 20, cols = 24;
    createMedicalPGM(origPath, rows, cols);
    vector<vector<int>> orig = readPGM(origPath, rows, cols);

    vector<double> hist(256, 0.0);
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) hist[orig[r][c]] += 1.0 / (rows * cols);

    // Candidate threshold levels at step 5: 10, 15, ..., 245 (48 candidates)
    vector<int> candT;
    for (int t = 10; t <= 245; t += 5) candT.push_back(t);
    int k = static_cast<int>(candT.size());

    vector<double> pher1(k, 1.0), pher2(k, 1.0);
    int nAnts = 25, iterations = 35;
    double rho = 0.35;

    int bestT1 = 80, bestT2 = 170;
    double bestVar = -1.0;

    for (int it = 1; it <= iterations; ++it) {
        vector<int> antI1(nAnts), antI2(nAnts);
        vector<double> antVars(nAnts, 0.0);

        for (int a = 0; a < nAnts; ++a) {
            auto pick = [&](const vector<double>& pher, int minIdx) {
                double sumP = 0.0;
                for (int i = minIdx; i < k; ++i) sumP += pher[i];
                double r = randDouble() * sumP, cum = 0.0;
                for (int i = minIdx; i < k; ++i) {
                    cum += pher[i];
                    if (cum >= r) return i;
                }
                return minIdx;
            };
            int i1 = pick(pher1, 0);
            if (i1 >= k - 1) i1 = k - 2;
            int i2 = pick(pher2, i1 + 1);

            antI1[a] = i1;
            antI2[a] = i2;
            antVars[a] = otsuVariance(hist, candT[i1], candT[i2]);
            if (antVars[a] > bestVar) {
                bestVar = antVars[a];
                bestT1 = candT[i1];
                bestT2 = candT[i2];
            }
        }

        for (int i = 0; i < k; ++i) {
            pher1[i] = max(0.1, pher1[i] * (1.0 - rho));
            pher2[i] = max(0.1, pher2[i] * (1.0 - rho));
        }
        for (int a = 0; a < nAnts; ++a) {
            double dep = antVars[a] / 1000.0;
            pher1[antI1[a]] += dep;
            pher2[antI2[a]] += dep;
        }

        if (it == 1 || it % 7 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Thresholds: ("
                 << bestT1 << ", " << bestT2 << ") | Otsu Variance: "
                 << fixed << setprecision(2) << bestVar << "\n";
        }
    }

    vector<vector<int>> seg(rows, vector<int>(cols, 0));
    int cBg = 0, cTis = 0, cLes = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (orig[r][c] <= bestT1) { seg[r][c] = 0; cBg++; }
            else if (orig[r][c] <= bestT2) { seg[r][c] = 128; cTis++; }
            else { seg[r][c] = 255; cLes++; }
        }
    }
    writePGM(segPath, seg);

    cout << "\n";
    printAscii("--- ORIGINAL IMAGE (ASCII Preview) ---", orig);
    cout << "\n";
    printAscii("--- SEGMENTED IMAGE (ACO Thresholds) ---", seg);

    cout << "\n----------------------------------------\n";
    cout << "SEGMENTATION SUMMARY (ACO)\n";
    cout << "----------------------------------------\n";
    cout << "Optimized Thresholds: T1 = " << bestT1 << ", T2 = " << bestT2 << "\n";
    cout << "Otsu Between-Var    : " << fixed << setprecision(2) << bestVar << "\n";
    cout << "Region Pixels       : Bg=" << cBg << ", Tissue=" << cTis << ", Lesion=" << cLes << "\n";
    cout << "PGM Files Saved     : " << origPath << " , " << segPath << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
