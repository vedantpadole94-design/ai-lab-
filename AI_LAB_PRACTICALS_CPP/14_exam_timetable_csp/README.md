# Practical 14: Examination Timetable Scheduling using CSP

## 1. Practical Number
Practical 14

## 2. Practical Title
Examination Timetable Scheduling using CSP

## 3. Problem Statement
A university needs to prepare an examination timetable for five subjects (Artificial Intelligence, Computer Networks, DBMS, Operating Systems, and Machine Learning) across three days with four available time slots per day. Subjects with common enrolled students must not be scheduled simultaneously. Implement the CSP problem.

## 4. Objective
To assign each of the 5 subjects to a conflict-free time slot among 12 available slots using CSP backtracking.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Subjects are CSP variables, the 12 `(Day, Slot)` options form the domain, and shared-student pairs form inequality constraints (`slot[A] != slot[B]`). Backtracking assigns one subject at a time and undoes choices if a conflict occurs.

## 7. How the Program Works
1. Defines 5 subjects, 12 slots (3 days × 4 slots), and a conflict graph.
2. Runs recursive backtracking `solveExamCSP()`.
3. Displays the generated timetable and verifies zero conflicts.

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
Subject                     Assigned Slot
------------------------------------------------
Artificial Intelligence     Day 1 - Slot 1
Computer Networks           Day 1 - Slot 1
DBMS                        Day 1 - Slot 2
Operating Systems           Day 1 - Slot 2
Machine Learning            Day 1 - Slot 3

Constraint Verification: PASSED (0 conflicts)
```

## 11. Conclusion
CSP backtracking guarantees a valid examination timetable with zero student conflicts.
