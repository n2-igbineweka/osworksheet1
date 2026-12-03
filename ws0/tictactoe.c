#include <stdio.h>
#include "tictactoe.h"

void init_board(char *board, int size) {
    if (board == NULL || size <= 0) return;
    for (int i = 0; i < size; i++) {
        *(board + i) = (char)('1' + i);
    }
}

void print_board(const char *board) {
    if (board == NULL) return;
    printf("\n");
    for (int r = 0; r < 3; r++) {
        int row_offset = r * 3;
        printf(" %c | %c | %c \n",
               *(board + row_offset),
               *(board + row_offset + 1),
               *(board + row_offset + 2));
        if (r < 2) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int place_mark(char *board, int pos, char mark) {
    if (board == NULL || pos < 1 || pos > 9) return 0;
    char *cell = board + (pos - 1);
    if (*cell == 'X' || *cell == 'O') {
        return 0;
    }
    *cell = mark;
    return 1;
}

char check_winner(const char *board) {
    if (board == NULL) return ' ';
    const int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };
    for (int i = 0; i < 8; i++) {
        char a = *(board + lines[i][0]);
        char b = *(board + lines[i][1]);
        char c = *(board + lines[i][2]);
        if (a == b && b == c) {
            return a;
        }
    }
    return ' ';
}

int is_board_full(const char *board) {
    if (board == NULL) return 1;
    for (int i = 0; i < 9; i++) {
        char cell = *(board + i);
        if (cell != 'X' && cell != 'O') {
            return 0;
        }
    }
    return 1;
}