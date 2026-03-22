#include "stdio.h"
#include "stdbool.h"

#define DIMENSIONS 4


void print_matrix(int len, int matrix[len][len]){
    printf("\n");
    for(int i = 0; i < len; i++){
        for(int j = 0; j < len; j++){
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void print_arr(int len, int *arr){
    for(int i = 0; i < len; i++){
        printf("(%d, %d)", arr[i], i);
    }
    printf("\n");
}


bool is_valid(int len, int matrix[len][len], int target){
    if(target >= len)
        return false;
    printf("Length: %d %d", len, target);
    int *row = (int *) &matrix[target];
    for(int i = 0; i < len; i++){
        int search_x = row[i];
        int search_y = matrix[i][target];

        for(int j = 0; j < len; j++){
            printf("[(x: %d, y: %d) - (x: %d, y: %d)]  \n", search_x, search_y, row[j], matrix[j][target]);
            if((row[j] == search_x && i != j && row[j] != 0) || (matrix[j][target] == search_y && i != j && matrix[j][target] != 0))
                return false;
        }
    }

    return true;
}

void sudoku(int len, int matrix[len][len], int step_x, int step_y){
    if(step_x >= len || step_y >= len)
        return;

    printf("\n -- MATRIX[%d][%d] = %d --\n", step_x, step_y, matrix[step_x][step_y]);

    for(int i = step_x; i < len; i++){
        int *row = (int *) &matrix[i];
        for(int j = step_y; j < len; j++){
            printf("\n -- MATRIX[%d][%d] = %d -- ", i, j, matrix[i][j]);

            if(row[j] == 0){
                int save_state = row[j];
                bool validity;
                while(row[j] < DIMENSIONS){
                    row[j]++;
                    validity = is_valid(len, matrix, j);
                    printf("This row will be changed -- Is Valid(%d): %d\n", row[j], validity);
                    if(validity){
                        sudoku(len, matrix, step_x, ++j);
                        if(!(validity = is_valid(len, matrix, j)));
                            row[j] = save_state;
                        sudoku(len, matrix, ++i, 0);
                        if(!(validity = is_valid(len, matrix, j)));
                            row[j] = save_state;
                    }
                    else {
                        printf("\nIllegal move trying next\n");
                        print_matrix(len, matrix);
                    }
                    
                }
            
                if(!validity){
                    printf("\nAll moves exausted %d\n", row[j]);
                    row[j] = save_state;
                    print_matrix(len, matrix);
                    return;
                }
                else
                    printf("\n -- NEW VALUE[%d][%d] = %d -- ", i, j, matrix[i][j]);

                printf("\n");
            }
            else {
                printf("\nThis position can not be changed; skipping\n");
                sudoku(len, matrix, step_x, ++j);
                sudoku(len, matrix, ++i, 0);
                break;
            }
                
        }
    } 
}

int main(){
    int matrix [DIMENSIONS][DIMENSIONS] = {
        {0, 2, 4, 0},
        {1, 0, 0, 3},
        {4, 0, 0, 2},
        {0, 1, 3, 0}
    };

    int len = sizeof(matrix) / sizeof(matrix[0]);

    sudoku(len, matrix, 0, 0);

    printf("\n----------------------------------------------\nFinal answer: \n");
    print_matrix(len, matrix);

    printf("aa");
    return 0;
}