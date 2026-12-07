# Practical 18: Airline Crew Assignment using CSP

## 1. Practical Number
Practical 18

## 2. Practical Title
Problem 6: Airline Crew Assignment (CSP)

## 3. Problem Statement
An airline needs to assign pilots and cabin crew members to different flights. Each crew member has specific qualifications, availability, and duty-hour restrictions. Define flights as variables, eligible crew combinations as domains, enforce qualifications, prevent overlaps, and satisfy availability and duty-hour limits.

## 4. Objective
To find a regulation-compliant airline crew roster using CSP backtracking.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Flights are CSP variables whose domains contain only aircraft-qualified `(Pilot, Cabin)` pairs. Backtracking verifies availability windows, non-overlapping flight times, and maximum cumulative duty hours.

## 7. How the Program Works
1. Filters qualified `(Pilot, Cabin)` pairs per flight to build domains.
2. Runs recursive backtracking checking overlap, availability, and duty limits.
3. Displays the assigned crew schedule table.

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
Flight    Window    Aircraft  Pilot       Cabin Crew
--------------------------------------------------------
FL_101    8-11h     A320      Pilot_1     Cabin_A
FL_102    10-13h    B737      Pilot_2     Cabin_C
...
```

## 11. Conclusion
CSP backtracking produces safe, conflict-free airline crew assignments satisfying all operational constraints.
