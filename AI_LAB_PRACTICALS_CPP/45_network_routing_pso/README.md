# Practical 45: Computer Network Routing Optimization using PSO

## 1. Practical Number
Practical 45

## 2. Practical Title
PSO-Based Computer Network Routing Optimization (10 Routers)

## 3. Problem Statement
A computer network consists of 10 routers interconnected through links with different transmission costs and delays. Develop a PSO-based optimization system to find a valid connected path between source and destination with minimum routing cost and delay.

## 4. Objective
To optimize router selection from `R1` to `R10` minimizing `cost + delay` using PSO.

## 5. Algorithm Used
**Particle Swarm Optimization (PSO)** with Priority-Guided Path Decoding

## 6. Simple Explanation
Each particle assigns continuous priorities to routers `R1..R10`. A priority-sorted DFS constructs a guaranteed valid loop-free connected path from `R1` to `R10`, while PSO evolves priorities toward minimum total cost and delay.

## 7. How the Program Works
1. Defines 10 routers and weighted links `(cost, delay)`.
2. Runs 30 particles for 60 PSO iterations updating `pBest` and `gBest`.
3. Outputs the optimal connected route, cost, and delay.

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
Optimal Path : R1 -> R3 -> R5 -> R6 -> R8 -> R10
Transmission Cost : 17.0
Transmission Delay: 11.0 ms
Total Routing Cost: 28.0
```

## 11. Conclusion
Priority-guided PSO discovers low-cost, low-delay valid routing paths across interconnected routers.
