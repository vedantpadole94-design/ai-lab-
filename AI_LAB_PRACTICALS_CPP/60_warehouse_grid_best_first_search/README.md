# Practical 60: 6x6 Warehouse Grid Robot Navigation using Best First Search

## 1. Practical Number
Practical 60

## 2. Practical Title
Autonomous Warehouse Robot 6 × 6 Grid Navigation using Best First Search

## 3. Problem Statement
An autonomous robot must transport a package from `S` to `G` on a 6 × 6 warehouse grid (`0` = free, `1` = obstacle) moving in four directions (up, down, left, right). Implement a Best First Search-based navigation system.

## 4. Objective
To navigate from `S` to `G` on a 6 × 6 grid using Greedy Best First Search (`f(n) = h(n)`).

## 5. Algorithm Used
**Greedy Best First Search** (`f(n) = h(n)` using Manhattan distance)

## 6. Simple Explanation
Greedy Best First Search expands whichever free neighbor cell has the smallest Manhattan distance to `G`, ignoring the path length `g(n)` already traveled.

## 7. How the Program Works
1. Defines the 6 × 6 warehouse grid with obstacles.
2. Expands grid cells strictly by lowest `h(n)`.
3. Displays the grid with `*` along the route, visited sequence, and total steps.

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

Total Steps      : 10
```

## 11. Conclusion
Best First Search quickly steers toward `G` using Manhattan distance, though unlike A*, it does not guarantee shortest paths around complex dead ends.
