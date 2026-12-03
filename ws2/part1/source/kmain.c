#include "../drivers/frame_buffer.h"

int sum_of_three(int a, int b, int c) {
    return a + b + c;
}

int multiply_two(int a, int b) {
    return a * b;
}

int largest_of_three(int a, int b, int c) {
    int largest = a;
    if (b > largest) largest = b;
    if (c > largest) largest = c;
    return largest;
}

void kmain(void) {
    int r1 = sum_of_three(10, 20, 30);
    int r2 = multiply_two(6, 7);
    int r3 = largest_of_three(4, 9, 2);

    fb_clear(FB_BLACK);
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_move(2, 1);
    fb_write_string("TinyOS Framebuffer & C Kernel\n\n");

    fb_set_color(FB_WHITE, FB_BLACK);
    fb_move(2, 3);
    fb_write_string("sum_of_three(10, 20, 30) = ");
    fb_write_int(r1);
    fb_write_char('\n');

    fb_move(2, 4);
    fb_write_string("multiply_two(6, 7) = ");
    fb_write_int(r2);
    fb_write_char('\n');

    fb_move(2, 5);
    fb_write_string("largest_of_three(4, 9, 2) = ");
    fb_write_int(r3);
    fb_write_char('\n');

    if (r1 == 60 && r2 == 42 && r3 == 9) {
        fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
        fb_move(2, 7);
        fb_write_string("TESTS PASSED: 0x600DCAFE\n");
        __asm__ volatile("movl $0x600DCAFE, %%eax" : : : "eax");
    } else {
        fb_set_color(FB_LIGHT_RED, FB_BLACK);
        fb_move(2, 7);
        fb_write_string("TESTS FAILED\n");
    }
}
