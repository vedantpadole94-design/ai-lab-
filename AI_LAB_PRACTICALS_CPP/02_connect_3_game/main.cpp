// Practical No: 02
// Practical Title: 4x4 Connect-3 Two-Player Game
// Algorithm Used: Minimax Algorithm (Zero-Sum Adversarial Search)
// Objective: Implement 4x4 Connect-3 where Player X (MAX) and Player O (MIN) drop pieces until 3-in-a-row win or 16-cell draw.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int ROWS = 4;
const int COLS = 4;
const char PLAYER_X = 'X';
const char PLAYER_O = 'O';
const char EMPTY = '.';

void printBoard(const vector<vector<char>>& board) {
    cout << "  0 1 2 3\n";
    cout << "  -------\n";
    for (int r = 0; r < ROWS; ++r) {
        cout << "| ";
        for (int c = 0; c < COLS; ++c) {
            cout << board[r][c] << " ";
        }
        cout << "|\n";
    }
    cout << "  -------\n";
}

bool isValidColumn(const vector<vector<char>>& board, int col) {
    return col >= 0 && col < COLS && board[0][col] == EMPTY;
}

vector<int> getValidColumns(const vector<vector<char>>& board) {
    vector<int> cols;
    for (int c = 0; c < COLS; ++c) {
        if (isValidColumn(board, c)) cols.push_back(c);
    }
    return cols;
}

int dropPiece(vector<vector<char>>& board, int col, char player) {
    for (int r = ROWS - 1; r >= 0; --r) {
        if (board[r][col] == EMPTY) {
            board[r][col] = player;
            return r;
        }
    }
    return -1;
}

bool checkWinner(const vector<vector<char>>& board, char p) {
    // Horizontal 3-in-a-row
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c <= COLS - 3; ++c) {
            if (board[r][c] == p && board[r][c + 1] == p && board[r][c + 2] == p) return true;
        }
    }
    // Vertical 3-in-a-row
    for (int c = 0; c < COLS; ++c) {
        for (int r = 0; r <= ROWS - 3; ++r) {
            if (board[r][c] == p && board[r + 1][c] == p && board[r + 2][c] == p) return true;
        }
    }
    // Diagonal top-left to bottom-right
    for (int r = 0; r <= ROWS - 3; ++r) {
        for (int c = 0; c <= COLS - 3; ++c) {
            if (board[r][c] == p && board[r + 1][c + 1] == p && board[r + 2][c + 2] == p) return true;
        }
    }
    // Diagonal bottom-left to top-right
    for (int r = 2; r < ROWS; ++r) {
        for (int c = 0; c <= COLS - 3; ++c) {
            if (board[r][c] == p && board[r - 1][c + 1] == p && board[r - 2][c + 2] == p) return true;
        }
    }
    return false;
}

int evaluateWindow(char a, char b, char c) {
    int countX = (a == PLAYER_X) + (b == PLAYER_X) + (c == PLAYER_X);
    int countO = (a == PLAYER_O) + (b == PLAYER_O) + (c == PLAYER_O);
    int countE = (a == EMPTY) + (b == EMPTY) + (c == EMPTY);
    if (countX == 2 && countE == 1) return 5;
    if (countO == 2 && countE == 1) return -5;
    return 0;
}

int evaluateBoard(const vector<vector<char>>& board) {
    int score = 0;
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c <= COLS - 3; ++c) {
            score += evaluateWindow(board[r][c], board[r][c + 1], board[r][c + 2]);
        }
    }
    for (int c = 0; c < COLS; ++c) {
        for (int r = 0; r <= ROWS - 3; ++r) {
            score += evaluateWindow(board[r][c], board[r + 1][c], board[r + 2][c]);
        }
    }
    for (int r = 0; r <= ROWS - 3; ++r) {
        for (int c = 0; c <= COLS - 3; ++c) {
            score += evaluateWindow(board[r][c], board[r + 1][c + 1], board[r + 2][c + 2]);
        }
    }
    for (int r = 2; r < ROWS; ++r) {
        for (int c = 0; c <= COLS - 3; ++c) {
            score += evaluateWindow(board[r][c], board[r - 1][c + 1], board[r - 2][c + 2]);
        }
    }
    return score;
}

pair<int, int> minimax(vector<vector<char>>& board, int depth, bool isMax) {
    if (checkWinner(board, PLAYER_X)) return {100 + depth, -1};
    if (checkWinner(board, PLAYER_O)) return {-100 - depth, -1};
    vector<int> validCols = getValidColumns(board);
    if (validCols.empty()) return {0, -1};
    if (depth == 0) return {evaluateBoard(board), -1};

    int bestCol = validCols[0];
    if (isMax) {
        int bestScore = -10000;
        for (int col : validCols) {
            int row = dropPiece(board, col, PLAYER_X);
            int score = minimax(board, depth - 1, false).first;
            board[row][col] = EMPTY;
            if (score > bestScore) {
                bestScore = score;
                bestCol = col;
            }
        }
        return {bestScore, bestCol};
    } else {
        int bestScore = 10000;
        for (int col : validCols) {
            int row = dropPiece(board, col, PLAYER_O);
            int score = minimax(board, depth - 1, true).first;
            board[row][col] = EMPTY;
            if (score < bestScore) {
                bestScore = score;
                bestCol = col;
            }
        }
        return {bestScore, bestCol};
    }
}

int main(int argc, char* argv[]) {
    cout << "========================================\n";
    cout << "PRACTICAL 02\n";
    cout << "4 x 4 CONNECT-3 GAME\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Minimax (Zero-Sum Two-Player Game)\n";
    cout << "Player 1 (MAX): 'X' | Player 2 (MIN): 'O'\n\n";

    bool interactive = (argc > 1 && string(argv[1]) == "--play");
    vector<vector<char>> board(ROWS, vector<char>(COLS, EMPTY));
    vector<int> demoMovesX = {1, 2, 0, 1, 3, 2, 0, 3};
    int demoIdx = 0;

    if (!interactive) {
        cout << "Running automated demonstration (Tip: use './program --play' for interactive mode).\n\n";
    }

    char currentPlayer = PLAYER_X;
    int turn = 1;
    printBoard(board);

    while (true) {
        int chosenCol = -1;
        vector<int> valid = getValidColumns(board);

        if (currentPlayer == PLAYER_X) {
            if (interactive) {
                while (true) {
                    cout << "\nPlayer X, choose column (0-3): ";
                    if (cin >> chosenCol && isValidColumn(board, chosenCol)) break;
                    cout << "Invalid or full column. Try again.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
            } else {
                while (demoIdx < static_cast<int>(demoMovesX.size())) {
                    int cand = demoMovesX[demoIdx++];
                    if (isValidColumn(board, cand)) {
                        chosenCol = cand;
                        break;
                    }
                }
                if (chosenCol == -1) chosenCol = minimax(board, 5, true).second;
                cout << "\nTurn " << turn << " - Player X (MAX) drops in column " << chosenCol << ":\n";
            }
        } else {
            pair<int, int> move = minimax(board, 5, false);
            chosenCol = move.second;
            cout << "\nTurn " << turn << " - Player O (MIN - Minimax) drops in column "
                 << chosenCol << " (score=" << move.first << "):\n";
        }

        dropPiece(board, chosenCol, currentPlayer);
        printBoard(board);

        if (checkWinner(board, currentPlayer)) {
            cout << "\nRESULT: Player '" << currentPlayer << "' WINS by aligning 3 pieces!\n";
            break;
        }
        if (getValidColumns(board).empty()) {
            cout << "\nRESULT: All 16 cells filled. The game is a DRAW!\n";
            break;
        }

        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
        turn++;
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
