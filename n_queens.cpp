#include <iostream>
#include <vector>
#include <string>
using namespace std;

class NQueens {
private:
    vector<vector<string>> solutions;
    
    bool isSafe(vector<string>& board, int row, int col, int n) {
        // Check column
        for (int i = 0; i < row; i++) {
            if (board[i][col] == 'Q') return false;
        }
        
        // Check upper left diagonal
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
            if (board[i][j] == 'Q') return false;
        }
        
        // Check upper right diagonal
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++) {
            if (board[i][j] == 'Q') return false;
        }
        
        return true;
    }
    
    void solve(vector<string>& board, int row, int n) {
        if (row == n) {
            solutions.push_back(board);
            return;
        }
        
        for (int col = 0; col < n; col++) {
            if (isSafe(board, row, col, n)) {
                board[row][col] = 'Q';
                solve(board, row + 1, n);
                board[row][col] = '.';  // Backtrack
            }
        }
    }
    
public:
    vector<vector<string>> solveNQueens(int n) {
        solutions.clear();
        vector<string> board(n, string(n, '.'));
        solve(board, 0, n);
        return solutions;
    }
    
    void printSolutions(const vector<vector<string>>& sols) {
        cout << "Total solutions: " << sols.size() << endl << endl;
        for (int s = 0; s < sols.size(); s++) {
            cout << "Solution " << (s + 1) << ":" << endl;
            for (const string& row : sols[s]) {
                cout << row << endl;
            }
            cout << endl;
        }
    }
};

int main() {
    NQueens solver;
    int n = 4;
    vector<vector<string>> solutions = solver.solveNQueens(n);
    solver.printSolutions(solutions);
    return 0;
}
