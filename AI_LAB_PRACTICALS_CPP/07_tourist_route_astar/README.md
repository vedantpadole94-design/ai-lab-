# Practical 07: Tourist Route Recommendation System using A* Search

## 1. Practical Number
Practical 07

## 2. Practical Title
Tourist Route Recommendation System using A* Search

## 3. Problem Statement
A tourist wants to visit a destination in a city from their hotel. The city contains multiple tourist locations connected by roads with different distances. Develop a route recommendation system using A* and show OPEN and CLOSED lists after each iteration.

## 4. Objective
To compute the shortest tourist itinerary from `Grand_Hotel` to `Heritage_Palace` using A* Search.

## 5. Algorithm Used
**A* Search Algorithm** (`f(n) = g(n) + h(n)`)

## 6. Simple Explanation
A* minimizes total estimated distance `f(n) = g(n) + h(n)` at every expansion, ensuring the optimal tourist route is found.

## 7. How the Program Works
1. Defines 7 tourist spots with road distances and straight-line heuristics.
2. Expands lowest `f(n)` nodes and prints `OPEN` and `CLOSED` lists per iteration.
3. Reconstructs the shortest tourist route and total distance.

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
Recommended Route: Grand_Hotel -> City_Museum -> Old_Fort -> Heritage_Palace
Total Distance   : 12.0 km
```

## 11. Conclusion
A* Search recommends the shortest-distance tourist route while avoiding unnecessary detours.
