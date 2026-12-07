// Practical No: 45
// Practical Title: Computer Network Routing Optimization using PSO
// Algorithm Used: Particle Swarm Optimization (Priority-Based Path Encoding)
// Objective: Find an efficient valid connected path from source router to destination router minimizing cost and delay.

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct Link {
    int to;
    double cost;
    double delay;
    double weight() const { return cost + delay; }
};

struct PathEval {
    double obj;
    double totalCost;
    double totalDelay;
    vector<int> path;
    bool valid;
};

// Decode continuous router priorities [0..1] into a valid loop-free connected path R1 -> R10
bool dfsGuidedPath(int curr, int goal, const vector<vector<Link>>& net,
                   const vector<double>& priorities, vector<bool>& vis,
                   vector<int>& path, double& sumCost, double& sumDelay) {
    path.push_back(curr);
    vis[curr] = true;
    if (curr == goal) return true;

    vector<Link> nbrs = net[curr];
    sort(nbrs.begin(), nbrs.end(), [&](const Link& a, const Link& b) {
        return priorities[a.to] < priorities[b.to];
    });

    for (const Link& l : nbrs) {
        if (!vis[l.to]) {
            sumCost += l.cost;
            sumDelay += l.delay;
            if (dfsGuidedPath(l.to, goal, net, priorities, vis, path, sumCost, sumDelay)) {
                return true;
            }
            sumCost -= l.cost;
            sumDelay -= l.delay;
        }
    }
    path.pop_back();
    vis[curr] = false;
    return false;
}

PathEval evalPath(const vector<double>& pos, const vector<vector<Link>>& net, int src, int dst) {
    PathEval res;
    res.totalCost = 0.0;
    res.totalDelay = 0.0;
    vector<bool> vis(net.size(), false);
    res.valid = dfsGuidedPath(src, dst, net, pos, vis, res.path, res.totalCost, res.totalDelay);
    res.obj = res.valid ? (res.totalCost + res.totalDelay) : 1e9;
    return res;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 45\n";
    cout << "COMPUTER NETWORK ROUTING (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (Priority-Guided Path)\n\n";

    // 10 routers (R1..R10) with link (cost, delay)
    vector<vector<Link>> net = {
        {{1, 4, 2}, {2, 2, 3}, {3, 7, 1}},             // R1 (0)
        {{0, 4, 2}, {4, 5, 2}, {5, 8, 4}},             // R2 (1)
        {{0, 2, 3}, {3, 3, 2}, {4, 6, 3}, {6, 9, 2}},  // R3 (2)
        {{0, 7, 1}, {2, 3, 2}, {6, 4, 2}},             // R4 (3)
        {{1, 5, 2}, {2, 6, 3}, {5, 2, 1}, {7, 7, 3}},  // R5 (4)
        {{1, 8, 4}, {4, 2, 1}, {7, 3, 2}, {8, 6, 2}},  // R6 (5)
        {{2, 9, 2}, {3, 4, 2}, {7, 5, 2}, {8, 8, 3}},  // R7 (6)
        {{4, 7, 3}, {5, 3, 2}, {6, 5, 2}, {9, 4, 2}},  // R8 (7)
        {{5, 6, 2}, {6, 8, 3}, {9, 3, 1}},             // R9 (8)
        {{7, 4, 2}, {8, 3, 1}}                         // R10 (9)
    };

    int nRouters = 10, src = 0, dst = 9;
    int nParticles = 30, iterations = 60;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<vector<double>> pos(nParticles, vector<double>(nRouters));
    vector<vector<double>> vel(nParticles, vector<double>(nRouters));
    vector<vector<double>> pBestPos(nParticles, vector<double>(nRouters));
    vector<double> pBestVal(nParticles);

    vector<double> gBestPos(nRouters);
    PathEval gBestEval;
    gBestEval.obj = 1e12;

    for (int i = 0; i < nParticles; ++i) {
        for (int d = 0; d < nRouters; ++d) {
            pos[i][d] = randDouble();
            vel[i][d] = -0.2 + randDouble() * 0.4;
        }
        pBestPos[i] = pos[i];
        PathEval ev = evalPath(pos[i], net, src, dst);
        pBestVal[i] = ev.obj;
        if (ev.obj < gBestEval.obj) {
            gBestEval = ev;
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            for (int d = 0; d < nRouters; ++d) {
                double r1 = randDouble(), r2 = randDouble();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBestPos[i][d] - pos[i][d])
                                          + c2 * r2 * (gBestPos[d] - pos[i][d]);
                pos[i][d] = max(0.0, min(1.0, pos[i][d] + vel[i][d]));
            }
            PathEval ev = evalPath(pos[i], net, src, dst);
            if (ev.obj < pBestVal[i]) {
                pBestVal[i] = ev.obj;
                pBestPos[i] = pos[i];
                if (ev.obj < gBestEval.obj) {
                    gBestEval = ev;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 15 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best (Cost+Delay): " << fixed << setprecision(1)
                 << gBestEval.obj << " (Cost=" << gBestEval.totalCost << ", Delay=" << gBestEval.totalDelay << ")\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED NETWORK ROUTING PATH\n";
    cout << "----------------------------------------\n";
    cout << "Optimal Path : ";
    for (int i = 0; i < static_cast<int>(gBestEval.path.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << "R" << (gBestEval.path[i] + 1);
    }
    cout << "\nTransmission Cost : " << gBestEval.totalCost << "\n";
    cout << "Transmission Delay: " << gBestEval.totalDelay << " ms\n";
    cout << "Total Routing Cost: " << gBestEval.obj << "\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
