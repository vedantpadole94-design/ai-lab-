# Practical 49: Communication Network Routing using ACO

## 1. Practical Number
Practical 49

## 2. Practical Title
ACO-Based Communication Network Routing System (10 Routers)

## 3. Problem Statement
A communication network consists of 10 routers connected through communication links with varying transmission cost and delay. Develop an ACO-based network routing system to find a minimum-cost path from source to destination.

## 4. Objective
To find an optimal path from `R1` to `R10` minimizing `cost + delay` via ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)**

## 6. Simple Explanation
Ants traverse connected routers from `R1` to `R10` guided by link pheromone levels and heuristic desirability `1 / (cost + delay)`. Successful low-cost routes accumulate stronger pheromone trails.

## 7. How the Program Works
1. Models 10 routers and link `(cost, delay)` metrics.
2. Runs 25 ants for 40 iterations updating link pheromones.
3. Prints the optimal router path, cost, and delay.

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
Path: R1 -> R3 -> R5 -> R6 -> R8 -> R10
Transmission Cost : 17.0
Transmission Delay: 11.0 ms
Total Routing Cost: 28.0
```

## 11. Conclusion
ACO discovers low-cost, low-delay network routes through adaptive pheromone reinforcement.
