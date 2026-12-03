#include "sudoku.h"
#include <stdlib.h>
#include "board.h"
#include <unistd.h>



void waitForMs(unsigned int ms) {

    // Convert milliseconds to microseconds
    usleep(ms * 1000);

}

bool sudoku_isPositionValid(
	int board[SIZE][SIZE],
	int line, int column,
	int value) {

	int stard_line =-1;
	int stard_column =-1;


	//check line
	for(int i=0; i<SIZE; i++){

	    if(board[i][column]==value){

	        return false;
	    }
	}

	//check column

	for(int i=0; i<SIZE; i++){

	    if(board[line][i]==value){

	        return false;
	    }
	}

	//check sous-carré 3x*

	stard_line = line - (line%3);

	stard_column = column - (column%3);
	//printf("Test column: %d, line: %d stard_column:%d stard_line:%d\n",column,line,stard_column, stard_line);

	for(int i=0; i<3; i++){

	    for(int k=0; k<3; k++){

	        if(board[stard_line+i][stard_column+k]== value){

	            return false;

	        }
	    }
	}

	return true;
}

int sudoku_solve(int board[SIZE][SIZE]) {

	int line1=0;
	int column1=0;

	if (column1 == 9) {
            line1++;
            column1 = 0;
        }
    if(board_findEmpty(board,&line1, &column1 )== 0){

        for(int i=1; i<=9; i++){
            //printf("Test &line : %d, &column1: %d, i:%d\n", line1,column1,i);

            if(sudoku_isPositionValid(board,line1,column1,i)){

                //printf("test1\n");
                board[line1][column1]=i;
                board_print(board);
                printf("\033[9A");
                waitForMs(100);
                if(sudoku_solve(board)){
                    //printf("test2\n");
                    return 1;
                }
                board[line1][column1]=0;

            }

        }
    }else {


        board_print(board);
        return 1;

    }




	return 0;
}
