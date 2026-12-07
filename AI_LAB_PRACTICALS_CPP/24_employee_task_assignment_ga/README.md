# Practical 24: Optimal Employee-Task Assignment using Genetic Algorithm

## 1. Practical Number
Practical 24

## 2. Practical Title
Employee-Task Assignment using Genetic Algorithm

## 3. Problem Statement
An IT company has 8 employees and 8 software development tasks with varying skill compatibility scores. Assign one task to each employee to maximize overall productivity using a Genetic Algorithm.

## 4. Objective
To find a high-productivity 1-to-1 employee-task allocation using permutation GA.

## 5. Algorithm Used
**Genetic Algorithm** (Permutation Chromosome + Order Crossover + Swap Mutation)

## 6. Simple Explanation
Each chromosome is a permutation of task IDs `0..7` where position `i` gives employee `i`'s task, guaranteeing every task is assigned once.

## 7. How the Program Works
1. Defines an 8 × 8 employee-task compatibility matrix.
2. Runs 40 chromosomes for 80 generations with tournament selection and elitism.
3. Outputs the allocation table and total productivity score.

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
Employee    Task        Productivity
------------------------------------
Emp_1       Task_1      9
Emp_2       Task_4      9
...
Total Productivity Score: 70 / 80
```

## 11. Conclusion
Permutation GA efficiently finds high-productivity 1-to-1 task assignments.
