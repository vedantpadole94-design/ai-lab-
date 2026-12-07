# Practical 29: Traffic Signal Green Duration Optimization using GA

## 1. Practical Number
Practical 29

## 2. Practical Title
Genetic Algorithm for Traffic Signal Timing Optimization (4 Signals)

## 3. Problem Statement
A city has four interconnected traffic signals experiencing different traffic volumes. Develop a Genetic Algorithm to optimize green signal durations within min/max constraints to minimize average vehicle waiting time and compare against initial timings.

## 4. Objective
To minimize average vehicle delay across 4 intersections using a real-valued Genetic Algorithm.

## 5. Algorithm Used
**Real-Valued Genetic Algorithm** (Blend Crossover + Bounded Perturbation Mutation)

## 6. Simple Explanation
Each chromosome holds 4 green durations `[g1, g2, g3, g4]` bounded in `[15s, 75s]`. Higher traffic directions receive longer green allocations while avoiding excessive red-phase delays.

## 7. How the Program Works
1. Evaluates an equal `30s` initial baseline.
2. Evolves 40 timing plans for 80 generations.
3. Prints the comparison table and percentage delay reduction.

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
Initial Avg Waiting Time   : 46.79 sec
Optimized Avg Waiting Time : 12.16 sec (74.0% reduction)
```

## 11. Conclusion
GA tunes signal timings proportionally to traffic volumes and significantly reduces intersection waiting time.
