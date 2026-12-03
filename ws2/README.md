# Worksheet 2 — Part 1: Multiboot Kernel, C Integration (`kmain`), and VGA Framebuffer

## Introduction
The aim of Worksheet 2 Part 1 was to boot a custom 32-bit x86 kernel using GRUB and the Multiboot specification on `csctcloud.uwe.ac.uk`, call C functions (`kmain` and helper routines) from assembly (`loader.asm`), verify linked symbols and test markers in QEMU logs, and write output to the VGA text-mode framebuffer at physical address `0x000B8000`. Because `qemu-system-i386` on `csctcloud` does not support `-curses`, I ran QEMU in `-nographic` mode and used a QEMU monitor over telnet on port `45499` to inspect physical memory cleanly.

## 1. Bootloader and Multiboot Verification (`loader.asm`)
I built the bootable ISO (`os.iso`) containing GRUB and `kernel.elf`, ran QEMU with CPU logging enabled, and verified that execution reached the `0xCAFEBABE` bootloader magic value before handing control over.

![Task 1 Bootloader Verification] (![alt text](part1/screenshots/w2p1_t1_cafebabe.png))

- **Evidence & Testing:** Shows QEMU executing the bootloader path and reaching `0xCAFEBABE`, confirming GRUB loaded the Multiboot kernel properly.

## 2. C Integration and Linked Symbols (`kmain.c`)
I created `source/kmain.c` with `kmain` and three C helper functions (`sum_of_three`, `multiply_two`, and `largest_of_three`), linked them into `kernel.elf`, and inspected the symbol table using `nm`.

![Task 2 Linked Symbols] (![alt text](part1/screenshots/w2p1_t2_nm_symbols.png))

- **Evidence & Testing:** Shows `nm kernel.elf | grep -E "kmain|sum_of_three|multiply_two|largest_of_three"` listing `kmain`, `sum_of_three`, `multiply_two`, and `largest_of_three` as global text (`T`) symbols at kernel addresses above `0x00100000`.

## 3. C Function Tests and `0x600DCAFE` Register Check (`kmain.c`)
I added test checks in `source/kmain.c` for `sum_of_three(10, 20, 30) == 60`, `multiply_two(6, 7) == 42`, and `largest_of_three(4, 9, 2) == 9`, set `EAX` to `0x600DCAFE` when all assertions pass, rebuilt `os.iso`, exited QEMU using `Ctrl-A` then `x`, and searched `logQ.txt` for `600dcafe`.

![Task 2 Test Log] (![alt text](part1/screenshots/w2p1_t2_test_log.png))

- **Evidence & Testing:** Shows `QEMU: Terminated` and `grep -i "600dcafe" logQ.txt | head -n 5` returning `EAX=600dcafe` after `kernel.elf` booted and ran `kmain`.

## 4. VGA Framebuffer Driver and Memory Dump (`0x000B8000`)
I started `qemu-system-i386` with `-nographic` and a telnet monitor on `127.0.0.1:45499` to avoid port collisions on the shared server, connected via `telnet 127.0.0.1 45499`, ran `xp /48wx 0xb8000` to inspect physical VGA memory, and exited QEMU cleanly with `quit`.

![Task 3 Framebuffer Memory Dump] (![alt text](part1/screenshots/w2p1_t3_framebuffer.png))

- **Evidence & Testing:** Shows the `(qemu) xp /48wx 0xb8000` output with non-zero 32-bit words (`0x0f200f20`, `0x0a690a54`, `0x0a790a6e`, `0x0a530a4f`, and following character/attribute pairs) confirming writes to `0x000B8000`.

## 5. Automating Builds and Workspace Clean-Up (`Makefile`)
I updated and ran `make clean && make` in `ws2/part1/` after saving changes to `source/kmain.c` to assemble, compile, link `kernel.elf`, and generate `os.iso` cleanly, and removed the large `logQ.txt` trace file (`rm -f logQ.txt`) before committing.

- **Evidence & Testing:** (![alt text](part1/screenshots/w2p1_t5_build_cleanup.png)) Shows `rm -f logQ.txt` and `ls -lh` confirming a clean build directory with `kernel.elf`, `os.iso`, and all four PNGs inside `screenshots/`.

## Worksheet 2 Part 1 Summary
Worksheet 2 Part 1 helped me understand how a freestanding x86 kernel boots through GRUB and Multiboot, transitions from assembly into C (`kmain`), links C helper functions into an ELF binary, and writes directly to hardware VGA memory at `0x000B8000`. Working around `-curses` and shared-port conflicts on `csctcloud` also strengthened my practical QEMU and systems debugging skills.