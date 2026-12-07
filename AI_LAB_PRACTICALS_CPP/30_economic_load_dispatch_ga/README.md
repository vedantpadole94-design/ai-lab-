# Practical 30: Economic Load Dispatch using Genetic Algorithm

## 1. Practical Number
Practical 30

## 2. Practical Title
Genetic Algorithm for Economic Load Dispatch (5 Generators)

## 3. Problem Statement
A power generation company operates five generators with different capacities and operating costs. Determine the generation output of each generator to satisfy electricity demand while minimizing total generation cost using a Genetic Algorithm.

## 4. Objective
To dispatch 350 MW across 5 generators within `[P_min, P_max]` bounds at minimum fuel cost.

## 5. Algorithm Used
**Genetic Algorithm** with Constraint-Repair Operator

## 6. Simple Explanation
Each chromosome holds 5 real power outputs `[P1..P5]`. A proportional repair function adjusts outputs inside generator limits so `sum(P) == 350 MW`, while GA minimizes the quadratic fuel cost `aP^2 + bP + c`.

## 7. How the Program Works
1. Defines 5 generator capacities and quadratic cost coefficients.
2. Evolves 50 feasible dispatch schedules for 100 generations.
3. Prints per-unit dispatch, total power, and minimum hourly cost.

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
Total Generated Power : 350.00 MW (Demand: 350.00 MW)
Minimum Total Cost    : $7514.32/hr
```

## 11. Conclusion
Constraint-repaired GA allocates higher loads to economical generators and meets demand cleanly.
