# Practical 53: EV Route Planning with Charging Stations using ACO

## 1. Practical Number
Practical 53

## 2. Practical Title
ACO-Based Electric Vehicle Route Planning with Charging Stations

## 3. Problem Statement
An electric vehicle must travel from its starting location to a destination through a city with multiple charging stations and limited battery capacity. Develop an ACO-based route planning system to minimize travelling distance while ensuring sufficient battery availability.

## 4. Objective
To find a battery-feasible minimum-distance EV route including charging station stops using ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)** with Battery Constraint Checking

## 6. Simple Explanation
Ants only traverse edges whose energy requirement does not exceed the EV's remaining battery. Whenever an ant reaches a charging station (`CS_1` or `CS_2`), its battery recharges to full (`40 kWh`).

## 7. How the Program Works
1. Models 7 city locations including 2 charging stations with edge distances and energy costs.
2. Runs 25 ants over 40 ACO iterations filtering out battery-infeasible transitions.
3. Outputs the shortest feasible EV route with charging stops.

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
Route: Start_Depot -> CS_1(Charge) -> CS_2(Charge) -> Destination
Total Travelling Distance: 60.0 km
```

## 11. Conclusion
Battery-constrained ACO selects timely charging stations while minimizing total EV travel distance.
