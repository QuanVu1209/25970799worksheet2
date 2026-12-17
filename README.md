# Tiny OS - Worksheet 2

## Progress

- [x] Part 1 Task 1: Boot kernel
- [x] Part 1 Task 2: Call C from Assembly
- [ ] Part 1 Task 3: Framebuffer
- [ ] Part 2 Task 1: Keyboard input
- [ ] Part 2 Task 2: Input buffer
- [ ] Part 2 Task 3: Terminal

## Part 1 - Task 1: Boot Kernel

The kernel was assembled, linked and loaded using GRUB and QEMU.

The loader writes 0xCAFEBABE to the EAX register. The QEMU CPU log confirmed:

EAX=CAFEBABE

## Part 1 - Task 2: Calling C from Assembly

The loader sets up a stack and calls the C function kmain.

The kernel implements:

- sum_of_three
- multiply_two
- square

The expected calculation is:

sum_of_three(1, 2, 3) = 6
multiply_two(4, 5) = 20
square(7) = 49
Total = 75 = 0x4B

The kernel disassembly confirms that the loader calls kmain and copies the result from EAX to EBX.
