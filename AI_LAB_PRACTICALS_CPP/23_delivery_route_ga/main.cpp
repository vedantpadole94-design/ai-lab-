// Practical No: 23
// Practical Title: Optimal Delivery Route (TSP) using Genetic Algorithm
// Algorithm Used: Genetic Algorithm (Order Crossover OX1 + Swap Mutation)
// Objective: Minimize total travel distance for visiting 10 customer locations from a central warehouse and returning.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Point {
    double x;
    double y;
};

double randDouble() {
    return static_cast<double>(rand()) / RAND_MAX;
}

int randInt(int lo, int hi) {
    return lo + rand() % (hi - lo + 1);
}

double calcDist(const Point& a, const Point& b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return sqrt(dx * dx + dy * dy);
}

double routeDistance(const vector<int>& route, const Point& warehouse, const vector<Point>& customers) {
    double total = calcDist(warehouse, customers[route[0]]);
    for (int i = 0; i + 1 < static_cast<int>(route.size()); ++i) {
        total += calcDist(customers[route[i]], customers[route[i + 1]]);
    }
    total += calcDist(customers[route.back()], warehouse);
    return total;
}

vector<int> orderCrossover(const vector<int>& p1, const vector<int>& p2) {
    int n = static_cast<int>(p1.size());
    int a = randInt(0, n - 1);
    int b = randInt(0, n - 1);
    if (a > b) swap(a, b);

    vector<int> child(n, -1);
    vector<bool> used(n, false);
    for (int i = a; i <= b; ++i) {
        child[i] = p1[i];
        used[p1[i]] = true;
    }

    int idx = 0;
    for (int i = 0; i < n; ++i) {
        if (!used[p2[i]]) {
            while (child[idx] != -1) idx++;
            child[idx] = p2[i];
        }
    }
    return child;
}

void swapMutation(vector<int>& route, double rate) {
    if (randDouble() < rate) {
        int n = static_cast<int>(route.size());
        int i = randInt(0, n - 1);
        int j = randInt(0, n - 1);
        swap(route[i], route[j]);
    }
}

int tournamentSelect(const vector<double>& fitnesses, int k = 3) {
    int best = randInt(0, static_cast<int>(fitnesses.size()) - 1);
    for (int i = 1; i < k; ++i) {
        int cand = randInt(0, static_cast<int>(fitnesses.size()) - 1);
        if (fitnesses[cand] > fitnesses[best]) best = cand;
    }
    return best;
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
    out << "<text x=\"320\" y=\"25\" font-size=\"15\" text-anchor=\"middle\" font-family=\"sans-serif\">GA Delivery Route Distance Over Generations</text>\n";
    out << "<line x1=\"" << pad << "\" y1=\"" << (h - pad) << "\" x2=\"" << (w - pad) << "\" y2=\"" << (h - pad) << "\" stroke=\"#333\"/>\n";
    out << "<line x1=\"" << pad << "\" y1=\"" << pad << "\" x2=\"" << pad << "\" y2=\"" << (h - pad) << "\" stroke=\"#333\"/>\n";
    out << "<polyline fill=\"none\" stroke=\"#1f77b4\" stroke-width=\"2\" points=\"";

    int n = static_cast<int>(history.size());
    for (int i = 0; i < n; ++i) {
        double x = pad + (static_cast<double>(i) / max(1, n - 1)) * (w - 2 * pad);
        double y = (h - pad) - ((history[i] - minV) / (maxV - minV)) * (h - 2 * pad);
        out << fixed << setprecision(1) << x << "," << y << " ";
    }
    out << "\"/>\n";
    out << "<text x=\"320\" y=\"" << (h - 10) << "\" font-size=\"12\" text-anchor=\"middle\" font-family=\"sans-serif\">Generation (1 to " << n << ")</text>\n";
    out << "</svg>\n";
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 23\n";
    cout << "DELIVERY ROUTE OPTIMIZATION (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Genetic Algorithm (OX1 Crossover + Swap Mutation)\n\n";

    Point warehouse = {0, 0};
    vector<Point> customers = {
        {12, 5}, {20, 18}, {8, 22}, {35, 10}, {40, 28},
        {25, 35}, {15, 42}, {5, 30}, {32, 40}, {18, 8}
    };
    int n = static_cast<int>(customers.size());
    int popSize = 60;
    int generations = 120;

    vector<vector<int>> population(popSize, vector<int>(n));
    for (int i = 0; i < popSize; ++i) {
        for (int j = 0; j < n; ++j) population[i][j] = j;
        for (int j = n - 1; j > 0; --j) {
            int k = randInt(0, j);
            swap(population[i][j], population[i][k]);
        }
    }

    vector<int> bestRoute;
    double bestDist = numeric_limits<double>::infinity();
    vector<double> distHistory;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<double> dists(popSize), fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            dists[i] = routeDistance(population[i], warehouse, customers);
            fits[i] = 1.0 / dists[i];
            if (dists[i] < bestDist) {
                bestDist = dists[i];
                bestRoute = population[i];
            }
        }
        distHistory.push_back(bestDist);

        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Generation " << setw(3) << gen << " | Best Distance: "
                 << fixed << setprecision(2) << bestDist
                 << " | Fitness: " << setprecision(5) << (1.0 / bestDist) << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(bestRoute); // Elitism
        while (static_cast<int>(nextPop.size()) < popSize) {
            int p1 = tournamentSelect(fits);
            int p2 = tournamentSelect(fits);
            vector<int> child = orderCrossover(population[p1], population[p2]);
            swapMutation(child, 0.2);
            nextPop.push_back(child);
        }
        population = nextPop;
    }

    string svgPath = "../outputs/23_delivery_route_ga.svg";
    ofstream testOut(svgPath);
    if (!testOut) svgPath = "23_delivery_route_ga.svg";
    else testOut.close();
    writeSvgChart(distHistory, svgPath);

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED DELIVERY ROUTE\n";
    cout << "----------------------------------------\n";
    cout << "Route: Warehouse";
    for (int c : bestRoute) cout << " -> C" << (c + 1);
    cout << " -> Warehouse\n";
    cout << "Minimum Distance Found: " << fixed << setprecision(2) << bestDist << " units\n";
    cout << "SVG Chart Saved At    : " << svgPath << "\n";
    cout << "Note: GA returns the best solution found during search (does not guarantee global optimum).\n";

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
