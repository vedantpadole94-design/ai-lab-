# Practical 02: 4x4 Connect-3 Two-Player Game

## 1. Practical Number
Practical 02

## 2. Practical Title
4 × 4 Connect-3 Game

## 3. Problem Statement
Connect-3 is a two-player deterministic, zero-sum, turn-based game played on a 4 × 4 vertical grid. Player 1 (MAX, `'X'`) and Player 2 (MIN, `'O'`) take turns dropping their pieces into one of the 4 columns. A piece falls to the lowest available empty row. The first player to align 3 pieces horizontally, vertically, or diagonally wins. If all 16 cells are filled with no winner, the game is a draw.

## 4. Objective
To implement the 4 × 4 Connect-3 rules, gravity drop mechanics, win/draw detection, and an intelligent Minimax player.

## 5. Algorithm Used
**Minimax Algorithm** with depth-limited heuristic evaluation.

## 6. Simple Explanation
Minimax searches future board states up to depth 5. Player `X` (MAX) maximizes the score (`+100` for win), while Player `O` (MIN) minimizes it (`-100` for win). Gravity places every dropped piece at the lowest open row in the chosen column.

## 7. How the Program Works
1. Represents the 4 × 4 grid using `vector<vector<char>>`.
2. Implements `dropPiece()` and `checkWinner()` for all 3-in-a-row directions.
3. Runs an automatic game demo by default and supports live play via `./program --play`.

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
Turn 1 - Player X (MAX) drops in column 1:
  0 1 2 3
  -------
| . . . . |
| . . . . |
| . . . . |
| . X . . |
  -------
...
```

## 11. Conclusion
The C++ Connect-3 implementation accurately enforces gravity drops, 3-in-a-row win detection, draw states, and Minimax gameplay.
