#include "keyboard.h"

char get_key() {
    char key;
    asm volatile (
        "mov $0x00, %%ah\n"
        "int $0x16\n"
        "mov %%al, %0\n"
        : "=r"(key)
        :
        : "ax"
    );
    return key;
}