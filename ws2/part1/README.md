# Worksheet 2 — Part 1: Multiboot Kernel, C Integration (`kmain`), and VGA Framebuffer

## Introduction
This part of Worksheet 2 covers booting a 32-bit x86 kernel via GRUB and the Multiboot specification on `csctcloud.uwe.ac.uk`, calling C functions (`kmain` and helper routines) from assembly (`loader.asm`), verifying linked symbols and register state in QEMU logs, and writing characters to the VGA text-mode framebuffer at `0x000B8000`. Because `qemu-system-i386` on `csctcloud` does not support `-curses`, I ran QEMU in `-nographic` mode and used a telnet monitor on port `45499` to inspect physical memory cleanly.

## 1. Bootloader and Multiboot Verification (`loader.asm`)
I built the bootable ISO (`os.iso`) containing GRUB and `kernel.elf`, ran QEMU with CPU logging enabled, and verified that execution reached the `0xCAFEBABE` bootloader magic value.
- **Viva explanation:** Proves GRUB recognised the Multiboot header in `loader.asm` and transferred control to the kernel entry path before running C code.

![Task 1 Bootloader Verification](screenshots/w2p1_t1_cafebabe.png)

## 2. C Integration and Linked Symbols (`kmain.c`)
I implemented `kmain` along with `sum_of_three`, `multiply_two`, and `largest_of_three` in `source/kmain.c`, linked them into `kernel.elf`, and checked the symbol table using `nm`.
- **Viva explanation:** Confirms GCC compiled the C functions and the linker placed them as global code (`T`) symbols at addresses above `0x00100000` so assembly can call `kmain`[cite: 16].

![Task 2 Linked Symbols](screenshots/w2p1_t2_nm_symbols.png)

## 3. C Function Tests and `0x600DCAFE` Register Check (`kmain.c`)
I added checks in `source/kmain.c` for `sum_of_three(10, 20, 30) == 60`, `multiply_two(6, 7) == 42`, and `largest_of_three(4, 9, 2) == 9`, loaded `0x600DCAFE` into `EAX` when all checks pass, rebuilt `os.iso`, exited QEMU using `Ctrl-A` then `x`, and searched `logQ.txt` for `600dcafe.
- **Viva explanation:** Reading `EAX=600dcafe` from the QEMU CPU log proves `kmain` actually executed after boot and all three C helper functions returned their expected results.

![Task 2 Test Log](screenshots/w2p1_t2_test_log.png)

## 4. VGA Framebuffer Driver and Memory Dump (`0x000B8000`)
I started `qemu-system-i386` with `-nographic` and a telnet monitor on `127.0.0.1:45499` (avoiding port `45454` conflicts on the shared server), connected via `telnet 127.0.0.1 45499`, ran `xp /48wx 0xb8000` to inspect physical VGA memory, and exited with `quit`.
- **Viva explanation:** Each 16-bit VGA text cell stores an ASCII character byte and a colour attribute byte; seeing non-zero values at `0x000B8000` proves the framebuffer driver wrote text and colour attributes to video memory in a headless environment.

![Task 3 Framebuffer Memory Dump](screenshots/w2p1_t3_framebuffer.png)

## 5. Build Automation and Workspace Clean-Up (`Makefile` & Git)
I rebuilt `os.iso` cleanly with `make clean && make` after saving changes to `source/kmain.c`, removed `logQ.txt` (`rm -f logQ.txt`) so large log dumps do not stay in the repository, and kept source files, `README.md`, and screenshots organised under `ws2/part1/`.
- **Viva explanation:** Ensures reproducible builds from source and keeps the repository clean and easy to inspect during marking and the viva.

## Worksheet 2 Part 1 Summary
Worksheet 2 Part 1 tied together Multiboot booting, assembly-to-C calling conventions, ELF symbol inspection, headless QEMU debugging, and direct memory-mapped I/O at `0x000B8000`.