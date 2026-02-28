CC = gcc
CFLAGS = -ffreestanding -fno-builtin -nostdlib -m32
LD = ld
ASM = nasm
OBJCOPY = objcopy

# Все .c файлы
C_SOURCES = $(wildcard *.c)
C_OBJECTS = $(C_SOURCES:.c=.o)

all: os-image

boot.bin: boot.asm
	$(ASM) -f bin boot.asm -o boot.bin

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

kernel.elf: $(C_OBJECTS)
	$(LD) -m elf_i386 -Ttext 0x1000 $^ -o $@

kernel.bin: kernel.elf
	$(OBJCOPY) -O binary $< $@

os-image: boot.bin kernel.bin
	cat $^ > $@
	truncate -s 1474560 $@

run: os-image
	qemu-system-i386 -drive format=raw,file=os-image

clean:
	rm -f *.o *.elf *.bin os-image

.PHONY: all clean run