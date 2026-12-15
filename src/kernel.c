#include <stdint.h>

#include "syscalls.h"

volatile uint16_t* vga = (volatile uint16_t*)0xB8000;
uint8_t color = 0xF;
int cursor = 0;

void kernel_main(void) {

}
