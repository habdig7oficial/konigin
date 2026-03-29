void print_matrix(int len, bool matrix[len][len]){
    printf("[ \n");
    for(int i = 0; i < len; i++){
        printf("{ ");
        for(int j = 0; j < len; j++){
            printf("%d ", matrix[i][j]);
        }
        printf("}\n");
    }
    printf("]\n");
}

void print_arr(int len, bool *arr){
    for(int i = 0; i < len; i++){
        printf("(%d, %d)", arr[i], i);     
    }
    printf("\n");
}
