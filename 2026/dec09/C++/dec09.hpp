#ifndef AOC26_DEC09
#define AOC26_DEC09

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

enum cell_t {
    CELL_BLK,       //#
    CELL_EMPTY,       //.
    CELL_VERT,      //|
    CELL_HORZ,      //-
    CELL_F,         //F
    CELL_7,         //7
    CELL_L,         //L
    CELL_J,         //J
    CELL_NAN        //outside of board
};

struct action {
    size_t x, y;
    cell_t action;
};

struct board_t {
    vector<vector<cell_t>> board;
    size_t size_x=0, size_y=0;
};

void apply_cell(board_t &board, const size_t x, const size_t y, const cell_t type);
bool parse_input(board_t &board);

#endif