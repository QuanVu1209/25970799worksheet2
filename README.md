# Operating Systems - Worksheet 2

## Student

- Name: Quan Vu
- Student number: 25970799
- Module: Operating Systems

## Overview

This project implements a small 32-bit operating system. It boots using GRUB,
calls C functions from Assembly, writes to the VGA framebuffer, handles
keyboard interrupts and provides a basic terminal.

## Part 1 - Starting a Tiny OS

### Task 1 - Boot Kernel

The Assembly loader was assembled and linked successfully. GRUB loaded the
kernel and QEMU confirmed that the loader wrote 0xCAFEBABE to EAX.

QEMU log result: EAX=CAFEBABE

### Task 2 - Calling C from Assembly

The loader creates a stack and calls the C function kmain.

Implemented functions:

- sum_of_three
- multiply_two
- square

Expected result:

- sum_of_three(1, 2, 3) = 6
- multiply_two(4, 5) = 20
- square(7) = 49
- Total = 75 = 0x4B

The kernel disassembly confirmed that the loader calls kmain and transfers
the result through the CPU registers.

### Task 3 - Framebuffer

The framebuffer writes directly to VGA memory at address 0xB8000.

Implemented functions:

- fb_clear
- fb_write_char
- fb_write_string
- fb_move
- fb_set_colour
- fb_backspace

The framebuffer was tested successfully in QEMU.

### Task 4 - Documentation

The implementation, build process and testing results are documented in this
README.

## Part 2 - Inputs and Interrupts

### Task 1 - Keyboard Input

The PIC was remapped and an IDT was installed for keyboard interrupt 33.
The keyboard driver reads scan codes from port 0x60 and converts them to ASCII.

The implementation supports letters, numbers, space, Enter, Backspace and
displaying characters through the framebuffer.

### Task 2 - Input Buffer

A circular input buffer was implemented with:

- input_buffer_put
- input_buffer_backspace
- getc
- readline

The buffer uses separate read and write positions and has a fixed capacity.

### Task 3 - Terminal

The terminal displays the prompt myos>.

Supported commands:

- help
- clear
- version
- echo

Example:

    myos> echo hello
    hello

The terminal was tested successfully in QEMU.

## Build and Run

    make clean
    make
    qemu-system-i386 -display curses -boot d -cdrom os.iso -m 32

## Repository Structure

- drivers: hardware drivers and interrupt code
- source: loader, kernel source and linker script
- iso: GRUB boot files and kernel image
- Makefile: build configuration
- README.md: project documentation

## Testing Evidence

The project was tested by booting with GRUB, checking CAFEBABE in the QEMU
CPU log, testing framebuffer output, keyboard input, Backspace, Enter and
the help, clear, version and echo terminal commands.
