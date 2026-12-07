// Practical No: 46
// Practical Title: Medical Image Segmentation using PSO (Otsu Thresholding)
// Algorithm Used: Particle Swarm Optimization (PSO) + Otsu's Between-Class Variance
// Objective: Generate/read a PGM grayscale medical image, find optimal thresholds via PSO, segment it, and compare results.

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

void createSampleMedicalPGM(const string& path, int rows, int cols) {
    ofstream out(path);
    out << "P2\n" << cols << " " << rows << "\n255\n";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            double dr = r - rows / 2.0, dc = c - cols / 2.0;
            double dist = dr * dr + dc * dc;
            int val = 35; // Background
            if (dist < 64.0) val = 125; // Tissue organ region
            if ((r - 10) * (r - 10) + (c - 11) * (c - 11) < 12) val = 215; // Bright lesion
            val = max(0, min(255, val + randInt(-8, 8)));
            out << val << (c + 1 == cols ? "\n" : " ");
        }
    }
}

vector<vector<int>> readPGM(const string& path, int& rows, int& cols) {
    ifstream in(path);
    string magic;
    int maxVal;
    in >> magic >> cols >> rows >> maxVal;
    vector<vector<int>> img(rows, vector<int>(cols, 0));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) in >> img[r][c];
    }
    return img;
}

void writePGM(const string& path, const vector<vector<int>>& img) {
    int rows = static_cast<int>(img.size());
    int cols = static_cast<int>(img[0].size());
    ofstream out(path);
    out << "P2\n" << cols << " " << rows << "\n255\n";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            out << img[r][c] << (c + 1 == cols ? "\n" : " ");
        }
    }
}

double otsuVariance(const vector<double>& hist, int t1, int t2) {
    if (t1 >= t2) return 0.0;
    double meanTotal = 0.0;
    for (int i = 0; i < 256; ++i) meanTotal += i * hist[i];

    int bounds[4] = {0, t1 + 1, t2 + 1, 256};
    double betweenVar = 0.0;
    for (int c = 0; c < 3; ++c) {
        double w = 0.0, mu = 0.0;
        for (int i = bounds[c]; i < bounds[c + 1]; ++i) {
            w += hist[i];
            mu += i * hist[i];
        }
        if (w > 1e-9) {
            mu /= w;
            betweenVar += w * (mu - meanTotal) * (mu - meanTotal);
        }
    }
    return betweenVar;
}

void printAsciiPreview(const string& title, const vector<vector<int>>& img) {
    cout << title << "\n";
    const string ramp = " .:-=+*#%@";
    for (int r = 0; r < static_cast<int>(img.size()); ++r) {
        cout << "  ";
        for (int c = 0; c < static_cast<int>(img[0].size()); ++c) {
            int idx = (img[r][c] * 9) / 255;
            cout << ramp[idx];
        }
        cout << "\n";
    }
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 46\n";
    cout << "MEDICAL IMAGE SEGMENTATION (PSO - OTSU)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: PSO + Multi-Level Otsu Thresholding (PGM Format)\n\n";

    string origPath = "../outputs/46_original.pgm";
    string segPath = "../outputs/46_segmented.pgm";
    ofstream testOut(origPath);
    if (!testOut) {
        origPath = "46_original.pgm";
        segPath = "46_segmented.pgm";
    } else {
        testOut.close();
    }

    int rows = 20, cols = 24;
    createSampleMedicalPGM(origPath, rows, cols);
    vector<vector<int>> orig = readPGM(origPath, rows, cols);

    vector<double> hist(256, 0.0);
    double totalPixels = rows * cols;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) hist[orig[r][c]] += 1.0 / totalPixels;
    }

    int nParticles = 25, iterations = 50;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(2));
    vector<vector<double>> vel(nParticles, vector<double>(2));
    vector<vector<double>> pBestPos(nParticles, vector<double>(2));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos = {80.0, 170.0};
    double gBestVal = -1.0;

    for (int i = 0; i < nParticles; ++i) {
        double a = 10 + randDouble() * 230;
        double b = 10 + randDouble() * 230;
        pos[i][0] = min(a, b);
        pos[i][1] = max(a, b);
        vel[i][0] = -10.0 + randDouble() * 20.0;
        vel[i][1] = -10.0 + randDouble() * 20.0;
        pBestPos[i] = pos[i];
        pBestVal[i] = otsuVariance(hist, static_cast<int>(round(pos[i][0])), static_cast<int>(round(pos[i][1])));
        if (pBestVal[i] > gBestVal) {
            gBestVal = pBestVal[i];
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < 2; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] = max(1.0, min(254.0, pos[i][d] + vel[i][d]));
            }
            if (pos[i][0] > pos[i][1]) swap(pos[i][0], pos[i][1]);

            double var = otsuVariance(hist, static_cast<int>(round(pos[i][0])), static_cast<int>(round(pos[i][1])));
            if (var > pBestVal[i]) {
                pBestVal[i] = var;
                pBestPos[i] = pos[i];
                if (var > gBestVal) {
                    gBestVal = var;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Thresholds: ("
                 << static_cast<int>(round(gBestPos[0])) << ", "
                 << static_cast<int>(round(gBestPos[1])) << ") | Otsu Variance: "
                 << fixed << setprecision(2) << gBestVal << "\n";
        }
    }

    int t1 = static_cast<int>(round(gBestPos[0]));
    int t2 = static_cast<int>(round(gBestPos[1]));

    vector<vector<int>> segmented(rows, vector<int>(cols, 0));
    int countBg = 0, countTissue = 0, countLesion = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (orig[r][c] <= t1) { segmented[r][c] = 0; countBg++; }
            else if (orig[r][c] <= t2) { segmented[r][c] = 128; countTissue++; }
            else { segmented[r][c] = 255; countLesion++; }
        }
    }
    writePGM(segPath, segmented);

    cout << "\n";
    printAsciiPreview("--- ORIGINAL IMAGE (ASCII Intensity Preview) ---", orig);
    cout << "\n";
    printAsciiPreview("--- SEGMENTED IMAGE (3 Regions: Bg/Tissue/Lesion) ---", segmented);

    cout << "\n----------------------------------------\n";
    cout << "SEGMENTATION SUMMARY\n";
    cout << "----------------------------------------\n";
    cout << "Optimal Thresholds : T1 = " << t1 << ", T2 = " << t2 << "\n";
    cout << "Otsu Between-Var   : " << fixed << setprecision(2) << gBestVal << "\n";
    cout << "Region Pixel Counts: Background=" << countBg << ", Tissue=" << countTissue << ", Lesion=" << countLesion << "\n";
    cout << "PGM Files Saved    : " << origPath << " , " << segPath << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
