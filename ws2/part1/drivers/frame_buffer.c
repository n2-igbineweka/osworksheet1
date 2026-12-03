#include "frame_buffer.h"

static unsigned short *const FB_ADDR = (unsigned short *)0x000B8000;
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char current_fg = FB_WHITE;
static unsigned char current_bg = FB_BLACK;

static unsigned char make_attr(unsigned char fg, unsigned char bg) {
    return (unsigned char)(((bg & 0x0F) << 4) | (fg & 0x0F));
}

static unsigned short make_cell(char c, unsigned char attr) {
    return (unsigned short)(((unsigned short)attr << 8) | (unsigned char)c);
}

static void scroll_if_needed(void) {
    if (cursor_y < FB_HEIGHT) return;

    unsigned short blank_cell = make_cell(' ', make_attr(current_fg, current_bg));
    for (unsigned short y = 0; y < FB_HEIGHT - 1; y++) {
        for (unsigned short x = 0; x < FB_WIDTH; x++) {
            FB_ADDR[y * FB_WIDTH + x] = FB_ADDR[(y + 1) * FB_WIDTH + x];
        }
    }
    for (unsigned short x = 0; x < FB_WIDTH; x++) {
        FB_ADDR[(FB_HEIGHT - 1) * FB_WIDTH + x] = blank_cell;
    }
    cursor_y = FB_HEIGHT - 1;
}

void fb_move(unsigned short x, unsigned short y) {
    if (x < FB_WIDTH) cursor_x = x;
    if (y < FB_HEIGHT) cursor_y = y;
}

void fb_set_color(unsigned char fg, unsigned char bg) {
    current_fg = fg;
    current_bg = bg;
}

void fb_clear(unsigned char bg) {
    current_bg = bg;
    unsigned short cell = make_cell(' ', make_attr(current_fg, current_bg));
    for (unsigned int i = 0; i < FB_WIDTH * FB_HEIGHT; i++) {
        FB_ADDR[i] = cell;
    }
    cursor_x = 0;
    cursor_y = 0;
}

void fb_write_char(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        scroll_if_needed();
        return;
    }
    if (c == '\r') {
        cursor_x = 0;
        return;
    }
    if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
        } else if (cursor_y > 0) {
            cursor_y--;
            cursor_x = FB_WIDTH - 1;
        }
        FB_ADDR[cursor_y * FB_WIDTH + cursor_x] =
            make_cell(' ', make_attr(current_fg, current_bg));
        return;
    }

    FB_ADDR[cursor_y * FB_WIDTH + cursor_x] =
        make_cell(c, make_attr(current_fg, current_bg));
    cursor_x++;
    if (cursor_x >= FB_WIDTH) {
        cursor_x = 0;
        cursor_y++;
        scroll_if_needed();
    }
}

void fb_write_string(const char *str) {
    if (!str) return;
    for (unsigned int i = 0; str[i] != '\0'; i++) {
        fb_write_char(str[i]);
    }
}

void fb_write_int(int num) {
    char buf[16];
    int i = 0;

    if (num == 0) {
        fb_write_char('0');
        return;
    }

    unsigned int uval;
    if (num < 0) {
        fb_write_char('-');
        uval = (unsigned int)(-(num + 1)) + 1U;
    } else {
        uval = (unsigned int)num;
    }

    while (uval > 0 && i < 15) {
        buf[i++] = (char)('0' + (uval % 10U));
        uval /= 10U;
    }
    while (i > 0) {
        fb_write_char(buf[--i]);
    }
}
