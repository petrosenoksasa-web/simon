#include <string.h>
#include "graphics.h"
#include "keyboard.h"
#include "console.h"
#include "tetris.h"

void kernel_main() {
    init_graphics();
    init_console();
    
    console_print("SIMON OS v3.0\n");
    console_print("Введи команду:\n");
    
    while(1) {
        char* cmd = read_command();
        
        if(strcmp(cmd, "help") == 0) {
            console_print("help - помощь\n");
            console_print("ver - версия\n");
            console_print("clear - очистить\n");
            console_print("tetris - игра\n");
            console_print("exit - выход\n");
        }
        else if(strcmp(cmd, "ver") == 0) {
            console_print("SIMON OS 3.0\n");
        }
        else if(strcmp(cmd, "clear") == 0) {
            clear_screen();
        }
        else if(strcmp(cmd, "tetris") == 0) {
            tetris_game();
        }
        else if(strcmp(cmd, "exit") == 0) {
            console_print("Пока!\n");
            break;
        }
        else {
            console_print("? ");
            console_print(cmd);
            console_print("\n");
        }
    }
}