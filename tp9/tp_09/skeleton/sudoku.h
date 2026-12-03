#ifndef _SUDOKU_H_
#define _SUDOKU_H_

#include "board.h"
#include <stdbool.h>
#include <stdio.h>

/**
 * Résout le sudoku
 *
 * @param board La grille de départ
 * @return 0 si le sudoku est complété, 1 sinon
 */
int sudoku_solve(int board[SIZE][SIZE]);
#endif
