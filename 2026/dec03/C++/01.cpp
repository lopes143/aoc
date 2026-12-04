#include "dec03.hpp"

int main() {
    vector<vector<char>> board;
    if (!parse_input(board)) return EXIT_FAILURE;

    size_t xx = board.size();
    size_t yy = board[0].size();
    u_int32_t count = 0;

    for (size_t i=0; i<xx-1; i++) {
        for (size_t j=0; j<yy-1; j++) {
            point diag1 = {i, j};
            size_t max_square_side = min(xx-i, yy-j);
            for (size_t k=1; k<max_square_side; k++) {
                point diag2 = {i+k, j+k};
                if (check_rectangle_for_trees(board, diag1, diag2))
                    count++;
            }
        }
    }

    cout << "Square count: " << count << endl;
    return EXIT_SUCCESS;
}