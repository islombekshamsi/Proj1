/**
 * File Name: proj1.cpp
 * Your Name: Islombek Shamsiev
 * Academic Integrity Statement: I certify that, while others may have assisted me in brain storming, debugging and validating this program,
 * the program itself is my own work. I understand that submitting code which is the work of other individuals is a violation 
 * of the course Academic Integrity Policy and may result in a zero credit for the assignment, 
 * or course failure and a report to the Academic Dishonesty Board. I also understand that if I knowingly 
 * give my original work to another individual that it could also result in a zero credit for the assignment, 
 * or course failure and a report to the Academic Dishonesty Board. 
 * Your PSU user ID: ibs5210
 * description: This program implements two programming challenges in C++.
 *   part a - generates all well-formed (balanced) parentheses combinations
 *            for a given n pairs using recursive backtracking.
 *   part b - captures all 'O' regions on a 2D board that are completely
 *            surrounded by 'X's by using BFS from edge-connected 'O' cells
 *            to mark safe regions, then flipping all remaining 'O's to 'X's.
 *            The board is read from input.txt.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

// part a
/**
 * recursivlely builds all well-formed parentheses strings of length 2*n.
 * open  = number of '(' placed so far
 * close = number of ')' placed so far
 * invariant: close <= open <= n
 */
void generateParentheses(const string& current, int open, int close, int n,
vector<string>& result) {
    if ((int)current.length() == 2 * n) {
        result.push_back(current);
        return;
    }
    if (open < n) {
        generateParentheses(current + "(", open + 1, close, n, result);
    }
    if (close < open) {
        generateParentheses(current + ")", open, close + 1, n, result);
    }
}

void partA() {
    int n;
    cout << "Enter number of parentheses pairs (n): ";
    cin >> n;

    cout << "\nAll well-formed parentheses combinations for n = " << n << ":\n";
    vector<string> result;
    generateParentheses("", 0, 0, n, result);
    for (const string& s : result) {
        cout << s << "\n";
    }
    cout << "\n";
}

// part b

/**
 * BFS from cell (r, c) to mark all 'O' cells reachable from the board
 * edge as "safe" (i.e., not surrounded by 'X's).
 */
void bfs(vector<vector<char>>& board, int r, int c, int n,
         vector<vector<bool>>& safe) {
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    queue<pair<int, int>> q;
    q.push({r, c});
    safe[r][c] = true;

    while (!q.empty()) {
        auto [row, col] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = row + dr[d];
            int nc = col + dc[d];
            if (nr >= 0 && nr < n && nc >= 0 && nc < n &&
                !safe[nr][nc] && board[nr][nc] == 'O') {
                safe[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }
}

void partB() {
    ifstream inFile("input.txt");
    if (!inFile) {
        cerr << "Error: Could not open input.txt\n";
        return;
    }

    int n;
    inFile >> n;

    vector<vector<char>> board(n, vector<char>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inFile >> board[i][j];
        }
    }
    inFile.close();

    // track which 'O' cells are reachable from the edge (safe from capture)
    vector<vector<bool>> safe(n, vector<bool>(n, false));

    // seed BFS from every 'O' on the left and right borders
    for (int i = 0; i < n; i++) {
        if (board[i][0] == 'O' && !safe[i][0])     bfs(board, i, 0,   n, safe);
        if (board[i][n-1] == 'O' && !safe[i][n-1]) bfs(board, i, n-1, n, safe);
    }
    // seed BFS from every 'O' on the top and bottom borders
    for (int j = 0; j < n; j++) {
        if (board[0][j] == 'O' && !safe[0][j])     bfs(board, 0,   j, n, safe);
        if (board[n-1][j] == 'O' && !safe[n-1][j]) bfs(board, n-1, j, n, safe);
    }

    // flip all non-safe 'O' cells to 'X' (they are fully surrounded)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == 'O' && !safe[i][j]) {
                board[i][j] = 'X';
            }
        }
    }

    // print the resulting board
    cout << "Part B: Captured Regions Result:\n";
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j > 0) cout << " ";
            cout << board[i][j];
        }
        cout << "\n";
    }
}

// main

int main() {
    cout << "part a:\n";
    partA();

    cout << "part b:\n";
    partB();

    return 0;
}

/*
 * sample output:
 *
 * part a:
 * Enter number of parentheses pairs (n): 3
 *
 * All well-formed parentheses combinations for n = 3:
 * ((()))
 * (()())
 * (())()
 * ()(())
 * ()()()
 *
 * part b:
 * Part B: Captured Regions Result:
 * 6
 * X X X X X O
 * X X X X X X
 * X X X X X X
 * X X X X X X
 * X X X X O O
 * X X X X X X
 */
