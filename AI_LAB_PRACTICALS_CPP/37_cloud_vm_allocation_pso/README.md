# Practical 37: Cloud VM Resource Allocation using PSO

## 1. Practical Number
Practical 37

## 2. Practical Title
PSO-Based Cloud Resource Allocation System (10 VMs, 20 Tasks)

## 3. Problem Statement
A cloud service provider has 10 virtual machines and 20 incoming tasks with varying CPU and memory requirements. Develop a PSO-based resource allocation system minimizing load imbalance and resource wastage while respecting VM capacity constraints, and compare before and after optimization.

## 4. Objective
To balance CPU and memory utilization across 10 VMs using PSO.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)**

## 6. Simple Explanation
Each particle is a 20-dimensional vector in `[0, 9]` rounded to VM indices. PSO minimizes load imbalance, CPU/memory wastage, and capacity overload penalties.

## 7. How the Program Works
1. Evaluates a round-robin baseline.
2. Runs 35 particles for 80 iterations updating `pBest` and `gBest`.
3. Displays per-VM utilization and before/after comparison.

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
--- BEFORE vs AFTER PSO ---
  Before (Round-Robin) -> Imbalance: 2.313, Wastage: 1.188, Penalty: 0.000
  After (PSO)          -> Imbalance: 0.888, Wastage: 0.625, Penalty: 0.000
```

## 11. Conclusion
PSO allocates tasks evenly across cloud VMs without overloading CPU or memory capacities.
