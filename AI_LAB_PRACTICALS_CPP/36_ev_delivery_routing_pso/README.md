# Practical 36: Electric Vehicle Fleet Delivery Optimization using PSO

## 1. Practical Number
Practical 36

## 2. Practical Title
PSO-Based Electric Vehicle Delivery Fleet Optimization (10 EVs, 30 Customers)

## 3. Problem Statement
A logistics company operates 10 electric vehicles with limited battery capacity to deliver packages to 30 customers. Develop a PSO-based optimization system to minimize total fleet energy consumption while respecting capacity and battery limits, and compare energy consumption before and after optimization.

## 4. Objective
To optimize EV routing and reduce fleet battery consumption using PSO.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)** with Priority-Key Decoding

## 6. Simple Explanation
Each particle is a 30-dimensional priority vector in `[0, 1]`. Sorting indices by priority produces a valid customer permutation split across the 10 EVs within payload (`60 kg`) and battery (`150 kWh`) limits.

## 7. How the Program Works
1. Computes an unoptimized sequential baseline across 30 customers.
2. Runs 30 particles for 80 PSO iterations updating `pBest` and `gBest`.
3. Compares total energy consumption before and after optimization.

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
--- BEFORE vs AFTER PSO OPTIMIZATION ---
  Before (Sequential) : 829.26 kWh (Penalty: 0.00)
  After (PSO)         : 601.52 kWh (Penalty: 0.00)
```

## 11. Conclusion
Priority-key PSO adapts continuous swarm updates effectively to multi-vehicle EV routing.
