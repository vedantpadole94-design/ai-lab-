# Practical 08: Tourist Route Recommendation using Greedy Best First Search

## 1. Practical Number
Practical 08

## 2. Practical Title
Tourist Route Recommendation using Greedy Best First Search

## 3. Problem Statement
A tourist wants to visit a destination in a city from their hotel across multiple tourist locations connected by roads. Develop a route recommendation system using Greedy Best First Search.

## 4. Objective
To find a fast tourist route from `Grand_Hotel` to `Heritage_Palace` using only heuristic values `h(n)`.

## 5. Algorithm Used
**Greedy Best First Search** (`f(n) = h(n)`)

## 6. Simple Explanation
Greedy Best First Search always chooses the unvisited neighbor with the smallest estimated distance `h(n)` to the goal, ignoring actual road distance traveled so far `g(n)`.

## 7. How the Program Works
1. Uses a min-priority queue ordered strictly by `h(n)`.
2. Visits nodes greedily until `Heritage_Palace` is reached.
3. Prints visited nodes, route, and actual travel distance.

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
Visited Nodes : Grand_Hotel -> Botanical_Garden -> Art_Gallery -> Heritage_Palace
GBFS Route    : Grand_Hotel -> Botanical_Garden -> Art_Gallery -> Heritage_Palace
Route Distance: 17.0 km
```

## 11. Conclusion
GBFS reaches the destination in minimal steps by following `h(n)`, though unlike A*, it may return a longer total path.
