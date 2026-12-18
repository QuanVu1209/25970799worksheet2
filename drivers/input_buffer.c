#include "input_buffer.h"

#define INPUT_BUFFER_SIZE 256

static char input_data[INPUT_BUFFER_SIZE];
static unsigned int read_position = 0;
static unsigned int write_position = 0;
static unsigned int count = 0;

void input_buffer_put(char character)
{
    if (count < INPUT_BUFFER_SIZE)
    {
        input_data[write_position] = character;
        write_position = (write_position + 1) % INPUT_BUFFER_SIZE;
        count++;
    }
}

void input_buffer_backspace(void)
{
    if (count > 0)
    {
        write_position =
            (write_position + INPUT_BUFFER_SIZE - 1)
            % INPUT_BUFFER_SIZE;
        count--;
    }
}

int getc(void)
{
    int character;

    while (count == 0)
    {
    }

    character = input_data[read_position];
    read_position = (read_position + 1) % INPUT_BUFFER_SIZE;
    count--;

    return character;
}

int readline(char *line, int size)
{
    int length = 0;
    int character;

    if (size <= 0)
        return 0;

    while (length < size - 1)
    {
        character = getc();

        if (character == '\n')
            break;

        line[length] = (char)character;
        length++;
    }

    line[length] = '\0';
    return length;
}
