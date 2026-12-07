// Problem 02: 4x4 Connect-3 Game
// Algorithm: Minimax with Alpha-Beta Pruning (Depth Limit 6)

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

const int ROWS = 4;
const int COLS = 4;

void printBoard(const vector<vector<char>>& b) {
    cout << "  0 1 2 3\n  -------\n";
    for (int r = 0; r < ROWS; ++r) {
        cout << "| ";
        for (int c = 0; c < COLS; ++c) cout << b[r][c] << ' ';
        cout << "|\n";
    }
    cout << "  -------\n";
}

int dropPiece(vector<vector<char>>& b, int col, char p) {
    for (int r = ROWS - 1; r >= 0; --r) {
        if (b[r][col] == '.') { b[r][col] = p; return r; }
    }
    return -1;
}

bool checkWin(const vector<vector<char>>& b, char p) {
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c <= COLS - 3; ++c)
            if (b[r][c] == p && b[r][c + 1] == p && b[r][c + 2] == p) return true;
    for (int c = 0; c < COLS; ++c)
        for (int r = 0; r <= ROWS - 3; ++r)
            if (b[r][c] == p && b[r + 1][c] == p && b[r + 2][c] == p) return true;
    for (int r = 0; r <= ROWS - 3; ++r)
        for (int c = 0; c <= COLS - 3; ++c)
            if (b[r][c] == p && b[r + 1][c + 1] == p && b[r + 2][c + 2] == p) return true;
    for (int r = 2; r < ROWS; ++r)
        for (int c = 0; c <= COLS - 3; ++c)
            if (b[r][c] == p && b[r - 1][c + 1] == p && b[r - 2][c + 2] == p) return true;
    return false;
}

vector<int> validCols(const vector<vector<char>>& b) {
    vector<int> cols;
    for (int c = 0; c < COLS; ++c) if (b[0][c] == '.') cols.push_back(c);
    return cols;
}

int evalWindow(char a, char b, char c) {
    int x = (a == 'X') + (b == 'X') + (c == 'X');
    int o = (a == 'O') + (b == 'O') + (c == 'O');
    int e = (a == '.') + (b == '.') + (c == '.');
    if (x == 2 && e == 1) return 5;
    if (o == 2 && e == 1) return -5;
    return 0;
}

int evaluate(const vector<vector<char>>& b) {
    int s = 0;
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c <= COLS - 3; ++c) s += evalWindow(b[r][c], b[r][c + 1], b[r][c + 2]);
    for (int c = 0; c < COLS; ++c)
        for (int r = 0; r <= ROWS - 3; ++r) s += evalWindow(b[r][c], b[r + 1][c], b[r + 2][c]);
    for (int r = 0; r <= ROWS - 3; ++r)
        for (int c = 0; c <= COLS - 3; ++c) s += evalWindow(b[r][c], b[r + 1][c + 1], b[r + 2][c + 2]);
    for (int r = 2; r < ROWS; ++r)
        for (int c = 0; c <= COLS - 3; ++c) s += evalWindow(b[r][c], b[r - 1][c + 1], b[r - 2][c + 2]);
    return s;
}

pair<int, int> alphabeta(vector<vector<char>>& b, int depth, int alpha, int beta, bool isMax) {
    if (checkWin(b, 'X')) return {1000 + depth, -1};
    if (checkWin(b, 'O')) return {-1000 - depth, -1};
    vector<int> cols = validCols(b);
    if (cols.empty()) return {0, -1};
    if (depth == 0) return {evaluate(b), -1};

    int bestCol = cols[0];
    if (isMax) {
        int val = -100000;
        for (int c : cols) {
            int r = dropPiece(b, c, 'X');
            int sc = alphabeta(b, depth - 1, alpha, beta, false).first;
            b[r][c] = '.';
            if (sc > val) { val = sc; bestCol = c; }
            alpha = max(alpha, val);
            if (alpha >= beta) break;
        }
        return {val, bestCol};
    } else {
        int val = 100000;
        for (int c : cols) {
            int r = dropPiece(b, c, 'O');
            int sc = alphabeta(b, depth - 1, alpha, beta, true).first;
            b[r][c] = '.';
            if (sc < val) { val = sc; bestCol = c; }
            beta = min(beta, val);
            if (alpha >= beta) break;
        }
        return {val, bestCol};
    }
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 02: 4x4 Connect-3 (Minimax Alpha-Beta Demo)\n";
    cout << "====================================================\n\n";

    vector<vector<char>> board(ROWS, vector<char>(COLS, '.'));
    printBoard(board);

    char turn = 'X';
    int moveNum = 1;
    while (true) {
        bool isMax = (turn == 'X');
        auto [score, col] = alphabeta(board, 6, -100000, 100000, isMax);
        dropPiece(board, col, turn);
        cout << "\nMove " << moveNum++ << " | AI '" << turn << "' drops in column " << col
             << " (Alpha-Beta eval = " << score << "):\n";
        printBoard(board);

        if (checkWin(board, turn)) {
            cout << "\nWINNER: Player '" << turn << "' aligned 3 pieces!\n";
            break;
        }
        if (validCols(board).empty()) {
            cout << "\nRESULT: All 16 cells filled. Game is a DRAW!\n";
            break;
        }
        turn = (turn == 'X') ? 'O' : 'X';
    }
    return 0;
}
