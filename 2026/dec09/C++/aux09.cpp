#include "dec09.hpp"

bool parse_input(board_t &board) {
    ifstream file("../input_test.txt");
    if (!file) return false;

    string line;
    while (getline(file, line)) {
        vector<cell_t> v_line;
        for (char c : line) {
            switch (c) {
                case '#':
                    v_line.push_back(CELL_BLK);
                    break;
                case '.':
                    v_line.push_back(CELL_EMPTY);
                    break;
                case '|':
                    v_line.push_back(CELL_VERT);
                    break;
                case '-':
                    v_line.push_back(CELL_HORZ);
                    break;
                case 'F':
                    v_line.push_back(CELL_F);
                    break;
                case '7':
                    v_line.push_back(CELL_7);
                    break;
                case 'L':
                    v_line.push_back(CELL_L);
                    break;
                case 'J':
                    v_line.push_back(CELL_J);
                    break;
                default:
                    return false;
            }
        }
        board.board.push_back(v_line);
    }

    board.size_x = board.board.size();
    board.size_y = board.board[0].size();

    return true;
}