# Practical 57: Telecom Communication Tower Placement using ACO

## 1. Practical Number
Practical 57

## 2. Practical Title
ACO-Based Telecom Tower Placement System

## 3. Problem Statement
A telecom company wants to install communication towers in a city to provide maximum geographical coverage at minimum installation cost. Develop an ACO-based tower placement system representing candidate sites as nodes and updating pheromones based on coverage and cost.

## 4. Objective
To select optimal candidate tower sites maximizing city coverage while minimizing cost using ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)**

## 6. Simple Explanation
Each candidate tower site has a coverage radius and installation cost. Ants build tower subsets weighted by pheromone and coverage-per-dollar heuristic, reinforcing subsets that achieve wide coverage cheaply.

## 7. How the Program Works
1. Defines 11 candidate tower locations across a `100 × 100 m` city grid.
2. Runs 25 ants over 40 iterations updating site pheromones.
3. Outputs the chosen tower sites, total cost, and coverage percentage.

## 8. Compilation Command
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program
```

## 9. Execution Command
```bash
./program
```

## 10. Sample Output
```text
Selected Towers    : 5 / 11
Total Cost         : $239.0k
Coverage Achieved  : 94.10%
```

## 11. Conclusion
ACO balances coverage percentage against installation cost to identify economical telecom tower deployments.
