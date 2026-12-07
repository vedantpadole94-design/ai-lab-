# Practical 16: Hospital Employee Shift Scheduling using CSP

## 1. Practical Number
Practical 16

## 2. Practical Title
CSP-Based Hospital Employee Shift Scheduling System

## 3. Problem Statement
A hospital needs to assign employees to morning, afternoon, and night shifts for a particular day. Each employee has availability constraints, and every shift requires a minimum number of employees. Implement a CSP-based employee scheduling system.

## 4. Objective
To assign employees only to their available shifts while meeting minimum shift staffing requirements.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Employees are variables, their available shifts form domains, and minimum staffing counts act as global constraints pruned at every step using `canMeetMinimums()`.

## 7. How the Program Works
1. Defines 6 employees with shift availability lists and a minimum of 2 employees per shift.
2. Searches for a valid assignment with backtracking and staffing lookahead.
3. Prints the grouped shift schedule.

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
--- VALID SHIFT SCHEDULE ---
  Morning (Min 2): Emp_1_Alice, Emp_4_Dave [Total: 2]
  Afternoon (Min 2): Emp_2_Bob, Emp_6_Frank [Total: 2]
  Night (Min 2): Emp_3_Carol, Emp_5_Eve [Total: 2]
```

## 11. Conclusion
CSP backtracking with count pruning generates valid hospital shift schedules quickly.
