# Practical 26: Electric Vehicle Fleet Delivery Optimization using GA

## 1. Practical Number
Practical 26

## 2. Practical Title
Genetic Algorithm for Electric Vehicle Delivery Routing (10 EVs, 30 Customers)

## 3. Problem Statement
A delivery company operates 10 electric vehicles with limited battery capacity to deliver packages to 30 customers with varying energy needs. Develop a Genetic Algorithm to minimize total energy consumption while satisfying delivery, capacity, and battery constraints.

## 4. Objective
To optimize EV fleet delivery routes and minimize total energy usage across 30 customers.

## 5. Algorithm Used
**Genetic Algorithm** (Permutation Chromosome + Capacity/Battery Route Splitter + Order Crossover)

## 6. Simple Explanation
Each chromosome encodes the customer service sequence `0..29`. The decoder splits customers across the 10 EVs whenever adding the next customer would exceed payload (`60 kg`) or battery (`150 kWh`).

## 7. How the Program Works
1. Generates 30 customer coordinates and demands (seed `42`).
2. Evolves 50 routes over 100 generations minimizing fleet energy + constraint penalties.
3. Outputs per-EV customer lists, load, energy consumption, and fleet total.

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
Generation   1 | Total Energy: 749.26 kWh | Penalty: 0.00
...
Generation 100 | Total Energy: 511.79 kWh | Penalty: 0.00
Customers Served   : 30 / 30
```

## 11. Conclusion
GA with constraint-aware decoding reduces EV energy consumption while serving all 30 customers within battery limits.
