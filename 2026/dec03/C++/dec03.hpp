#ifndef AOC26_DEC03
#define AOC26_DEC03

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct point {
    size_t x, y;
};

struct vec {
    ssize_t x, y;
};

bool parse_input(vector<vector<char>> &board);

bool check_rectangle_for_trees(const vector<vector<char>> &board, const point &diag1, const point &diag2);

bool check_tree(const vector<vector<char>> &board, const point &p);

#endif