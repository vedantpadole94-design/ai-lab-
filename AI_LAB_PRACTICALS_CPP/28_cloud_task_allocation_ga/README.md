# Practical 28: Cloud Task-to-VM Allocation using Genetic Algorithm

## 1. Practical Number
Practical 28

## 2. Practical Title
Genetic Algorithm for Cloud Task-to-VM Allocation (10 VMs, 20 Tasks)

## 3. Problem Statement
A cloud service provider has 10 virtual machines and 20 incoming tasks with varying CPU and memory needs. Develop a Genetic Algorithm to allocate tasks to VMs minimizing resource wastage and load imbalance while penalizing overloaded VMs.

## 4. Objective
To balance CPU and memory utilization across 10 cloud VMs using GA and compare before vs after optimization.

## 5. Algorithm Used
**Genetic Algorithm** (Integer Mapping + Single-Point Crossover + Mutation)

## 6. Simple Explanation
Each 20-gene chromosome assigns every task to a VM `0..9`. Fitness minimizes load imbalance, CPU-vs-memory wastage, and overload penalties.

## 7. How the Program Works
1. Evaluates a round-robin baseline on 20 tasks across 10 VMs (`16 CPU, 32 GB`).
2. Evolves 50 allocations for 100 generations.
3. Prints per-VM utilization and before/after metrics.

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
--- BEFORE vs AFTER OPTIMIZATION ---
  Baseline (Round-Robin) -> Imbalance: 2.313, Wastage: 1.188, Penalty: 0.000
  GA Optimized           -> Imbalance: 0.906, Wastage: 0.562, Penalty: 0.000
```

## 11. Conclusion
GA balances multi-resource cloud workloads far more evenly than static round-robin placement.
