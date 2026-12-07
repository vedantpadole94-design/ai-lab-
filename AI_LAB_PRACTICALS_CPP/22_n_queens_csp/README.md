# Practical 22: N-Queens Problem using CSP

## 1. Practical Number
Practical 22

## 2. Practical Title
Implement N-Queens Problem using CSP

## 3. Problem Statement
Implement the N-Queens problem using Constraint Satisfaction Problem (CSP) techniques so that N queens are placed on an N × N chessboard with no two queens attacking each other.

## 4. Objective
To solve the 8-Queens problem by modeling rows as variables, columns as domains, and non-attacking checks as constraints.

## 5. Algorithm Used
**Constraint Satisfaction Problem (CSP) with Backtracking**

## 6. Simple Explanation
Placing one queen per row automatically enforces row uniqueness. Backtracking checks column uniqueness (`c1 != c2`) and diagonal safety (`|r1 - r2| != |c1 - c2|`).

## 7. How the Program Works
1. Places queens row by row from `0` to `7`.
2. Backtracks immediately when a queen threatens any earlier queen.
3. Prints the 8 × 8 board and verifies zero attacks.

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
  Q . . . . . . . 
  . . . . Q . . . 
  . . . . . . . Q 
  ...
Constraint Verification : PASSED (0 attacks)
```

## 11. Conclusion
CSP backtracking solves the 8-Queens puzzle efficiently with minimal state representation.
