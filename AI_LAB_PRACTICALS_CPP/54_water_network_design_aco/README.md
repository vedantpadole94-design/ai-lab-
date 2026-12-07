# Practical 54: Water Distribution Pipeline Network Design using ACO

## 1. Practical Number
Practical 54

## 2. Practical Title
ACO-Based Municipal Water Distribution Network Design

## 3. Problem Statement
A municipality wants to establish a water distribution network connecting a central reservoir to multiple residential areas with varying pipeline installation costs. Develop an ACO-based optimization system to find a low-cost connected network.

## 4. Objective
To construct a minimum-cost connected pipeline tree linking `Reservoir` to all 6 residential areas via ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)** (Spanning Network Construction)

## 6. Simple Explanation
Starting from `Reservoir`, each ant expands a connected tree by selecting frontier pipelines probabilistically using pheromone and `1 / installation_cost` heuristic until every residential area is connected.

## 7. How the Program Works
1. Defines 7 water distribution nodes and 12 candidate pipelines with costs.
2. Runs 20 ants for 40 ACO iterations with evaporation and deposition.
3. Outputs the selected pipelines and minimum total installation cost.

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
Total Locations Connected : 7 / 7
Minimum Installation Cost : $55.00k
```

## 11. Conclusion
ACO constructs a low-cost connected municipal water distribution network reliably.
