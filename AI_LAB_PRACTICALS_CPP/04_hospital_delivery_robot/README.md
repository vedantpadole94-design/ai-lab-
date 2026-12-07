# Practical 04: Hospital Medicine Delivery Robot using BFS and DFS

## 1. Practical Number
Practical 04

## 2. Practical Title
Hospital Medicine Delivery Robot using BFS and DFS

## 3. Problem Statement
A delivery robot operates inside a hospital and must transport medicines from the pharmacy to a patient's room across interconnected wards, corridors, lifts, and reception areas. Implement BFS and DFS, display visited locations and final route, and compare the number of nodes explored.

## 4. Objective
To model hospital rooms and corridors as a graph and compare node exploration counts and route lengths of BFS vs DFS.

## 5. Algorithm Used
**Breadth-First Search (BFS)** and **Depth-First Search (DFS)**

## 6. Simple Explanation
BFS expands all nearby rooms before moving to the next floor, guaranteeing minimum transitions. DFS dives straight down a branch until it hits the goal or backtracks.

## 7. How the Program Works
1. Models 13 hospital nodes in an adjacency map.
2. Runs BFS and DFS from `Pharmacy` to `Patient_Room_204`.
3. Displays visited nodes, final route, and node count comparison.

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
BFS Explored: 12 nodes | Steps: 4
DFS Explored: 8 nodes | Steps: 5
```

## 11. Conclusion
BFS guarantees the shortest delivery route in steps, whereas DFS can sometimes reach the target with fewer total node expansions depending on graph layout.
