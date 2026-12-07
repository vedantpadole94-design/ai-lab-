# Practical 34: Wireless Sensor Network Placement using GA

## 1. Practical Number
Practical 34

## 2. Practical Title
Genetic Algorithm for Wireless Sensor Network Node Placement

## 3. Problem Statement
A wireless sensor network must cover a geographical area using a limited number of sensor nodes with fixed sensing range. Develop a Genetic Algorithm to identify sensor positions maximizing coverage while minimizing sensor count and overlap.

## 4. Objective
To optimize sensor `(x, y)` placements and active sensor count over a `100 × 100 m` area using GA.

## 5. Algorithm Used
**Genetic Algorithm** (Mixed Binary-Continuous Sensor Encoding)

## 6. Simple Explanation
Each sensor gene stores `(active, x, y)`. Fitness rewards percentage coverage of 441 grid points while penalizing extra sensors and redundant multi-sensor overlap.

## 7. How the Program Works
1. Evaluates coverage across a 21 × 21 grid (`441` points) for `25 m` sensing radius.
2. Evolves 40 candidate layouts over 80 generations.
3. Prints active sensor coordinates and final coverage percentage.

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
Active Sensors : 7 / 10
Area Coverage  : 89.80%
```

## 11. Conclusion
GA spreads active sensors efficiently to achieve broad coverage with fewer nodes and lower overlap.
