#include "frame_buffer.h"
#include "io.h"

#define FB_ADDRESS 0x000B8000
#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

#define FB_ROWS 25
#define FB_COLS 80

static char *fb = (char *) FB_ADDRESS;
static u16int cursor_pos = 0;

void fb_write_cell(u32int i, char c, u8int fg, u8int bg) {
    fb[i * 2] = c;
    fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_move_cursor(u16int pos) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,    ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    pos & 0x00FF);
    cursor_pos = pos;
}

static void fb_scroll(void) {
    if (cursor_pos >= FB_ROWS * FB_COLS) {
        for (u32int i = 0; i < (FB_ROWS - 1) * FB_COLS; i++) {
            fb[i * 2] = fb[(i + FB_COLS) * 2];
            fb[i * 2 + 1] = fb[(i + FB_COLS) * 2 + 1];
        }
        for (u32int i = (FB_ROWS - 1) * FB_COLS; i < FB_ROWS * FB_COLS; i++) {
            fb_write_cell(i, ' ', WHITE, BLACK);
        }
        cursor_pos = (FB_ROWS - 1) * FB_COLS;
    }
}

void fb_newline(void) {
    u16int current_row = cursor_pos / FB_COLS;
    cursor_pos = (current_row + 1) * FB_COLS;
    fb_scroll();
    fb_move_cursor(cursor_pos);
}

void fb_backspace(void) {
    if (cursor_pos > 0) {
        cursor_pos--;
        fb_write_cell(cursor_pos, ' ', WHITE, BLACK);
        fb_move_cursor(cursor_pos);
    }
}

void fb_write_char(char c) {
    if (c == '\n') {
        fb_newline();
        return;
    }
    if (c == '\b') {
        fb_backspace();
        return;
    }
    fb_write_cell(cursor_pos, c, WHITE, BLACK);
    cursor_pos++;
    fb_scroll();
    fb_move_cursor(cursor_pos);
}

void fb_write(char *buf, u32int len) {
    for (u32int i = 0; i < len; i++) {
        fb_write_char(buf[i]);
    }
}

void fb_write_str(const char *str) {
    u32int i = 0;
    while (str[i] != '\0') {
        fb_write_char(str[i]);
        i++;
    }
}

void fb_clear(void) {
    for (u32int i = 0; i < FB_ROWS * FB_COLS; i++) {
        fb_write_cell(i, ' ', WHITE, BLACK);
    }
    fb_move_cursor(0);
}
