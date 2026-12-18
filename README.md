# Tiny OS - Worksheet 2

## Progress

- [x] Part 1 Task 1: Boot kernel
- [x] Part 1 Task 2: Call C from Assembly
- [ ] Part 1 Task 3: Framebuffer
- [ ] Part 2 Task 1: Keyboard input
- [ ] Part 2 Task 2: Input buffer
- [ ] Part 2 Task 3: Terminal

## Part 1 - Task 1: Boot Kernel

The first kernel was assembled and linked successfully.

The kernel was loaded using GRUB and tested with QEMU. The loader writes
`0xCAFEBABE` to the EAX register and then enters an infinite loop.

The QEMU log confirmed:

```text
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
## Part 1 - Task 3: Framebuffer

The framebuffer driver writes text to VGA memory at address `0xB8000`.

Implemented functions include:

- `fb_clear`
- `fb_write_char`
- `fb_write_string`
- `fb_move`
- `fb_set_colour`

The kernel calls the framebuffer functions to display:

```text
Tiny OS framebuffer is working!
Part 1 Task 3
