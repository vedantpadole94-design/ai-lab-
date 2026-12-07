# Practical 62: College Timetable Generator using CSP

## 1. Practical Number
Practical 62

## 2. Practical Title
College Timetable Generator using CSP

## 3. Problem Statement
A department must schedule five courses (`AI`, `CN`, `DBMS`, `OS`, `ML`) across four time slots and three classrooms so that the same faculty member or student group cannot attend two courses simultaneously. Implement a CSP algorithm to generate a valid timetable.

## 4. Objective
To formulate college course timetabling as a Constraint Satisfaction Problem and solve it via backtracking.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
- **Variables**: 5 courses.
- **Domains**: 12 `(Slot, Classroom)` pairs.
- **Constraints**: No shared room, faculty, or student group in the same time slot.

## 7. How the Program Works
1. Builds the `(slot, room)` domain of size 12.
2. Assigns courses recursively using `solveTimetableCSP()`.
3. Prints and verifies the generated timetable.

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
Course  Faculty     Group       Slot      Classroom
-----------------------------------------------------
AI      Faculty A   Group 1     Slot 1    Room 101
CN      Faculty B   Group 1     Slot 2    Room 101
...
Constraint Verification: PASSED (0 clashes)
```

## 11. Conclusion
CSP backtracking solves the timetable problem far faster than uninformed breadth-first state-space expansion.
