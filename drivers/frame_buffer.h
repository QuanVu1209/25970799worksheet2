#ifndef FRAME_BUFFER_H
#define FRAME_BUFFER_H

void fb_clear(void);
void fb_write_char(char character);
void fb_write_string(const char *string);
void fb_move(unsigned short x, unsigned short y);
void fb_set_colour(unsigned char foreground, unsigned char background);
void fb_backspace(void);

#endif
