#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "frame_buffer.h"
#include "keyboard.h"
#include "hardware_interrupt_enabler.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33
#define INPUT_BUFFER_SIZE 256

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

static volatile char input_buffer[INPUT_BUFFER_SIZE];
static volatile u32int read_idx = 0;
static volatile u32int write_idx = 0;

static void buffer_push(char c) {
    u32int next_write = (write_idx + 1) % INPUT_BUFFER_SIZE;
    if (next_write != read_idx) {
        input_buffer[write_idx] = c;
        write_idx = next_write;
    }
}

char getc(void) {
    char c = 0;
    disable_hardware_interrupts();
    if (read_idx != write_idx) {
        c = input_buffer[read_idx];
        read_idx = (read_idx + 1) % INPUT_BUFFER_SIZE;
    }
    enable_hardware_interrupts();
    return c;
}

u32int readline(char *buffer, u32int max_len) {
    u32int count = 0;
    if (max_len == 0) return 0;

    while (1) {
        char c = getc();
        if (c == 0) {
            asm volatile("hlt");
            continue;
        }

        if (c == '\n') {
            fb_newline();
            buffer[count] = '\0';
            return count;
        } else if (c == '\b') {
            if (count > 0) {
                count--;
                fb_backspace();
            }
        } else {
            if (count < max_len - 1) {
                buffer[count++] = c;
                fb_write_char(c);
            }
        }
    }
}

void interrupts_init_descriptor(s32int index, u32int address) {
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    idt_descriptors[index].offset_low  = (address & 0xFFFF);
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0x00;
    idt_descriptors[index].type_and_attr =
        (0x01 << 7) | (0x00 << 6) | (0x00 << 5) | 0x0E;
}

void interrupts_install_idt(void) {
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int) interrupt_handler_33);

    idt.address = (u32int) &idt_descriptors;
    idt.size = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT - 1;
    load_idt((u32int) &idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    outb(0x21, 0xFD);
    outb(0xA1, 0xFF);
}

void interrupt_handler(__attribute__((unused)) struct cpu_state cpu,
                       u32int interrupt,
                       __attribute__((unused)) struct stack_state stack) {
    u8int input;
    u8int ascii;

    switch (interrupt) {
        case INTERRUPTS_KEYBOARD:
            while ((inb(0x64) & 1)) {
                input = keyboard_read_scan_code();
                if (!(input & 0x80)) {
                    if (input <= KEYBOARD_MAX_ASCII) {
                        ascii = keyboard_scan_code_to_ascii(input);
                        if (ascii != 0) {
                            buffer_push((char) ascii);
                        }
                    }
                }
            }
            pic_acknowledge(interrupt);
            break;

        default:
            break;
    }
}
