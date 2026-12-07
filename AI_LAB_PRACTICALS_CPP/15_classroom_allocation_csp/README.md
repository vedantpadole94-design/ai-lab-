# Practical 15: Classroom Allocation System using CSP

## 1. Practical Number
Practical 15

## 2. Practical Title
CSP-Based Classroom Allocation System

## 3. Problem Statement
A university has five classrooms and six courses that must be conducted during the same time period. Each classroom has a different seating capacity, and each course has a specified student strength. Define courses as variables and classrooms as domains, ensure sufficient capacity, prevent double-booking a room, and generate a valid allocation.

## 4. Objective
To model classroom allocation as a CSP enforcing capacity and all-different room constraints.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
With 5 rooms and 6 concurrent courses, assigning all 6 simultaneously without sharing is mathematically impossible (Pigeonhole Principle). The program first demonstrates accurate CSP unsatisfiability detection for 6 simultaneous courses, then produces a verified valid allocation for 5 concurrent courses (deferring the 6th to the next slot).

## 7. How the Program Works
1. Defines 5 rooms with capacities and 6 courses with student counts.
2. Runs `solveClassroomCSP()` for 6 concurrent courses (reports unsatisfiable) and then 5 concurrent courses (succeeds).
3. Displays the capacity-verified classroom mapping.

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
--- CASE 1: 6 Courses in 5 Classrooms Simultaneously ---
Result: NO VALID SIMULTANEOUS ALLOCATION EXISTS.

--- CASE 2: Valid Allocation for 5 Concurrent Courses ---
Course        Students  Room          Capacity
------------------------------------------------
CS301_AI      55        Room_103      60
...
```

## 11. Conclusion
CSP backtracking detects over-constrained problems honestly and allocates rooms cleanly whenever feasible.
