# Practical 19: Manufacturing Job Shop Scheduling using CSP

## 1. Practical Number
Practical 19

## 2. Practical Title
CSP-Based Manufacturing Job Scheduling System

## 3. Problem Statement
A manufacturing company has multiple machines and several jobs. Each job consists of a sequence of operations requiring a specific machine and processing time. Define job operations as variables, starting times as domains, avoid simultaneous machine use, preserve precedence order, and generate a valid schedule.

## 4. Objective
To schedule all job operations without machine conflicts while honoring operation precedence using CSP backtracking.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Each operation is a variable assigned a valid integer start time. Backtracking ensures each operation starts after its job's preceding operation ends and never overlaps another operation on the same machine.

## 7. How the Program Works
1. Defines 3 jobs (6 operations total) across 3 machines.
2. Searches for valid start times via `solveJobShopCSP()`.
3. Prints the operation start/end table and total makespan.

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
Op        Job     Machine  Start  Duration  End
--------------------------------------------------
J1_Op1    Job_1   M1       0      3         3
J1_Op2    Job_1   M2       4      2         6
...
Total Makespan: 9 time units
```

## 11. Conclusion
CSP backtracking generates conflict-free manufacturing schedules adhering strictly to precedence and machine constraints.
