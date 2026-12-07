// Problem 14: Intelligent Tic-Tac-Toe Game
// Algorithm: Minimax with Alpha-Beta Pruning (AI vs AI Demo Mode)

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

void printBoard(const vector<vector<char>>& b) {
    for (int r = 0; r < 3; ++r) {
        cout << " " << b[r][0] << " | " << b[r][1] << " | " << b[r][2] << "\n";
        if (r < 2) cout << "---+---+---\n";
    }
}

char checkStatus(const vector<vector<char>>& b) {
    for (int i = 0; i < 3; ++i) {
        if (b[i][0] != ' ' && b[i][0] == b[i][1] && b[i][1] == b[i][2]) return b[i][0];
        if (b[0][i] != ' ' && b[0][i] == b[1][i] && b[1][i] == b[2][i]) return b[0][i];
    }
    if (b[0][0] != ' ' && b[0][0] == b[1][1] && b[1][1] == b[2][2]) return b[0][0];
    if (b[0][2] != ' ' && b[0][2] == b[1][1] && b[1][1] == b[2][0]) return b[0][2];
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (b[r][c] == ' ') return '?';
    return 'D';
}

int alphabeta(vector<vector<char>>& b, int depth, int alpha, int beta, bool isMax) {
    char st = checkStatus(b);
    if (st == 'X') return 10 - depth;
    if (st == 'O') return depth - 10;
    if (st == 'D') return 0;

    if (isMax) {
        int val = -1000;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (b[r][c] == ' ') {
                    b[r][c] = 'X';
                    val = max(val, alphabeta(b, depth + 1, alpha, beta, false));
                    b[r][c] = ' ';
                    alpha = max(alpha, val);
                    if (alpha >= beta) return val;
                }
            }
        }
        return val;
    } else {
        int val = 1000;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (b[r][c] == ' ') {
                    b[r][c] = 'O';
                    val = min(val, alphabeta(b, depth + 1, alpha, beta, true));
                    b[r][c] = ' ';
                    beta = min(beta, val);
                    if (alpha >= beta) return val;
                }
            }
        }
        return val;
    }
}

pair<int, int> bestMove(vector<vector<char>>& b, bool isMax, int& outScore) {
    outScore = isMax ? -1000 : 1000;
    pair<int, int> best = {-1, -1};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (b[r][c] == ' ') {
                b[r][c] = isMax ? 'X' : 'O';
                int sc = alphabeta(b, 0, -1000, 1000, !isMax);
                b[r][c] = ' ';
                if ((isMax && sc > outScore) || (!isMax && sc < outScore)) {
                    outScore = sc;
                    best = {r, c};
                }
            }
        }
    }
    return best;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 14: Intelligent Tic-Tac-Toe (Minimax Demo)\n";
    cout << "====================================================\n\n";

    vector<vector<char>> board(3, vector<char>(3, ' '));
    char turn = 'X';
    int moveNum = 1;

    while (true) {
        int score = 0;
        auto [r, c] = bestMove(board, turn == 'X', score);
        board[r][c] = turn;
        cout << "Move " << moveNum++ << " | AI '" << turn << "' plays (" << r << "," << c
             << ") [score=" << score << "]:\n";
        printBoard(board);
        cout << "\n";

        char st = checkStatus(board);
        if (st != '?') {
            if (st == 'D') cout << "RESULT: Game ended in a DRAW (optimal Minimax play).\n";
            else cout << "RESULT: Player '" << st << "' WINS!\n";
            break;
        }
        turn = (turn == 'X') ? 'O' : 'X';
    }
    return 0;
}
