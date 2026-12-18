#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "keyboard.h"
#include "frame_buffer.h"
#include "input_buffer.h"

#define IDT_COUNT 256
#define KEYBOARD_INTERRUPT 33

static struct IDTDescriptor idt_descriptors[IDT_COUNT];
static struct IDT idt;

void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_low = address & 0xFFFF;
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0;
    idt_descriptors[index].type_and_attr = 0x8E;
}

void interrupts_install_idt(void)
{
    interrupts_init_descriptor(
        KEYBOARD_INTERRUPT,
        (u32int)interrupt_handler_33
    );

    idt.address = (u32int)&idt_descriptors;
    idt.size = sizeof(idt_descriptors) - 1;

    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    outb(PIC_1_DATA, 0xFD);
    outb(PIC_2_DATA, 0xFF);
}

void interrupt_handler(struct cpu_state cpu,
                       u32int interrupt,
                       struct stack_state stack)
{
    u8int scan_code;
    u8int character;

    (void)cpu;
    (void)stack;

    if (interrupt == KEYBOARD_INTERRUPT)
    {
        while (inb(0x64) & 1)
        {
            scan_code = keyboard_read_scan_code();
            character = keyboard_scan_code_to_ascii(scan_code);

            if (character == '\b')
            {
                input_buffer_backspace();
                fb_backspace();
            }
            else if (character == '\n')
            {
                input_buffer_put('\n');
                fb_write_char('\n');
            }
            else if (character != 0)
            {
                input_buffer_put((char)character);
                fb_write_char((char)character);
            }
        }
    }

    pic_acknowledge(interrupt);
}
