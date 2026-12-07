// Practical No: 47
// Practical Title: Optimal Delivery Route (TSP) using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Find the shortest round-trip delivery route across warehouse + 10 customers and plot convergence.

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

struct Point { double x, y; };

void writeSvgChart(const vector<double>& history, const string& path) {
    ofstream out(path);
    if (!out) return;
    int w = 640, h = 320, pad = 45;
    double minV = *min_element(history.begin(), history.end());
    double maxV = *max_element(history.begin(), history.end());
    if (maxV - minV < 1e-6) maxV = minV + 1.0;

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << w << "\" height=\"" << h << "\">\n";
    out << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n";
    out << "<text x=\"320\" y=\"25\" font-size=\"15\" text-anchor=\"middle\" font-family=\"sans-serif\">ACO Delivery Route Distance Over Iterations</text>\n";
    out << "<line x1=\"" << pad << "\" y1=\"" << (h - pad) << "\" x2=\"" << (w - pad) << "\" y2=\"" << (h - pad) << "\" stroke=\"#333\"/>\n";
    out << "<line x1=\"" << pad << "\" y1=\"" << pad << "\" x2=\"" << pad << "\" y2=\"" << (h - pad) << "\" stroke=\"#333\"/>\n";
    out << "<polyline fill=\"none\" stroke=\"#2ca02c\" stroke-width=\"2\" points=\"";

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
    cout << "PRACTICAL 47\n";
    cout << "DELIVERY ROUTE OPTIMIZATION (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization (ACO)\n\n";

    // Node 0 = Warehouse, Nodes 1..10 = Customers
    vector<Point> pts = {
        {0, 0}, {12, 5}, {20, 18}, {8, 22}, {35, 10}, {40, 28},
        {25, 35}, {15, 42}, {5, 30}, {32, 40}, {18, 8}
    };
    int n = static_cast<int>(pts.size());
    vector<vector<double>> dist(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double dx = pts[j].x - pts[i].x, dy = pts[j].y - pts[i].y;
            dist[i][j] = sqrt(dx * dx + dy * dy);
        }
    }

    int nAnts = 20, iterations = 60;
    double alpha = 1.0, beta = 2.5, rho = 0.4, Q = 100.0;
    vector<vector<double>> pher(n, vector<double>(n, 1.0));

    vector<int> bestTour;
    double bestDist = 1e12;
    vector<double> history;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<int>> antTours(nAnts);
        vector<double> antDists(nAnts, 0.0);

        for (int a = 0; a < nAnts; ++a) {
            vector<bool> vis(n, false);
            int curr = 0; // Start at Warehouse
            antTours[a].push_back(curr);
            vis[curr] = true;

            for (int step = 1; step < n; ++step) {
                vector<double> probs(n, 0.0);
                double sumProb = 0.0;
                for (int nxt = 0; nxt < n; ++nxt) {
                    if (!vis[nxt]) {
                        double tau = pow(pher[curr][nxt], alpha);
                        double eta = pow(1.0 / max(1e-6, dist[curr][nxt]), beta);
                        probs[nxt] = tau * eta;
                        sumProb += probs[nxt];
                    }
                }
                double r = randDouble() * sumProb, cum = 0.0;
                int chosen = -1;
                for (int nxt = 0; nxt < n; ++nxt) {
                    if (!vis[nxt]) {
                        cum += probs[nxt];
                        if (cum >= r) { chosen = nxt; break; }
                    }
                }
                if (chosen == -1) {
                    for (int nxt = 0; nxt < n; ++nxt) if (!vis[nxt]) { chosen = nxt; break; }
                }
                antDists[a] += dist[curr][chosen];
                antTours[a].push_back(chosen);
                vis[chosen] = true;
                curr = chosen;
            }
            antDists[a] += dist[curr][0]; // Return to Warehouse
            antTours[a].push_back(0);

            if (antDists[a] < bestDist) {
                bestDist = antDists[a];
                bestTour = antTours[a];
            }
        }

        // Evaporation
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) pher[i][j] *= (1.0 - rho);

        // Deposition
        for (int a = 0; a < nAnts; ++a) {
            double deposit = Q / antDists[a];
            for (int k = 0; k + 1 < static_cast<int>(antTours[a].size()); ++k) {
                int u = antTours[a][k], v = antTours[a][k + 1];
                pher[u][v] += deposit;
                pher[v][u] += deposit;
            }
        }

        history.push_back(bestDist);
        if (it == 1 || it % 15 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Route Distance: "
                 << fixed << setprecision(2) << bestDist << "\n";
        }
    }

    string svgPath = "../outputs/47_delivery_route_aco.svg";
    ofstream testOut(svgPath);
    if (!testOut) svgPath = "47_delivery_route_aco.svg";
    else testOut.close();
    writeSvgChart(history, svgPath);

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED DELIVERY ROUTE (ACO)\n";
    cout << "----------------------------------------\n";
    cout << "Route: ";
    for (int i = 0; i < static_cast<int>(bestTour.size()); ++i) {
        if (i > 0) cout << " -> ";
        if (bestTour[i] == 0) cout << "Warehouse";
        else cout << "C" << bestTour[i];
    }
    cout << "\nMinimum Total Distance: " << fixed << setprecision(2) << bestDist << " units\n";
    cout << "SVG Chart Saved At    : " << svgPath << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
