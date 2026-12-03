CC = gcc
AS = nasm
CFLAGS = -m32 -Wall -Wextra -g
ASFLAGS = -f elf -Isrc

SRC = src
TARGETS = $(SRC)/task1 \
          $(SRC)/task1_2 \
          $(SRC)/welcome_loop \
          $(SRC)/array_sum \
          $(SRC)/range_sum

.PHONY: all clean

all: $(TARGETS)

$(SRC)/asm_io.o: $(SRC)/asm_io.asm $(SRC)/asm_io.inc
	$(AS) $(ASFLAGS) $< -o $@

$(SRC)/driver.o: $(SRC)/driver.c
	$(CC) $(CFLAGS) -c $< -o $@

$(SRC)/task1.o: $(SRC)/task1.asm $(SRC)/asm_io.inc
	$(AS) $(ASFLAGS) $< -o $@

$(SRC)/task1: $(SRC)/driver.o $(SRC)/task1.o $(SRC)/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

$(SRC)/task1_2.o: $(SRC)/task1_2.asm $(SRC)/asm_io.inc
	$(AS) $(ASFLAGS) $< -o $@

$(SRC)/task1_2: $(SRC)/driver.o $(SRC)/task1_2.o $(SRC)/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

$(SRC)/welcome_loop.o: $(SRC)/welcome_loop.asm $(SRC)/asm_io.inc
	$(AS) $(ASFLAGS) $< -o $@

$(SRC)/welcome_loop: $(SRC)/driver.o $(SRC)/welcome_loop.o $(SRC)/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

$(SRC)/array_sum.o: $(SRC)/array_sum.asm $(SRC)/asm_io.inc
	$(AS) $(ASFLAGS) $< -o $@

$(SRC)/array_sum: $(SRC)/driver.o $(SRC)/array_sum.o $(SRC)/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

$(SRC)/range_sum.o: $(SRC)/range_sum.asm $(SRC)/asm_io.inc
	$(AS) $(ASFLAGS) $< -o $@

$(SRC)/range_sum: $(SRC)/driver.o $(SRC)/range_sum.o $(SRC)/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f $(SRC)/*.o $(TARGETS)