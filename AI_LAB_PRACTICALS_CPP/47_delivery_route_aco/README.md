# Practical 47: Optimal Delivery Route (TSP) using ACO

## 1. Practical Number
Practical 47

## 2. Practical Title
ACO-Based Logistics Delivery Route Optimization

## 3. Problem Statement
A logistics company has a central warehouse and 10 customer locations. A vehicle must visit each customer once and return to the warehouse. Implement Ant Colony Optimization with distance matrix, pheromone initialization, transition probabilities, evaporation, deposition, and plot improvement over iterations.

## 4. Objective
To minimize round-trip delivery distance using ACO and export an SVG convergence chart.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)** (`P = (tau^alpha * eta^beta) / sum`)

## 6. Simple Explanation
Artificial ants construct full delivery tours probabilistically favoring edges with strong pheromone trails (`tau`) and short distances (`eta = 1/dist`). Shorter tours deposit more pheromone while old pheromone evaporates each iteration.

## 7. How the Program Works
1. Computes an 11 × 11 Euclidean distance matrix (Warehouse + 10 customers).
2. Runs 20 ants across 60 iterations with `alpha=1.0`, `beta=2.5`, `rho=0.4`.
3. Prints the shortest tour and saves an SVG plot to `../outputs/47_delivery_route_aco.svg`.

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
Route: Warehouse -> C10 -> C1 -> C4 -> ... -> Warehouse
Minimum Total Distance: 136.44 units
```

## 11. Conclusion
ACO efficiently discovers near-optimal TSP delivery routes through collective pheromone reinforcement.
