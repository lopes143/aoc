#include "dec09.hpp"

/*    CELL_BLK,       //#
    CELL_EMPTY,       //.
    CELL_VERT,      //|
    CELL_HORZ,      //-
    CELL_F,         //F
    CELL_7,         //7
    CELL_L,         //L
    CELL_J,         //J
    CELL_NAN        //outside of board*/

//TODO apply_cell()


int main() {
    board_t board;
    if (!parse_input(board)) return EXIT_FAILURE;

    //before forward cheching, apply corners
    apply_cell(board, 0, 0, CELL_F);
    apply_cell(board, 0, board.size_y-1, CELL_7);
    apply_cell(board, board.size_x-1, 0, CELL_L);
    apply_cell(board, board.size_x-1, board.size_y-1, CELL_J);

    bool applied = true;
    while (applied) {
        applied = false;
        for (size_t i=0; i<board.size_x; i++) {
            for (size_t j=0; j<board.size_y; j++) {
                if (board.board[i][j]!=CELL_EMPTY) {
                    
                    
                }
            }
        }
    }







    return EXIT_SUCCESS;
}