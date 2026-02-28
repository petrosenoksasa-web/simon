#include "graphics.h"

void init_graphics() {
    // VGA режим 320x200
    asm volatile (
        "mov $0x13, %%ax\n"
        "int $0x10\n"
        : : : "ax"
    );
}

void put_pixel(int x, int y, char color) {
    char* vga = (char*)0xA0000;
    vga[y*320 + x] = color;
}

void clear_screen() {
    for(int y = 0; y < 200; y++) {
        for(int x = 0; x < 320; x++) {
            put_pixel(x, y, 0x01); // синий
        }
    }
}