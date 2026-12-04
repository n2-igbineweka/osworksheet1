#ifndef INCLUDE_FRAME_BUFFER_H
#define INCLUDE_FRAME_BUFFER_H

#include "type.h"

void fb_write_cell(u32int i, char c, u8int fg, u8int bg);
void fb_move_cursor(u16int pos);
void fb_write_char(char c);
void fb_write(char *buf, u32int len);
void fb_write_str(const char *str);
void fb_backspace(void);
void fb_newline(void);
void fb_clear(void);

#endif /* INCLUDE_FRAME_BUFFER_H */
