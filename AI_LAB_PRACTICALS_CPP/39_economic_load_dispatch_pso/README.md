# Practical 39: Economic Load Dispatch using PSO

## 1. Practical Number
Practical 39

## 2. Practical Title
PSO-Based Economic Load Dispatch Optimization System

## 3. Problem Statement
A power generation company operates five generators with different capacities and operating costs. Generate a specified amount of electricity (`350 MW`) while minimizing total generation cost using PSO.

## 4. Objective
To find the minimum-cost generator power dispatch meeting demand within capacity limits using PSO.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)** with Demand-Repair Operator

## 6. Simple Explanation
Particles encode `[P1, P2, P3, P4, P5]`. After each PSO velocity/position step, `repairPower()` enforces `[P_min, P_max]` bounds and exact `sum(P) == 350 MW` equality while minimizing quadratic fuel costs.

## 7. How the Program Works
1. Initializes 30 feasible dispatch particles.
2. Runs 80 PSO iterations updating `pBest` and `gBest`.
3. Prints per-generator power outputs and total cost.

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
Total Power Output : 350.00 MW (Demand: 350.00 MW)
Minimum Total Cost : $7514.23/hr
```

## 11. Conclusion
PSO reliably converges to the optimal power distribution across generators.
