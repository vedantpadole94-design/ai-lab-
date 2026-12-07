# Practical 52: Warehouse Robot Pathfinding using ACO

## 1. Practical Number
Practical 52

## 2. Practical Title
ACO-Based Automated Warehouse Robot Pathfinding

## 3. Problem Statement
An automated robot operates in a 2D warehouse grid with free cells and obstacles. Develop an ACO-based pathfinding system using distance-to-destination heuristic, ant movement, and pheromone updates, and display the path on the warehouse grid.

## 4. Objective
To find a collision-free shortest path from `S` to `G` on a 6 × 6 warehouse grid using ACO.

## 5. Algorithm Used
**Ant Colony Optimization (ACO)** on 2D Grid

## 6. Simple Explanation
Ants step 4-directionally across free cells (`0`) avoiding obstacles (`1`), guided by cell pheromones and inverse Manhattan distance to the goal.

## 7. How the Program Works
1. Defines a 6 × 6 warehouse grid with obstacles.
2. Runs 30 ants across 50 iterations updating grid cell pheromones.
3. Renders the grid with `*` marking the shortest collision-free path.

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
  S * * # . . 
  # # * # . # 
  . . * * * * 
  . # # # # * 
  . . . . # * 
  . # . . . G 

Shortest Path Steps: 10
```

## 11. Conclusion
Grid-based ACO discovers collision-free warehouse navigation routes cleanly.
