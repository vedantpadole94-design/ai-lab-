# Practical 58: Examination Timetable Optimization using ACO

## 1. Practical Number
Practical 58

## 2. Practical Title
ACO-Based Examination Timetable Optimization System

## 3. Problem Statement
A university needs to schedule examinations for multiple subjects across available time slots where subjects with common students cannot be conducted simultaneously. Develop an ACO-based optimization system to generate a minimum-conflict timetable.

## 4. Objective
To construct a conflict-free 10-subject examination timetable across 15 slots using ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)**

## 6. Simple Explanation
Each ant assigns a time slot to each subject using `(subject, slot)` pheromone and a conflict-avoidance heuristic `1 / (1 + 10 * conflicts)`. Conflict-free timetables deposit higher pheromone.

## 7. How the Program Works
1. Defines 10 subjects, 15 exam slots, and 13 student-conflict pairs.
2. Runs 25 ants over 40 iterations updating pheromones.
3. Outputs the final timetable and conflict count.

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
Iteration  1 | Best Conflicts: 0
...
Total Examination Conflicts: 0
```

## 11. Conclusion
ACO constructs valid, conflict-free examination timetables cleanly using heuristic conflict avoidance and pheromone learning.
