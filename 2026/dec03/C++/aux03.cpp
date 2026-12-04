#include "dec03.hpp"

bool parse_input(vector<vector<char>> &board) {
    ifstream file("../input.txt");
    if (!file) return false;

    string sline;
    while (getline(file, sline)) {
        vector<char> line;
        for (char c : sline) {
            line.push_back(c);
        }
        board.push_back(line);
    }
    return true;
}

bool check_rectangle_for_trees(const vector<vector<char>> &board, const point &diag1, const point &diag2) {
    size_t x1=diag1.x, y1=diag1.y, x2=diag2.x, y2=diag2.y;
    return board[x1][y1]=='#' && board[x1][y2]=='#' && board[x2][y1]=='#' && board[x2][y2]=='#';
}

bool check_tree(const vector<vector<char>> &board, const point &p) {
    size_t xx = board.size();
    size_t yy = board[0].size();
    return 0<=p.x && p.x < xx && 0<=p.y && p.y < yy && board[p.x][p.y]=='#';
}