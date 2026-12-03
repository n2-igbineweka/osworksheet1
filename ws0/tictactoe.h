#ifndef TICTACTOE_H
#define TICTACTOE_H

void init_board(char *board, int size);
void print_board(const char *board);
int place_mark(char *board, int pos, char mark);
char check_winner(const char *board);
int is_board_full(const char *board);

#endif