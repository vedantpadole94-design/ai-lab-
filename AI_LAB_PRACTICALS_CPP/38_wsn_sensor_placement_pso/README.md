# Practical 38: Wireless Sensor Network Placement using PSO

## 1. Practical Number
Practical 38

## 2. Practical Title
PSO-Based Wireless Sensor Placement System

## 3. Problem Statement
A wireless sensor network must monitor a geographical area using a limited number of sensors with fixed sensing radius. Develop a PSO-based sensor placement system representing particle coordinates, updating pBest/gBest with boundary constraints, and maximizing coverage percentage.

## 4. Objective
To optimize 2D coordinates of 8 sensors (`R = 25 m`) inside a `100 × 100 m` area using PSO.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)**

## 6. Simple Explanation
Each particle stores `2 × 8 = 16` coordinates `[x1, y1, ..., x8, y8]`. PSO updates coordinates clamped to `[0, 100]` to maximize covered grid percentage.

## 7. How the Program Works
1. Evaluates coverage across a 25 × 25 sampling grid (`625` points).
2. Runs 30 particles for 80 PSO iterations.
3. Prints optimized sensor coordinates and final coverage percentage.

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
Iteration  1 | Best Coverage: 84.32%
...
Iteration 80 | Best Coverage: 96.16%
Maximum Area Coverage: 96.16%
```

## 11. Conclusion
PSO effectively positions wireless sensors across the field to maximize spatial monitoring coverage.
