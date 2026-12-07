// Practical No: 31
// Practical Title: Communication Network Routing using Genetic Algorithm
// Algorithm Used: Path-Based Genetic Algorithm
// Objective: Identify a minimum-cost valid connected path between source and destination across 10 routers.

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int randInt(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

struct Link {
    int to;
    int cost;
};

vector<int> randomValidPath(const vector<vector<Link>>& net, int start, int goal) {
    for (int attempt = 0; attempt < 50; ++attempt) {
        vector<int> path = {start};
        vector<bool> vis(net.size(), false);
        vis[start] = true;
        int curr = start;
        while (curr != goal && path.size() < 15) {
            vector<int> cands;
            for (const Link& l : net[curr]) {
                if (!vis[l.to]) cands.push_back(l.to);
            }
            if (cands.empty()) break;
            int nxt = cands[randInt(0, static_cast<int>(cands.size()) - 1)];
            path.push_back(nxt);
            vis[nxt] = true;
            curr = nxt;
        }
        if (curr == goal) return path;
    }
    return {};
}

int pathCost(const vector<vector<Link>>& net, const vector<int>& path) {
    if (path.size() < 2) return 1000000;
    int total = 0;
    for (int i = 0; i + 1 < static_cast<int>(path.size()); ++i) {
        int u = path[i], v = path[i + 1];
        bool found = false;
        for (const Link& l : net[u]) {
            if (l.to == v) {
                total += l.cost;
                found = true;
                break;
            }
        }
        if (!found) return 1000000;
    }
    return total;
}

vector<int> removeLoops(const vector<int>& path) {
    vector<int> clean;
    for (int node : path) {
        auto it = find(clean.begin(), clean.end(), node);
        if (it != clean.end()) {
            clean.erase(it + 1, clean.end());
        } else {
            clean.push_back(node);
        }
    }
    return clean;
}

vector<int> pathCrossover(const vector<int>& p1, const vector<int>& p2) {
    vector<int> common;
    for (int i = 1; i + 1 < static_cast<int>(p1.size()); ++i) {
        for (int j = 1; j + 1 < static_cast<int>(p2.size()); ++j) {
            if (p1[i] == p2[j]) common.push_back(p1[i]);
        }
    }
    if (common.empty()) return p1;
    int pivot = common[randInt(0, static_cast<int>(common.size()) - 1)];
    int i1 = static_cast<int>(find(p1.begin(), p1.end(), pivot) - p1.begin());
    int i2 = static_cast<int>(find(p2.begin(), p2.end(), pivot) - p2.begin());

    vector<int> child(p1.begin(), p1.begin() + i1);
    child.insert(child.end(), p2.begin() + i2, p2.end());
    return removeLoops(child);
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 31\n";
    cout << "NETWORK ROUTING OPTIMIZATION (GA)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Path-Based Genetic Algorithm (10 Routers)\n\n";

    // Routers 0..9 correspond to R1..R10
    vector<vector<Link>> net = {
        {{1, 4}, {2, 2}, {3, 7}},           // R1 (0)
        {{0, 4}, {4, 5}, {5, 8}},           // R2 (1)
        {{0, 2}, {3, 3}, {4, 6}, {6, 9}},   // R3 (2)
        {{0, 7}, {2, 3}, {6, 4}},           // R4 (3)
        {{1, 5}, {2, 6}, {5, 2}, {7, 7}},   // R5 (4)
        {{1, 8}, {4, 2}, {7, 3}, {8, 6}},   // R6 (5)
        {{2, 9}, {3, 4}, {7, 5}, {8, 8}},   // R7 (6)
        {{4, 7}, {5, 3}, {6, 5}, {9, 4}},   // R8 (7)
        {{5, 6}, {6, 8}, {9, 3}},           // R9 (8)
        {{7, 4}, {8, 3}}                    // R10 (9)
    };

    int src = 0, dst = 9;
    int popSize = 30, generations = 50;
    vector<vector<int>> pop;
    while (static_cast<int>(pop.size()) < popSize) {
        vector<int> p = randomValidPath(net, src, dst);
        if (!p.empty()) pop.push_back(p);
    }

    vector<int> bestPath;
    int bestCost = 1000000;

    for (int gen = 1; gen <= generations; ++gen) {
        vector<int> costs(popSize);
        vector<double> fits(popSize);
        for (int i = 0; i < popSize; ++i) {
            costs[i] = pathCost(net, pop[i]);
            fits[i] = 1.0 / costs[i];
            if (costs[i] < bestCost) {
                bestCost = costs[i];
                bestPath = pop[i];
            }
        }
        if (gen == 1 || gen % 10 == 0 || gen == generations) {
            cout << "Generation " << setw(2) << gen << " | Best Cost: " << bestCost << " | Path: ";
            for (int k = 0; k < static_cast<int>(bestPath.size()); ++k) {
                if (k > 0) cout << " -> ";
                cout << "R" << (bestPath[k] + 1);
            }
            cout << "\n";
        }

        vector<vector<int>> nextPop = {bestPath};
        while (static_cast<int>(nextPop.size()) < popSize) {
            auto select = [&]() {
                int b = randInt(0, popSize - 1);
                for (int k = 1; k < 3; ++k) {
                    int c = randInt(0, popSize - 1);
                    if (fits[c] > fits[b]) b = c;
                }
                return b;
            };
            vector<int> child = pathCrossover(pop[select()], pop[select()]);
            if (randDouble() < 0.3 && child.size() > 2) {
                int idx = randInt(0, static_cast<int>(child.size()) - 2);
                vector<int> sub = randomValidPath(net, child[idx], dst);
                if (!sub.empty()) {
                    vector<int> mut(child.begin(), child.begin() + idx);
                    mut.insert(mut.end(), sub.begin(), sub.end());
                    child = removeLoops(mut);
                }
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED NETWORK PATH\n";
    cout << "----------------------------------------\n";
    cout << "Path: ";
    for (int k = 0; k < static_cast<int>(bestPath.size()); ++k) {
        if (k > 0) cout << " -> ";
        cout << "R" << (bestPath[k] + 1);
    }
    cout << "\nTotal Routing Cost: " << bestCost << "\n";
    cout << "Note: GA returns the best solution found during search (global optimum not guaranteed).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
