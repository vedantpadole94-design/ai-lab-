# Practical 05: Municipal Water Supply Network Connectivity

## 1. Practical Number
Practical 05

## 2. Practical Title
Municipal Water Supply Network Connectivity

## 3. Problem Statement
A municipal water supply network consists of interconnected junctions. Determine whether water can reach a particular residential area from the main water reservoir using DFS and BFS, display the path and visited junctions, and identify unreachable junctions.

## 4. Objective
To test pipeline reachability from `Main_Reservoir` to residential zones and detect isolated/unreachable junctions.

## 5. Algorithm Used
**Depth-First Search (DFS)** and **Breadth-First Search (BFS)**

## 6. Simple Explanation
Starting from the reservoir, DFS and BFS mark every connected junction as visited. Any junction absent from the visited set is disconnected from the main water supply.

## 7. How the Program Works
1. Defines a municipal pipeline graph including a disconnected zone (`J7`, `Residential_North`).
2. Checks connectivity to both `Residential_South` (connected) and `Residential_North` (disconnected).
3. Prints path existence, visited junctions, and unreachable junctions.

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
Checking Connectivity: Main_Reservoir -> Residential_South
DFS Path Exists? : YES
BFS Path Exists? : YES
Unreachable Junctions: J7 -> Residential_North
```

## 11. Conclusion
Graph traversal via DFS and BFS reliably validates municipal water reachability and flags isolated network segments.
