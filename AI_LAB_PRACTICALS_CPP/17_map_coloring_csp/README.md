# Practical 17: Map Coloring of Seven Neighboring States using CSP

## 1. Practical Number
Practical 17

## 2. Practical Title
CSP-Based Map Coloring Application

## 3. Problem Statement
A government wants to color a map containing seven neighboring states using four colors: Red, Green, Blue, and Yellow. No two adjacent states should have the same color. Develop and implement a CSP-based map coloring application.

## 4. Objective
To assign one of four colors to each of the 7 states such that no bordering states share a color.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Each state is a variable with domain `{Red, Green, Blue, Yellow}`. Backtracking tests colors in order and rejects any color already used by an adjacent state.

## 7. How the Program Works
1. Models 7 states and their border adjacency graph.
2. Runs `solveMapColoring()` recursively.
3. Outputs the color table and verifies zero border conflicts.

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
State       Color       Neighbor Colors
-----------------------------------------------------
State_A     Red         State_B:Green, State_C:Blue, State_D:Green
...
Constraint Verification: PASSED (0 adjacent conflicts)
```

## 11. Conclusion
CSP backtracking assigns valid 4-color map labels cleanly without adjacent conflicts.
