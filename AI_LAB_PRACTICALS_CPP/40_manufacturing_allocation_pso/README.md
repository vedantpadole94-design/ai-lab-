# Practical 40: Manufacturing Production Allocation using PSO

## 1. Practical Number
Practical 40

## 2. Practical Title
PSO-Based Manufacturing Production Cost and Time Optimization

## 3. Problem Statement
A manufacturing company produces multiple products using different machines with limited operating capacities and specific processing times. Develop a PSO-based optimization system to minimize total production cost and processing time.

## 4. Objective
To allocate product batches across 3 machines minimizing total production cost and makespan within machine capacity limits.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)**

## 6. Simple Explanation
Particles encode a `4 × 3` allocation matrix normalized per product row so total demand is produced. Fitness combines production cost, makespan, and machine capacity violation penalties.

## 7. How the Program Works
1. Defines 4 products, 3 machines, processing times, costs, and machine capacities.
2. Runs 35 particles for 80 iterations.
3. Prints the production matrix, machine hour usage, total cost, and makespan.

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
Total Production Cost : $3976.82
Completion Time       : 112.14 hrs
```

## 11. Conclusion
PSO allocates manufacturing units to cost-effective machines while respecting machine capacities and balancing completion time.
