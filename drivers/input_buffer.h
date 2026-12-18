#ifndef INPUT_BUFFER_H
#define INPUT_BUFFER_H

int getc(void);
int readline(char *buffer, int size);
void input_buffer_put(char character);
void input_buffer_backspace(void);

#endif
