#include <stdint.h>
#include "strings.h"

volatile uint16_t* vga = (volatile uint16_t*)0xB8000;
uint8_t color = 0xF;
int cursor = 0;

void syscall(const char *op, const char *arg, uint8_t arg2) {
    if (strcmp(op, "PRINT") == 0) {
        if (!arg) return;
        for (int i = 0; arg[i] != '\0'; i++) {
            vga[cursor++] = (uint16_t)arg[i] | ((uint16_t)arg2 << 8);
        }       
    } else if (strcmp(op, "VGASTART") == 0) {
        cursor = 0;
        for (int i = 0; i < 80 * 25; i++) {
            vga[i] = (uint16_t)' ' | ((uint16_t)color << 8);
        }        
    }
}

void kernel_main(void) {
    syscall("VGASTART", 0, 0);
    syscall("PRINT", "hi!!", 0xF);
}
