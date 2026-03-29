#include "stdio.h"
#include "stdbool.h"
#include "stdlib.h"
#include "func.h"
#include "string.h"

#define DIMENSIONS 4

bool is_valid(int len, bool board[len][len], int row, int col){
    int i = 0, j;

    for(; i < col; i++)
        if(board[row][i] == true)
            return false;

    for(i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if(board[i][j] == true)
            return false;

    for(i = row, j = col; i < len && j >= 0; i++, j--)
        if(board[i][j] == true)
            return false;

    return true;
}

bool answer(int len, bool board[len][len], int col){
    if(col == len){
        printf("\n -- Ended --\n");
        print_matrix(DIMENSIONS, board);
        printf("-------\n");
        return true;
    }
    print_matrix(len, board);
    for(int i = 0; i < len; i++){
        if(is_valid(len, board, i, col)){
            board[i][col] = true;
            bool is_solved = answer(len, board, col + 1);
            if(is_solved)
                return true;
            board[i][col] = false;
        }
    }
    return false;
}

int main(){
    int len = DIMENSIONS * DIMENSIONS;
    bool board[DIMENSIONS][DIMENSIONS];

    memset(board, false, sizeof(board));

    print_matrix(DIMENSIONS, board);

    answer(DIMENSIONS, board, 0);

    printf("%d\n", len);
    return 0;
}