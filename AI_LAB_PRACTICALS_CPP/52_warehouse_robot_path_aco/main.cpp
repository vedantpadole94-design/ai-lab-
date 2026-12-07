// Practical No: 52
// Practical Title: Warehouse Robot Grid Pathfinding using Ant Colony Optimization
// Algorithm Used: Ant Colony Optimization (ACO)
// Objective: Find a collision-free path on a 2D warehouse grid avoiding obstacles using pheromone and distance heuristics.

#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 52\n";
    cout << "WAREHOUSE ROBOT PATHFINDING (ACO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Ant Colony Optimization on 2D Grid\n\n";

    // 0 = free cell, 1 = obstacle
    vector<vector<int>> grid = {
        {0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 0}
    };
    int rows = 6, cols = 6;
    pair<int, int> start = {0, 0}, goal = {5, 5};

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    vector<vector<double>> pher(rows, vector<double>(cols, 1.0));
    vector<pair<int, int>> bestPath;
    int bestLen = 1000000;

    int nAnts = 30, iterations = 50;
    double alpha = 1.0, beta = 2.5, rho = 0.3, Q = 40.0;

    for (int it = 1; it <= iterations; ++it) {
        vector<vector<pair<int, int>>> foundPaths;

        for (int a = 0; a < nAnts; ++a) {
            vector<vector<bool>> vis(rows, vector<bool>(cols, false));
            vector<pair<int, int>> path = {start};
            pair<int, int> curr = start;
            vis[curr.first][curr.second] = true;

            for (int step = 0; step < 36 && curr != goal; ++step) {
                vector<pair<int, int>> cands;
                vector<double> probs;
                double sumP = 0.0;
                for (int d = 0; d < 4; ++d) {
                    int nr = curr.first + dr[d], nc = curr.second + dc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                        grid[nr][nc] == 0 && !vis[nr][nc]) {
                        double h = 1.0 / (1.0 + abs(goal.first - nr) + abs(goal.second - nc));
                        double p = pow(pher[nr][nc], alpha) * pow(h, beta);
                        cands.push_back({nr, nc});
                        probs.push_back(p);
                        sumP += p;
                    }
                }
                if (cands.empty()) break;
                double r = randDouble() * sumP, cum = 0.0;
                int chosen = 0;
                for (int k = 0; k < static_cast<int>(cands.size()); ++k) {
                    cum += probs[k];
                    if (cum >= r) { chosen = k; break; }
                }
                curr = cands[chosen];
                vis[curr.first][curr.second] = true;
                path.push_back(curr);
            }

            if (curr == goal) {
                foundPaths.push_back(path);
                int len = static_cast<int>(path.size()) - 1;
                if (len < bestLen) {
                    bestLen = len;
                    bestPath = path;
                }
            }
        }

        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c) pher[r][c] = max(0.1, pher[r][c] * (1.0 - rho));

        for (const auto& p : foundPaths) {
            double dep = Q / static_cast<double>(p.size() - 1);
            for (const auto& cell : p) pher[cell.first][cell.second] += dep;
        }

        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Path Steps: " << bestLen << "\n";
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "OPTIMIZED ROBOT NAVIGATION GRID (ACO)\n";
    cout << "----------------------------------------\n";
    vector<vector<char>> display(rows, vector<char>(cols, '.'));
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            if (grid[r][c] == 1) display[r][c] = '#';

    for (const auto& cell : bestPath) display[cell.first][cell.second] = '*';
    display[start.first][start.second] = 'S';
    display[goal.first][goal.second] = 'G';

    cout << "Legend: S=Start, G=Goal, *=Path, #=Obstacle, .=Free\n\n";
    for (int r = 0; r < rows; ++r) {
        cout << "  ";
        for (int c = 0; c < cols; ++c) cout << display[r][c] << " ";
        cout << "\n";
    }
    cout << "\nShortest Path Steps: " << bestLen << "\n";
    cout << "Path Coordinates   : ";
    for (int i = 0; i < static_cast<int>(bestPath.size()); ++i) {
        if (i > 0) cout << " -> ";
        cout << "(" << bestPath[i].first << "," << bestPath[i].second << ")";
    }
    cout << "\n\nProgram Executed Successfully!\n";
    return 0;
}
