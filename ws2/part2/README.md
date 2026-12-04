# Worksheet 2 — Part 2: Interrupts, Keyboard Input Buffer, and Terminal Shell (`myos>`)

## Introduction
The aim of Worksheet 2 Part 2 was to extend the freestanding 32-bit x86 operating system on `csctcloud.uwe.ac.uk` with hardware interrupt handling (8259 PIC and IDT), PS/2 keyboard input via IRQ1, a circular input buffer (`getc()` and `readline()`), and an interactive terminal shell (`myos>`) on top of the VGA framebuffer. Because `qemu-system-i386` on `csctcloud` runs headlessly over SSH without `-curses` support and shared VNC displays can collide (`:1` already in use), I built `os.iso` cleanly with `make` and ran QEMU with `-vnc :2` forwarded through VS Code (`localhost:5902`) to TightVNC Viewer.

## 1. Clean Build and ISO Generation (`Makefile`)
I ensured the `images/` directory existed, cleaned previous build artifacts, and assembled, compiled, and linked the assembly and C modules (`loader.asm`, `kmain.c`, `io.s`, `frame_buffer.c`, `hardware_interrupt_enabler.s`, `interrupt_asm.s`, `interrupt_handlers.s`, `interrupts.c`, `keyboard.c`, `pic.c`) into `kernel.elf` and `os.iso`.

![Task 1 Build Success](images/01_build_success.png)


- **Evidence & Testing:** Shows `cd ~/os_coursework/ws2/part2`, `mkdir -p images`, and `make clean && make os.iso` assembling and compiling all object files cleanly with `-Wall -Wextra -Werror` and generating `os.iso`.

## 2. Boot, Interrupt Initialization, and `help` Command (`myos>`)
I started QEMU on VNC display `:2` (`qemu-system-i386 -boot d -cdrom os.iso -m 32 -vnc :2`), connected via VS Code port forwarding (`5902`) and TightVNC Viewer, verified the boot message and `myos> ` prompt, and ran `help`.

![Task 2 Boot and Help](images/02_boot_and_help.png)


- **Evidence & Testing:** Shows `Welcome to MyOS! Interrupts & Keyboard Driver Initialized.`, the `myos> ` prompt, and `help` displaying `help`, `echo [text]`, `clear`, `version`, and `shutdown`.

## 3. Keyboard Input, Backspace Editing, and `echo` (`readline()` & `kmain.c`)
I tested scan code-to-ASCII conversion, Backspace editing, and `echo` output in the `myos>` shell by typing `echo heloo`, using Backspace to edit, and running `echo hello`.

![Task 3 Echo and Backspace](images/03_echo_and_backspace.png)


- **Evidence & Testing:** Shows `echo` printing text in the `myos>` shell (`myos> echo heloo  llo` and `myos> echo hello`) and shows how Backspace behaved during mid-line editing.

## 4. Unknown Command Handling (`kmain.c`)
I tested how the `myos>` shell handles unrecognized input by typing `notacommand` and `foo` and pressing Enter to verify graceful error reporting rather than hanging or crashing.

![Task 4 Unknown Command](images/04_unknown_command.png)


- **Evidence & Testing:** Shows `myos>` printing `Unknown command: 'notacommand'. Type 'help' for available commands.` and `Unknown command: 'foo'. Type 'help' for available commands.` before returning to the `myos> ` prompt.

## 5. `version` and `clear` Shell Commands (`kmain.c`)
I tested the `version` command to display the kernel and worksheet version string and ran `clear` to clear the terminal screen.

![Task 5 Clear and Version](images/05_clear_and_version.png)


- **Evidence & Testing:** Shows `version` printing `MyOS Kernel v1.0 - UFCFWK-15-2 Worksheet 2 Part 2` followed by `clear` clearing the display.

## Worksheet 2 Part 2 Summary
Worksheet 2 Part 2 helped me understand how low-level port I/O (`inb`/`outb`), 8259 PIC remapping and EOI acknowledgement, and IDT interrupt handlers (`interrupt_handler_33`) connect to a circular keyboard buffer (`getc()` and `readline()`) and an interactive `myos>` command shell. Working around shared VNC port conflicts (`:2` / port `5902`) and verifying each shell command end-to-end also strengthened my practical debugging and viva readiness.
