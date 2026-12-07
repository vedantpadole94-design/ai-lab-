# Practical 51: Manufacturing Job Scheduling using ACO

## 1. Practical Number
Practical 51

## 2. Practical Title
ACO-Based Manufacturing Job Scheduling (5 Machines, 10 Jobs)

## 3. Problem Statement
A manufacturing company has five machines and ten production jobs with specific processing times and job dependencies. Develop an ACO-based scheduling system to identify a valid job sequence minimizing total production time.

## 4. Objective
To construct dependency-valid job sequences across 5 machines minimizing makespan via ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)**

## 6. Simple Explanation
At each sequence position, ants only consider jobs whose prerequisites have already been scheduled, choosing probabilistically using position-job pheromone and `1 / processing_time` heuristic.

## 7. How the Program Works
1. Defines 10 jobs across 5 machines with prerequisite dependencies.
2. Runs 20 ants for 40 ACO iterations updating position-job pheromones.
3. Outputs the execution sequence, start/end times, and minimum makespan.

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
Iteration  1 | Best Makespan: 18 units
...
Minimum Production Time (Makespan): 16 units
```

## 11. Conclusion
Dependency-aware ACO guarantees feasible manufacturing schedules and minimizes total production time.
