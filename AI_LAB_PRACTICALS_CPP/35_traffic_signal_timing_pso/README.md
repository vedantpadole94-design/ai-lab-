# Practical 35: Traffic Signal Green Duration Optimization using PSO

## 1. Practical Number
Practical 35

## 2. Practical Title
PSO-Based Traffic Signal Green Duration Optimization

## 3. Problem Statement
A smart city has four interconnected traffic signals with varying traffic densities. Develop a PSO-based optimization system to find optimal green durations minimizing average waiting time, with pBest/gBest updates, min/max constraints, and fitness improvement plotting.

## 4. Objective
To optimize 4 green signal durations within `[15s, 75s]` using Particle Swarm Optimization and save an SVG convergence plot.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)**

## 6. Simple Explanation
Each particle represents 4 green durations `[g1, g2, g3, g4]`. Standard PSO updates velocities using inertia `w`, cognitive attraction to `pBest`, and social attraction to `gBest`.

## 7. How the Program Works
1. Initializes 25 particles randomly inside `[15s, 75s]` (seed `42`).
2. Runs 60 PSO iterations tracking `pBest` and `gBest`.
3. Prints optimized timings and writes an SVG chart to `../outputs/35_traffic_signal_timing_pso.svg`.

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
Iteration  1 | gBest Avg Waiting Time: 17.56 sec
...
Iteration 60 | gBest Avg Waiting Time: 12.16 sec
```

## 11. Conclusion
PSO rapidly converges on balanced green durations that minimize vehicle waiting times.
