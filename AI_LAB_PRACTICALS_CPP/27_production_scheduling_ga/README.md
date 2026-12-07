# Practical 27: Manufacturing Production Scheduling using GA

## 1. Practical Number
Practical 27

## 2. Practical Title
Genetic Algorithm for Manufacturing Production Scheduling (5 Products, 3 Machines)

## 3. Problem Statement
A manufacturing company produces five different products using three machines. Each product requires a specific sequence of operations and each machine has limited availability. Develop a Genetic Algorithm to minimize total production time (makespan).

## 4. Objective
To minimize makespan using operation-based Genetic Algorithm scheduling.

## 5. Algorithm Used
**Genetic Algorithm** (Operation-Based Permutation + POX Crossover + Swap Mutation)

## 6. Simple Explanation
Each 15-gene chromosome repeats each product ID (`0..4`) three times. Scanning left-to-right schedules the next pending operation of that product at the earliest time both the machine and the previous operation are ready.

## 7. How the Program Works
1. Defines 5 products × 3 machine operations and machine availability times.
2. Evolves 40 schedules over 80 generations using POX crossover.
3. Prints the complete operation schedule and minimum makespan.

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
Generation  1 | Best Makespan: 21 units
...
Generation 80 | Best Makespan: 16 units
Minimum Makespan Found: 16 units
```

## 11. Conclusion
Operation-based GA guarantees dependency-valid schedules and reduces total manufacturing completion time.
