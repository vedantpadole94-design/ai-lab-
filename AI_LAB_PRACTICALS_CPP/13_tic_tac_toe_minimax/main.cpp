// Practical No: 13
// Practical Title: Intelligent Tic-Tac-Toe using Minimax Algorithm
// Algorithm Used: Minimax Algorithm
// Objective: Implement a Human vs AI Tic-Tac-Toe game where the AI uses Minimax to select the best move.

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

const char HUMAN = 'X';
const char AI = 'O';
const char EMPTY = ' ';

void printBoard(const vector<vector<char>>& b) {
    for (int r = 0; r < 3; ++r) {
        cout << " " << b[r][0] << " | " << b[r][1] << " | " << b[r][2] << "\n";
        if (r < 2) cout << "---+---+---\n";
    }
}

char checkStatus(const vector<vector<char>>& b) {
    for (int i = 0; i < 3; ++i) {
        if (b[i][0] != EMPTY && b[i][0] == b[i][1] && b[i][1] == b[i][2]) return b[i][0];
        if (b[0][i] != EMPTY && b[0][i] == b[1][i] && b[1][i] == b[2][i]) return b[0][i];
    }
    if (b[0][0] != EMPTY && b[0][0] == b[1][1] && b[1][1] == b[2][2]) return b[0][0];
    if (b[0][2] != EMPTY && b[0][2] == b[1][1] && b[1][1] == b[2][0]) return b[0][2];

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (b[r][c] == EMPTY) return '?'; // Game ongoing
        }
    }
    return 'D'; // Draw
}

int minimax(vector<vector<char>>& b, int depth, bool isMax) {
    char status = checkStatus(b);
    if (status == AI) return 10 - depth;
    if (status == HUMAN) return depth - 10;
    if (status == 'D') return 0;

    if (isMax) {
        int best = -1000;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (b[r][c] == EMPTY) {
                    b[r][c] = AI;
                    best = max(best, minimax(b, depth + 1, false));
                    b[r][c] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (b[r][c] == EMPTY) {
                    b[r][c] = HUMAN;
                    best = min(best, minimax(b, depth + 1, true));
                    b[r][c] = EMPTY;
                }
            }
        }
        return best;
    }
}

pair<int, int> findBestMove(vector<vector<char>>& b, int& bestScore) {
    bestScore = -1000;
    pair<int, int> bestMove = {-1, -1};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (b[r][c] == EMPTY) {
                b[r][c] = AI;
                int score = minimax(b, 0, false);
                b[r][c] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = {r, c};
                }
            }
        }
    }
    return bestMove;
}

int main(int argc, char* argv[]) {
    cout << "========================================\n";
    cout << "PRACTICAL 13\n";
    cout << "INTELLIGENT TIC-TAC-TOE (MINIMAX)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Minimax (Human 'X' vs AI 'O')\n\n";

    bool interactive = (argc > 1 && string(argv[1]) == "--play");
    vector<vector<char>> board(3, vector<char>(3, EMPTY));
    vector<pair<int, int>> demoHuman = {{0, 0}, {0, 2}, {2, 1}, {1, 0}, {2, 2}};
    int demoIdx = 0;

    if (!interactive) {
        cout << "Running automated demonstration (Tip: use './program --play' for live interactive mode).\n\n";
    }

    char turn = HUMAN;
    while (true) {
        if (turn == HUMAN) {
            int r = -1, c = -1;
            if (interactive) {
                while (true) {
                    cout << "\nYour move ('X'), enter row and col (0-2 0-2): ";
                    if (cin >> r >> c && r >= 0 && r < 3 && c >= 0 && c < 3 && board[r][c] == EMPTY) break;
                    cout << "Invalid or occupied cell. Try again.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
            } else {
                while (demoIdx < static_cast<int>(demoHuman.size())) {
                    auto cand = demoHuman[demoIdx++];
                    if (board[cand.first][cand.second] == EMPTY) {
                        r = cand.first;
                        c = cand.second;
                        break;
                    }
                }
                if (r == -1) {
                    for (int i = 0; i < 3 && r == -1; ++i)
                        for (int j = 0; j < 3; ++j)
                            if (board[i][j] == EMPTY) { r = i; c = j; break; }
                }
                cout << "Human ('X') plays at (" << r << ", " << c << "):\n";
            }
            board[r][c] = HUMAN;
        } else {
            int score = 0;
            pair<int, int> move = findBestMove(board, score);
            board[move.first][move.second] = AI;
            cout << "AI ('O' - Minimax) plays at (" << move.first << ", " << move.second
                 << ") [Minimax score=" << score << "]:\n";
        }

        printBoard(board);
        cout << "\n";

        char status = checkStatus(board);
        if (status != '?') {
            if (status == 'D') {
                cout << "RESULT: Game ended in a DRAW (optimal Minimax play).\n";
            } else {
                cout << "RESULT: Player '" << status << "' WINS!\n";
            }
            break;
        }
        turn = (turn == HUMAN) ? AI : HUMAN;
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
