# Practical 59: 6x6 Warehouse Grid Robot Navigation using A* Search

## 1. Practical Number
Practical 59

## 2. Practical Title
Autonomous Warehouse Robot 6 × 6 Grid Navigation using A* Search

## 3. Problem Statement
An autonomous robot must transport a package from `S` to `G` on a 6 × 6 warehouse grid (`0` = free cell, `1` = obstacle) moving in four directions (up, down, left, right). Implement an A* search-based navigation system.

## 4. Objective
To find the shortest collision-free path from `S` to `G` on a 6 × 6 grid using A* Search and Manhattan distance.

## 5. Algorithm Used
**A* Search Algorithm** (`f(n) = g(n) + h(n)` with Manhattan distance)

## 6. Simple Explanation
A* tracks actual steps taken `g(n)` plus Manhattan distance `|r1 - r2| + |c1 - c2|` to `G`, expanding lowest `f(n)` cells while skipping obstacles (`1`).

## 7. How the Program Works
1. Defines the 6 × 6 grid with `S` at `(0,0)` and `G` at `(5,5)`.
2. Runs A* with 4-directional movement.
3. Prints the grid with `*` marking the optimal path and total step count.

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
  S * * 1 0 0 
  1 1 * 1 0 1 
  0 0 * * * * 
  0 1 1 1 1 * 
  0 0 0 0 1 * 
  0 1 0 0 0 G 

Total Steps (Cost): 10
```

## 11. Conclusion
A* Search guarantees the shortest collision-free grid path from `S` to `G`.
