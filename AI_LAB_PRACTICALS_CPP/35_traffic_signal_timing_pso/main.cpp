// Practical No: 35
// Practical Title: Traffic Signal Green Duration Optimization using PSO
// Algorithm Used: Particle Swarm Optimization (PSO)
// Objective: Optimize green durations of 4 signals using pBest/gBest and generate a fitness convergence chart.

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

double avgWaitingTime(const vector<double>& greens, const vector<double>& volumes, double cycle = 120.0) {
    double totalWait = 0.0, totalVol = 0.0;
    for (double v : volumes) totalVol += v;
    for (int i = 0; i < 4; ++i) {
        double red = max(10.0, cycle - greens[i]);
        double demandG = (volumes[i] / totalVol) * cycle * 0.85;
        double overflow = max(0.0, demandG - greens[i]) * 2.5;
        double wait = (red * red) / (2.0 * cycle) + overflow;
        totalWait += wait * volumes[i];
    }
    return totalWait / totalVol;
}

void writeSvgChart(const vector<double>& history, const string& path) {
    ofstream out(path);
    if (!out) return;
    int w = 640, h = 320, pad = 45;
    double minV = *min_element(history.begin(), history.end());
    double maxV = *max_element(history.begin(), history.end());
    if (maxV - minV < 1e-6) maxV = minV + 1.0;

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << w << "\" height=\"" << h << "\">\n";
    out << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n";
    out << "<text x=\"320\" y=\"25\" font-size=\"15\" text-anchor=\"middle\" font-family=\"sans-serif\">PSO Traffic Signal Waiting Time Over Iterations</text>\n";
    out << "<line x1=\"" << pad << "\" y1=\"" << (h - pad) << "\" x2=\"" << (w - pad) << "\" y2=\"" << (h - pad) << "\" stroke=\"#333\"/>\n";
    out << "<line x1=\"" << pad << "\" y1=\"" << pad << "\" x2=\"" << pad << "\" y2=\"" << (h - pad) << "\" stroke=\"#333\"/>\n";
    out << "<polyline fill=\"none\" stroke=\"#d95f02\" stroke-width=\"2\" points=\"";

    int n = static_cast<int>(history.size());
    for (int i = 0; i < n; ++i) {
        double x = pad + (static_cast<double>(i) / max(1, n - 1)) * (w - 2 * pad);
        double y = (h - pad) - ((history[i] - minV) / (maxV - minV)) * (h - 2 * pad);
        out << fixed << setprecision(1) << x << "," << y << " ";
    }
    out << "\"/>\n";
    out << "<text x=\"320\" y=\"" << (h - 10) << "\" font-size=\"12\" text-anchor=\"middle\" font-family=\"sans-serif\">Iteration (1 to " << n << ")</text>\n";
    out << "</svg>\n";
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 35\n";
    cout << "TRAFFIC SIGNAL TIMING (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (PSO)\n\n";

    vector<string> names = {"Signal_North", "Signal_East", "Signal_South", "Signal_West"};
    vector<double> volumes = {450, 720, 310, 580};
    double minG = 15.0, maxG = 75.0;
    int dim = 4, nParticles = 25, iterations = 60;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(dim));
    vector<vector<double>> vel(nParticles, vector<double>(dim));
    vector<vector<double>> pBestPos(nParticles, vector<double>(dim));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos(dim);
    double gBestVal = 1e9;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < dim; ++d) {
            pos[i][d] = minG + randDouble() * (maxG - minG);
            vel[i][d] = -5.0 + randDouble() * 10.0;
        }
        pBestPos[i] = pos[i];
        pBestVal[i] = avgWaitingTime(pos[i], volumes);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            gBestPos = pos[i];
        }
    }

    double initialBest = gBestVal;
    vector<double> history;

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < dim; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] = max(minG, min(maxG, pos[i][d] + vel[i][d]));
            }
            double val = avgWaitingTime(pos[i], volumes);
            if (val < pBestVal[i]) {
                pBestVal[i] = val;
                pBestPos[i] = pos[i];
                if (val < gBestVal) {
                    gBestVal = val;
                    gBestPos = pos[i];
                }
            }
        }
        history.push_back(gBestVal);
        if (it == 1 || it % 15 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | gBest Avg Waiting Time: "
                 << fixed << setprecision(2) << gBestVal << " sec\n";
        }
    }

    string svgPath = "../outputs/35_traffic_signal_timing_pso.svg";
    ofstream testOut(svgPath);
    if (!testOut) svgPath = "35_traffic_signal_timing_pso.svg";
    else testOut.close();
    writeSvgChart(history, svgPath);

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED SIGNAL TIMINGS (PSO)\n";
    cout << "----------------------------------------\n";
    for (int d = 0; d < dim; ++d) {
        cout << "  " << left << setw(14) << names[d] << " (Vol " << static_cast<int>(volumes[d])
             << ") -> Green: " << fixed << setprecision(2) << gBestPos[d] << " sec\n";
    }
    cout << "\nInitial Swarm Best : " << fixed << setprecision(2) << initialBest << " sec\n";
    cout << "Final gBest        : " << gBestVal << " sec\n";
    cout << "SVG Chart Saved At : " << svgPath << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
