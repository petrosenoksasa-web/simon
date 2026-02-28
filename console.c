#include "console.h"
#include "graphics.h"
#include "keyboard.h"

#define CONSOLE_WIDTH 40
#define CONSOLE_HEIGHT 25

int console_x = 0;
int console_y = 0;

void init_console() {
    console_x = 0;
    console_y = 0;
    clear_screen();
}

void console_putchar(char c) {
    if(c == '\n') {
        console_x = 0;
        console_y++;
        return;
    }
    
    // Рисуем символ (упрощённо — просто квадратик)
    for(int dy = 0; dy < 16; dy++) {
        for(int dx = 0; dx < 8; dx++) {
            put_pixel(console_x*8 + dx, console_y*16 + dy, 15);
        }
    }
    
    console_x++;
    if(console_x >= CONSOLE_WIDTH) {
        console_x = 0;
        console_y++;
    }
}

void console_print(char* str) {
    while(*str) {
        console_putchar(*str);
        str++;
    }
}

char* read_command() {
    static char buffer[64];
    int pos = 0;
    
    while(1) {
        char c = get_key();
        if(c == '\n' || c == '\r') {
            buffer[pos] = 0;
            console_putchar('\n');
            return buffer;
        }
        if(c >= ' ' && c <= '~' && pos < 63) {
            buffer[pos++] = c;
            console_putchar(c);
        }
    }
}