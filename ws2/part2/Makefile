OBJECTS = source/loader.o \
          source/kmain.o \
          drivers/io.o \
          drivers/frame_buffer.o \
          drivers/hardware_interrupt_enabler.o \
          drivers/interrupt_asm.o \
          drivers/interrupt_handlers.o \
          drivers/interrupts.o \
          drivers/keyboard.o \
          drivers/pic.o

CC = gcc
CFLAGS = -I. -Idrivers -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T source/link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf
	mkdir -p iso/boot
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R \
	            -b boot/grub/stage2_eltorito \
	            -no-emul-boot \
	            -boot-load-size 4 \
	            -A os \
	            -input-charset utf8 \
	            -quiet \
	            -boot-info-table \
	            -o os.iso \
	            iso

run: os.iso
	qemu-system-i386 -boot d -cdrom os.iso -m 32

run-curses: os.iso
	qemu-system-i386 -curses \
	                 -monitor telnet::75454,server,nowait \
	                 -chardev stdio,id=char \
	                 -serial chardev:char \
	                 -boot d \
	                 -cdrom os.iso \
	                 -m 32 \
	                 -d cpu \
	                 -no-reboot \
	                 -no-shutdown \
	                 -D logQ.txt

source/loader.o: source/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -rf *.o source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf
