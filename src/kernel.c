#include <stdint.h>

volatile uint16_t* vga = (volatile uint16_t*)0xB8000;

uint8_t color = 0xF;

void syscall(const char *op, const char *arg, uint8_t arg2) {
    if (op=="PRINT") {
        for (int i = 0; arg[i] != '\0'; i++) {
            vga[i] = (uint16_t)arg[i] | ((uint16_t)arg2 << 8);
        }       
    } else if (op=="VGAWAKEUP") {
        for (int i = 0; i < 80 * 25; i++) {
            vga[i] = (uint16_t)' ' | ((uint16_t)color << 8);
        }        
    }
}

void kernel_main(void) {

    syscall("VGAWAKEUP", 0, 0);
    syscall("PRINT", "hi!!", 0xF);
}
