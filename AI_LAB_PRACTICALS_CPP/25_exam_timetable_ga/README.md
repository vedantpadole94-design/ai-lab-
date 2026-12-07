# Practical 25: Examination Timetable Optimization using Genetic Algorithm

## 1. Practical Number
Practical 25

## 2. Practical Title
Examination Timetable Optimization using Genetic Algorithm

## 3. Problem Statement
A university needs to schedule examinations for 10 subjects across 5 days with 3 available time slots per day. Conflicting subjects sharing students must not be scheduled simultaneously. Implement a Genetic Algorithm to minimize conflicts.

## 4. Objective
To generate a conflict-free (or minimum-conflict) 10-subject exam timetable using GA.

## 5. Algorithm Used
**Genetic Algorithm** (Single-Point Crossover + Random Slot Mutation)

## 6. Simple Explanation
Each chromosome maps each of the 10 subjects to a slot in `0..14`. Fitness penalizes conflicting pairs scheduled in the same slot and rewards spreading exams across different days.

## 7. How the Program Works
1. Defines 10 subjects, 15 time slots, and 13 student-conflict pairs.
2. Evolves 50 timetables over 80 generations with elitism.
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
Generation  1 | Conflicts: 1 | Best Fitness: 0.1409
Generation 20 | Conflicts: 0 | Best Fitness: 1.0500
...
Total Student Conflicts : 0
```

## 11. Conclusion
The Genetic Algorithm quickly eliminates simultaneous examination clashes across 10 subjects.
