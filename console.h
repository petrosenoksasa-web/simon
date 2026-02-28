#ifndef CONSOLE_H
#define CONSOLE_H

void init_console();
void console_putchar(char c);
void console_print(char* str);
char* read_command();
void clear_screen();

#endif