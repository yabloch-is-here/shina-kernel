#include <stdint.h>

void kernel_main(void) {
    volatile uint16_t* vga = (volatile uint16_t*)0xB8000;
    const char* msg = "Shina kernel booted!";
    uint8_t color = 0x0A; // Светло-зелёный текст на чёрном фоне

    // Очистка экрана (80x25 символов)
    for (int i = 0; i < 80 * 25; i++) {
        vga[i] = (uint16_t)' ' | ((uint16_t)color << 8);
    }

    // Вывод строки
    for (int i = 0; msg[i] != '\0'; i++) {
        vga[i] = (uint16_t)msg[i] | ((uint16_t)color << 8);
    }
}
