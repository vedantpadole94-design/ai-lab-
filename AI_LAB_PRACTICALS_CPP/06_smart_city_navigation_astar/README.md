# Practical 06: Smart City Navigation System using A* Search

## 1. Practical Number
Practical 06

## 2. Practical Title
Smart City Navigation System using A* Search

## 3. Problem Statement
A smart city navigation system must find the optimal route between a source location and a destination given road travel distances and estimated straight-line distances to the destination. Implement A* Search and show OPEN and CLOSED lists after each iteration. *(Note: Page 2 top of the PDF also contains an unnumbered warehouse grid A* entry, which is implemented in Practical 59.)*

## 4. Objective
To compute the shortest route from `City_Center` to `Airport` using A* Search and display `OPEN`/`CLOSED` lists at each step.

## 5. Algorithm Used
**A* Search Algorithm** (`f(n) = g(n) + h(n)`)

## 6. Simple Explanation
A* expands city landmarks in increasing order of `f(n) = g(n) + h(n)`, guaranteeing the minimum-distance path when straight-line distances `h(n)` never overestimate actual road distances.

## 7. How the Program Works
1. Stores city road distances and straight-line heuristic estimates.
2. Uses a min-heap for the `OPEN` list and tracks `CLOSED` nodes.
3. Outputs the `OPEN` and `CLOSED` lists after every iteration and displays the final optimal route.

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
Optimal Route: City_Center -> Metro_Hub -> Mall -> Airport
Total Travel Distance: 12.0 km
```

## 11. Conclusion
A* Search determines the optimal city route accurately while displaying complete frontier (`OPEN`) and explored (`CLOSED`) traces.
