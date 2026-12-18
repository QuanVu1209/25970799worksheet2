#include "frame_buffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"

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
    fb_write_string("Tiny OS keyboard test\n");
    fb_write_string("Type on the keyboard:\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    for (;;)
    {
    }

    return 0;
}
