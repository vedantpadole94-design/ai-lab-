// Practical No: 38
// Practical Title: Wireless Sensor Network (WSN) Placement using PSO
// Algorithm Used: Particle Swarm Optimization (PSO)
// Objective: Optimize coordinates of sensor nodes with fixed sensing radius to maximize area coverage percentage.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

double calcCoverage(const vector<double>& pos, int nSensors, double radius,
                    const vector<pair<double, double>>& grid) {
    int covered = 0;
    for (const auto& pt : grid) {
        bool hit = false;
        for (int s = 0; s < nSensors; ++s) {
            double dx = pt.first - pos[2 * s];
            double dy = pt.second - pos[2 * s + 1];
            if (sqrt(dx * dx + dy * dy) <= radius) {
                hit = true;
                break;
            }
        }
        if (hit) covered++;
    }
    return (100.0 * covered) / static_cast<double>(grid.size());
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 38\n";
    cout << "WSN SENSOR PLACEMENT (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (PSO)\n\n";

    double area = 100.0, radius = 25.0;
    int nSensors = 8, dim = nSensors * 2;

    vector<pair<double, double>> grid;
    for (int i = 0; i <= 24; ++i) {
        for (int j = 0; j <= 24; ++j) {
            grid.push_back({i * (area / 24.0), j * (area / 24.0)});
        }
    }

    int nParticles = 30, iterations = 80;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(dim));
    vector<vector<double>> vel(nParticles, vector<double>(dim));
    vector<vector<double>> pBestPos(nParticles, vector<double>(dim));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos(dim);
    double gBestVal = -1.0;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < dim; ++d) {
            pos[i][d] = randDouble() * area;
            vel[i][d] = -5.0 + randDouble() * 10.0;
        }
        pBestPos[i] = pos[i];
        pBestVal[i] = calcCoverage(pos[i], nSensors, radius, grid);
        if (pBestVal[i] > gBestVal) {
            gBestVal = pBestVal[i];
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < dim; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] = max(0.0, min(area, pos[i][d] + vel[i][d]));
            }
            double cov = calcCoverage(pos[i], nSensors, radius, grid);
            if (cov > pBestVal[i]) {
                pBestVal[i] = cov;
                pBestPos[i] = pos[i];
                if (cov > gBestVal) {
                    gBestVal = cov;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 20 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Coverage: "
                 << fixed << setprecision(2) << gBestVal << "%\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED SENSOR POSITIONS\n";
    cout << "----------------------------------------\n";
    for (int s = 0; s < nSensors; ++s) {
        cout << "  Sensor " << (s + 1) << ": (x = " << fixed << setprecision(2)
             << gBestPos[2 * s] << ", y = " << gBestPos[2 * s + 1] << ")\n";
    }
    cout << "\nMaximum Area Coverage: " << fixed << setprecision(2) << gBestVal << "%\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
