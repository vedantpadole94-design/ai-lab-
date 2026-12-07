# Practical 20: Logistics Delivery Assignment using CSP

## 1. Practical Number
Practical 20

## 2. Practical Title
CSP-Based Delivery Assignment System (5 Vehicles, 10 Locations)

## 3. Problem Statement
A logistics company has five delivery vehicles and ten delivery locations. Each vehicle has a limited carrying capacity, and certain delivery locations have time restrictions. Define locations as variables and vehicles as domains, enforce capacity and time constraints, and generate a valid assignment.

## 4. Objective
To assign 10 delivery locations to 5 vehicles without exceeding carrying capacities or violating delivery time windows.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Locations are variables with the 5 vehicles as their domain. Backtracking checks time-window overlap and cumulative vehicle load before accepting each assignment.

## 7. How the Program Works
1. Defines 5 vehicles with capacities and active hours, plus 10 delivery locations with package weights and time windows.
2. Runs `solveDeliveryCSP()` recursively.
3. Prints each vehicle's assigned deliveries and total load.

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
--- VEHICLE-TO-DELIVERY ASSIGNMENT ---
  Vehicle_1 (Win 8-14h): Loc_01(20kg), Loc_02(25kg) | Load: 45/50 kg
  ...
Constraint Verification: PASSED (All capacities & delivery windows satisfied)
```

## 11. Conclusion
CSP backtracking yields feasible logistics delivery assignments honoring both payload and time-window restrictions.
