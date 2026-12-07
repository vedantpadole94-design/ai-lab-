# Practical 01: Emergency Ambulance Dispatch using Heuristic Search

## 1. Practical Number
Practical 01

## 2. Practical Title
Emergency Ambulance Dispatch using Heuristic Search

## 3. Problem Statement
A city road network is represented as a weighted, undirected graph `G = (V, E)`, where vertices represent intersections with 2D GPS coordinates `(xi, yi)` and edges represent roads with travel times `w(u, v)` in minutes. An ambulance stationed at node `S` must reach an accident site at node `G` as quickly as possible. Implement A* Search and show OPEN and CLOSED lists after each iteration.

## 4. Objective
To compute the shortest travel-time route from `S` to `G` using **A* Search** while tracing `OPEN` and `CLOSED` lists after every node expansion.

## 5. Algorithm Used
**A* Search Algorithm** (`f(n) = g(n) + h(n)`)

## 6. Simple Explanation
A* combines the actual travel time from the start (`g(n)`) with the straight-line Euclidean distance heuristic to the destination (`h(n)`). In each step, it expands the intersection with the lowest `f(n)` from the `OPEN` list and moves it to the `CLOSED` list until the accident site `G` is reached.

## 7. How the Program Works
1. Stores 2D GPS coordinates and undirected weighted road connections in STL maps and vectors.
2. Uses a min-priority queue (`priority_queue`) to pick the lowest `f(n)` intersection.
3. Prints the `OPEN` and `CLOSED` lists at each iteration.
4. Reconstructs the optimal path and prints the minimum travel time.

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
Iteration 1: Expanding 'S' (g=0.00, f=9.22)
OPEN LIST  : [A(f=10.07), B(f=10.71)]
CLOSED LIST: [S]
...
Optimal Path: S -> A -> C -> E -> G
Total Travel Time: 14.00 minutes
```

## 11. Conclusion
A* Search finds the fastest emergency dispatch route reliably while minimizing unnecessary exploration.
