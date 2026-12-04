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

    for (size_t i1=0; i1<xx-1; i1++) {
        for (size_t j1=0; j1<yy-1; j1++) {
            if (board[i1][j1]=='#'){
                point p1 = {i1, j1};
                for (size_t i2=i1+1; i2<xx; i2++) {
                    for (size_t j2=j1+1; j2<yy; j2++) {
                        if (board[i2][j2]=='#') {
                            point p2 = {i2, j2};

                            vec v1 {p2.x-p1.x, p2.y-p1.y};
                            vec v1_inverted {v1.y, -v1.x};

                            point p3 = {p1.x+v1_inverted.x, p1.y+v1_inverted.y};
                            point p4 = {p2.x+v1_inverted.x, p2.y+v1_inverted.y};
                            
                            if (check_tree(board, p3) && check_tree(board, p4))
                                count++;
                        }
                    }
                }
            }
        }
    }




    cout << "Square count: " << count << endl;
    return EXIT_SUCCESS;
}