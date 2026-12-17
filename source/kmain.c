#include "frame_buffer.h"

int sum_of_three(int a, int b, int c)
{
    return a + b + c;
}

int multiply_two(int a, int b)
{
    return a * b;
}

int square(int a)
{
    return a * a;
}

int kmain(void)
{
    fb_clear();
    fb_set_colour(7, 0);
    fb_write_string("Tiny OS framebuffer is working!\n");
    fb_write_string("Part 1 Task 3");

    return sum_of_three(1, 2, 3)
         + multiply_two(4, 5)
         + square(7);
}
