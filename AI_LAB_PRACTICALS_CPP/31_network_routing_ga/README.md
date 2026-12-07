# Practical 31: Communication Network Routing using Genetic Algorithm

## 1. Practical Number
Practical 31

## 2. Practical Title
Genetic Algorithm for Communication Network Routing (10 Routers)

## 3. Problem Statement
A communication network consists of 10 routers interconnected through multiple links with different transmission costs. Implement a Genetic Algorithm to find a low-cost valid connected path between a source and destination.

## 4. Objective
To evolve valid connected paths from `R1` to `R10` and identify the minimum-cost route using GA.

## 5. Algorithm Used
**Path-Based Genetic Algorithm** (Common-Node Crossover + Subpath Mutation + Loop Removal)

## 6. Simple Explanation
Chromosomes are variable-length router sequences `[R1, ..., R10]`. Crossover exchanges subpaths at a shared router so offspring remain physically connected, and loop removal trims cycles.

## 7. How the Program Works
1. Models 10 routers and weighted links.
2. Generates 30 loop-free initial paths and evolves them over 50 generations.
3. Outputs the lowest-cost connected path found.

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
Total Routing Cost: 17
```

## 11. Conclusion
Path-aware GA operators maintain router connectivity while minimizing transmission cost.
