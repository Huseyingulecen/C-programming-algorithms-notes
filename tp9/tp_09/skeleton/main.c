#include "board.h"
#include "sudoku.h"
#include <stdlib.h>

int main(int argc, char * argv[]) {

	int board_default[SIZE][SIZE] = {
		{0, 0, 0, 0, 3, 0, 0, 0, 5},
		{0, 9, 0, 0, 6, 0, 0, 1, 0},
		{0, 0, 0, 0, 0, 0, 9, 0, 6},
		{0, 0, 4, 1, 0, 7, 0, 0, 0},
		{0, 0, 5, 0, 0, 0, 1, 0, 3},
		{0, 0, 0, 0, 9, 8, 0, 0, 0},
		{0, 0, 6, 0, 7, 0, 0, 3, 0},
		{5, 0, 0, 0, 0, 0, 0, 2, 0},
		{2, 0, 0, 8, 0, 0, 0, 7, 0}
	};

    int height = sizeof(board_default) / sizeof(board_default[0]);
    int width = sizeof(board_default[0]) / sizeof(board_default[0][0]);

    //board_findEmpty(board_default, &height,&width);

    sudoku_solve(board_default);

	return EXIT_SUCCESS;
}
