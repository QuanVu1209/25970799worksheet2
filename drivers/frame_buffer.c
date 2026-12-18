#include "frame_buffer.h"

#define FB_ADDRESS 0xB8000
#define FB_WIDTH 80
#define FB_HEIGHT 25

static volatile unsigned short *framebuffer =
    (volatile unsigned short *)FB_ADDRESS;

static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char colour = 0x07;

static unsigned short make_entry(char character)
{
    return (unsigned short)character |
           ((unsigned short)colour << 8);
}

void fb_set_colour(unsigned char foreground, unsigned char background)
{
    colour = (background << 4) | (foreground & 0x0F);
}

void fb_move(unsigned short x, unsigned short y)
{
    if (x < FB_WIDTH)
        cursor_x = x;

    if (y < FB_HEIGHT)
        cursor_y = y;
}

void fb_clear(void)
{
    unsigned int index;

    for (index = 0; index < FB_WIDTH * FB_HEIGHT; index++)
        framebuffer[index] = make_entry(' ');

    cursor_x = 0;
    cursor_y = 0;
}

void fb_write_char(char character)
{
    if (character == '\n')
    {
        cursor_x = 0;
        cursor_y++;
    }
    else
    {
        framebuffer[cursor_y * FB_WIDTH + cursor_x] =
            make_entry(character);

        cursor_x++;

        if (cursor_x >= FB_WIDTH)
        {
            cursor_x = 0;
            cursor_y++;
        }
    }

    if (cursor_y >= FB_HEIGHT)
        cursor_y = 0;
}

void fb_write_string(const char *string)
{
    while (*string != '\0')
    {
        fb_write_char(*string);
        string++;
    }
}

void fb_backspace(void)
{
    if (cursor_x > 0)
    {
        cursor_x--;
        framebuffer[cursor_y * FB_WIDTH + cursor_x] =
            make_entry(' ');
    }
}
