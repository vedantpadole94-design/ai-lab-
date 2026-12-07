# Practical 23: Optimal Delivery Route (TSP) using Genetic Algorithm

## 1. Practical Number
Practical 23

## 2. Practical Title
Optimal Delivery Route Optimization using Genetic Algorithm

## 3. Problem Statement
A logistics company has to deliver packages to 10 customer locations from a central warehouse, visiting each customer once and returning to the warehouse. Develop a Genetic Algorithm using permutation chromosomes, selection, permutation-based crossover, and mutation, and plot fitness improvement over generations.

## 4. Objective
To minimize round-trip delivery distance across 10 customers using a permutation-based Genetic Algorithm and export an SVG convergence chart.

## 5. Algorithm Used
**Genetic Algorithm** (Order Crossover OX1 + Swap Mutation + Tournament Selection + Elitism)

## 6. Simple Explanation
Each chromosome is a permutation of customer indices `0..9`. Order Crossover preserves a slice from parent 1 and fills remaining positions in parent 2's order to avoid duplicate visits. Note that GA finds a high-quality solution during search and does not mathematically guarantee the global optimum.

## 7. How the Program Works
1. Initializes 60 random routes with fixed seed `42`.
2. Evaluates total Euclidean distance and evolves for 120 generations.
3. Prints generation-wise improvements and writes an SVG chart to `../outputs/23_delivery_route_ga.svg`.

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
Generation   1 | Best Distance: 229.15 | Fitness: 0.00436
...
Generation 120 | Best Distance: 136.44 | Fitness: 0.00733
Route: Warehouse -> C10 -> C1 -> ... -> Warehouse
```

## 11. Conclusion
Permutation GA with Order Crossover converges smoothly toward a short valid TSP delivery tour.
