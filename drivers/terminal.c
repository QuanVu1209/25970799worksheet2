#include "terminal.h"
#include "input_buffer.h"
#include "frame_buffer.h"

static int text_equal(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0')
    {
        if (*a != *b)
            return 0;

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

static void run_command(char *line)
{
    char *command = line;
    char *arguments;

    while (*command == ' ')
        command++;

    arguments = command;

    while (*arguments != '\0' && *arguments != ' ')
        arguments++;

    if (*arguments != '\0')
    {
        *arguments = '\0';
        arguments++;

        while (*arguments == ' ')
            arguments++;
    }

    if (text_equal(command, "help"))
    {
        fb_write_string("\nCommands: help clear version echo\n");
    }
    else if (text_equal(command, "clear"))
    {
        fb_clear();
    }
    else if (text_equal(command, "version"))
    {
        fb_write_string("\nTiny OS version 1.0\n");
    }
    else if (text_equal(command, "echo"))
    {
        fb_write_char('\n');
        fb_write_string(arguments);
        fb_write_char('\n');
    }
    else if (*command != '\0')
    {
        fb_write_string("\nUnknown command\n");
    }
}

void terminal_run(void)
{
    char line[128];

    fb_write_string("myos> ");

    for (;;)
    {
        readline(line, 128);
        run_command(line);
        fb_write_string("myos> ");
    }
}
