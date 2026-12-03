#ifndef _BOARD_H_
#define _BOARD_H_

#define SIZE 9

/**
 * Trouve la prochaine case vide.
 *
 * @param board La grille
 * @param line Le numéro de la ligne de la case vide
 * @param column Le numéro de la colonne de la case vide
 * @return 0 s’il y a encore une case vide, 1 sinon
 */
int board_findEmpty(int board[SIZE][SIZE], int * line, int * column);
/**
 * Affiche la grille
 *
 * @param board La grille
 */
void board_print(int board[SIZE][SIZE]);

#endif
