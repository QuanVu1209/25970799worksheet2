OBJECTS = source/loader.o source/kmain.o drivers/frame_buffer.o drivers/io.o drivers/pic.o

AS = nasm
ASFLAGS = -f elf32

CC = gcc
CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector \
         -nostdinc -fno-builtin -I drivers -Wall -Wextra -Werror -c

LDFLAGS = -T source/link.ld -m elf_i386

all: os.iso

source/loader.o: source/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

source/kmain.o: source/kmain.c
	$(CC) $(CFLAGS) $< -o $@

drivers/frame_buffer.o: drivers/frame_buffer.c drivers/frame_buffer.h
	$(CC) $(CFLAGS) $< -o $@

drivers/pic.o: drivers/pic.c drivers/pic.h drivers/types.h drivers/io.h
	$(CC) $(CFLAGS) $< -o $@

drivers/io.o: drivers/io.s
	$(AS) $(ASFLAGS) $< -o $@

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

iso/boot/kernel.elf: kernel.elf
	cp kernel.elf iso/boot/kernel.elf

os.iso: iso/boot/kernel.elf
	genisoimage -R \
	-b boot/grub/stage2_eltorito \
	-no-emul-boot \
	-boot-load-size 4 \
	-A tiny-os \
	-input-charset utf8 \
	-quiet \
	-boot-info-table \
	-o os.iso \
	iso

run: os.iso
	timeout 5s qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32

clean:
	rm -f source/*.o drivers/*.o kernel.elf iso/boot/kernel.elf os.iso logQ.txt
