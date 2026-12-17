CC = gcc
CFLAGS = -m32 -ffreestanding -nostdlib -fno-builtin -fno-stack-protector -fno-pic -fno-pie -nostdinc -c
CXX = g++
QM = qemu-system-x86_64
ASM = nasm
LD = ld



compile:
	$(ASM) -f elf32 kernel/multiboot.asm -o bin/boot.o
	$(CC) $(CFLAGS) kernel/kernel.c -o bin/kernel.bin
	$(CC) $(CFLAGS) kernel/video/text.c -o bin/text.bin
	$(CC) $(CFLAGS) kernel/Driver/Io.c -o bin/Io.o
	$(CC) $(CFLAGS) kernel/Driver/keyboard.c -o bin/keyboard.o
	$(CC) $(CFLAGS) kernel/console.c -o bin/console.o
	$(CC) $(CFLAGS) kernel/userspace.c -o bin/userspace.o
	$(LD) -m elf_i386 -T linker.ld bin/boot.o bin/userspace.o bin/console.o bin/text.bin bin/kernel.bin bin/keyboard.o bin/Io.o -o iso_root/boot/kernel.bin
	grub-mkrescue -o OpenDominik.iso iso_root

run: compile
	$(QM) -drive file=OpenDominik.iso -netdev user,id=net0 -device e1000,netdev=net0
