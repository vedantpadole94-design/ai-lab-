# Practical 13: Intelligent Tic-Tac-Toe using Minimax Algorithm

## 1. Practical Number
Practical 13

## 2. Practical Title
Intelligent Tic-Tac-Toe Game using Minimax

## 3. Problem Statement
Develop an intelligent Tic-Tac-Toe game in which a human player competes against an AI agent. The AI agent must use the Minimax algorithm to select the best possible move.

## 4. Objective
To build a 3 × 3 Tic-Tac-Toe game where the AI agent evaluates all future moves using Minimax and plays optimally.

## 5. Algorithm Used
**Minimax Algorithm**

## 6. Simple Explanation
Minimax recursively explores the game tree to terminal win/loss/draw states, scoring AI wins as `10 - depth`, human wins as `depth - 10`, and draws as `0`.

## 7. How the Program Works
1. Evaluates all empty cells with `minimax()` to choose the optimal move for `'O'`.
2. Displays the board after every move and detects win, loss, and draw states.
3. Runs an automated demonstration by default and supports live play via `./program --play`.

## 8. Compilation Command
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program
```

## 9. Execution Command
```bash
./program
./program --play   # Optional interactive mode
```

## 10. Sample Output
```text
Human ('X') plays at (0, 0):
 X |   |  
---+---+---
   |   |  
---+---+---
   |   |  

AI ('O' - Minimax) plays at (1, 1) [Minimax score=0]:
 X |   |  
---+---+---
   | O |  
---+---+---
   |   |  
...
RESULT: Game ended in a DRAW (optimal Minimax play).
```

## 11. Conclusion
Minimax guarantees unbeatable AI gameplay in Tic-Tac-Toe by anticipating all rational opponent replies.
