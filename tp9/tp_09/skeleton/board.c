#include "board.h"
#include "sudoku.h"
#include <stdlib.h>
#include <stdio.h>





int board_findEmpty(int board[SIZE][SIZE], int * line, int * column) {

    for(int i=0; i<SIZE; i++){

        for(int k=0; k<SIZE; k++){

            if(board[i][k]==0){

                *line = i;
                *column =k;

                //printf("Line %d column:%d\n",i,k );

                return 0;

            }
        }
    }

	return 1;
}

void board_print(int board[SIZE][SIZE]) {
    //printf("\033[s");
    //printf(" ");
    for(int i=0; i<SIZE; i++){

        for(int k=0; k<SIZE; k++){

            printf(" %d", board[i][k]);
            //fflush(stdout);

        }

        printf("\n");



        //fflush(stdout);

    }
    //printf("#");

    //printf("\r");
    //printf("\033[17D");
    //fflush(stdout);
}
