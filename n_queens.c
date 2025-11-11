
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool safe(int board[], int row, int col, int N) {
    for (int i = 0; i < row; i++) {
        int c = board[i];
        if (c == col || abs(c - col) == abs(i - row)) return false;
    }
    return true;
}

void printBoard(int board[], int N) {
    for (int i=0;i<N;i++) {
        for (int j=0;j<N;j++) {
            if (board[i]==j) printf("Q ");
            else printf(". ");
        }
        printf("\\n");
    }
    printf("\\n");
}

void solveNQUtil(int board[], int row, int N, int *count) {
    if (row == N) {
        (*count)++;
        printf("Solution %d:\\n", *count);
        printBoard(board, N);
        return;
    }
    for (int col = 0; col < N; col++) {
        if (safe(board, row, col, N)) {
            board[row] = col;
            solveNQUtil(board, row+1, N, count);
        }
    }
}

void solveNQ(int N) {
    int *board = malloc(N * sizeof(int));
    int count = 0;
    solveNQUtil(board, 0, N, &count);
    if (count == 0) printf("No solutions found\\n");
    free(board);
}

int main() {
    int N = 4;
    solveNQ(N);
    return 0;
}
