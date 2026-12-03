#include <stdio.h>
#include "tictactoe.h"

int main(void) {
    char board[9];
    init_board(board, 9);

    char current_player = 'X';
    char winner = ' ';

    while (winner == ' ' && !is_board_full(board)) {
        int move = 0;
        print_board(board);
        printf("Player %c, choose a square (1-9): ", current_player);
        if (scanf("%d", &move) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        if (!place_mark(board, move, current_player)) {
            printf("Square taken or out of range. Try again.\n");
            continue;
        }
        winner = check_winner(board);
        if (winner == ' ') {
            current_player = (current_player == 'X') ? 'O' : 'X';
        }
    }

    print_board(board);
    if (winner == 'X' || winner == 'O') {
        printf("Player %c wins!\n", winner);
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}