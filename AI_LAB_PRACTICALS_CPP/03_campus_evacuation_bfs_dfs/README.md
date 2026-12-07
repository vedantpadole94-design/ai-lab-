# Practical 03: Campus Evacuation Route Finder using BFS and DFS

## 1. Practical Number
Practical 03

## 2. Practical Title
University Campus Evacuation Route Finder using BFS and DFS

## 3. Problem Statement
A university campus has multiple buildings connected through corridors. Due to a fire emergency, students must be evacuated from a particular building to a designated safe assembly point. Develop an AI-based evacuation route finder using BFS and DFS, display visited buildings, compare paths, and identify which algorithm finds the shortest path in edges.

## 4. Objective
To model campus buildings as an undirected graph and compare BFS and DFS evacuation routes.

## 5. Algorithm Used
**Breadth-First Search (BFS)** using `queue` and **Depth-First Search (DFS)** using `stack`.

## 6. Simple Explanation
BFS explores buildings level by level from the source, guaranteeing the shortest path in edge count. DFS follows a single corridor branch deeply before backtracking, which can yield a longer route.

## 7. How the Program Works
1. Represents 11 campus buildings in an undirected adjacency map.
2. Runs `bfsEvacuation()` and `dfsEvacuation()` from `Chemistry_Lab` to `Assembly_Point`.
3. Prints traversal sequence, final evacuation route, edge counts, and comparison.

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
--- BFS RESULTS ---
Evacuation Path    : Chemistry_Lab -> Hostel_Block -> Sports_Ground -> Assembly_Point
Path Edges         : 3
```

## 11. Conclusion
BFS consistently finds the minimum-edge evacuation route in an unweighted campus graph.
