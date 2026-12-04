#include "../drivers/type.h"
#include "../drivers/frame_buffer.h"
#include "../drivers/interrupts.h"
#include "../drivers/hardware_interrupt_enabler.h"

#define CMD_BUFFER_SIZE 128

static int str_cmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

void cmd_help(char *args) {
    (void)args;
    fb_write_str("Available commands:\n");
    fb_write_str("  help        - Display this help message\n");
    fb_write_str("  echo [text] - Print text to the terminal\n");
    fb_write_str("  clear       - Clear the terminal screen\n");
    fb_write_str("  version     - Display OS version info\n");
    fb_write_str("  shutdown    - Halt the CPU safely\n");
}

void cmd_echo(char *args) {
    if (args != 0 && *args != '\0') {
        fb_write_str(args);
    }
    fb_newline();
}

void cmd_clear(char *args) {
    (void)args;
    fb_clear();
}

void cmd_version(char *args) {
    (void)args;
    fb_write_str("MyOS Kernel v1.0 - UFCFWK-15-2 Worksheet 2 Part 2\n");
}

void cmd_shutdown(char *args) {
    (void)args;
    fb_write_str("System halting. Goodbye!\n");
    disable_hardware_interrupts();
    while (1) {
        asm volatile("hlt");
    }
}

struct command {
    const char *name;
    void (*function)(char *args);
};

static struct command command_table[] = {
    { "help",     cmd_help },
    { "echo",     cmd_echo },
    { "clear",    cmd_clear },
    { "version",  cmd_version },
    { "shutdown", cmd_shutdown }
};

#define NUM_COMMANDS (sizeof(command_table) / sizeof(struct command))

static void execute_command(char *input) {
    while (*input == ' ') {
        input++;
    }
    if (*input == '\0') {
        return;
    }

    char *cmd_name = input;
    char *args = 0;

    while (*input != '\0') {
        if (*input == ' ') {
            *input = '\0';
            args = input + 1;
            while (*args == ' ') {
                args++;
            }
            break;
        }
        input++;
    }

    for (u32int i = 0; i < NUM_COMMANDS; i++) {
        if (str_cmp(cmd_name, command_table[i].name) == 0) {
            command_table[i].function(args);
            return;
        }
    }

    fb_write_str("Unknown command: '");
    fb_write_str(cmd_name);
    fb_write_str("'. Type 'help' for available commands.\n");
}

int kmain(void) {
    fb_clear();
    fb_write_str("Welcome to MyOS! Interrupts & Keyboard Driver Initialized.\n");
    fb_write_str("Type 'help' to see available commands.\n\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    char input_line[CMD_BUFFER_SIZE];

    while (1) {
        fb_write_str("myos> ");
        readline(input_line, CMD_BUFFER_SIZE);
        execute_command(input_line);
    }

    return 0;
}
