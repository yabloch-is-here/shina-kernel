#include <stdint.h>
#include "strings.h"
#include "font.h"

struct mb2_tag {
    uint32_t type;
    uint32_t size;
};

struct mb2_tag_framebuffer {
    uint32_t type;
    uint32_t size;
    uint64_t addr;
    uint32_t pitch;
    uint32_t width;
    uint32_t height;
    uint8_t  bpp;
    uint8_t  type_fb;
    uint16_t reserved;
} __attribute__((packed));

uint8_t* fb_addr = (uint8_t*)0xB8000;
uint32_t fb_pitch = 160;
uint32_t fb_width = 80;
uint32_t fb_height = 25;
uint8_t  fb_bpp = 16;
uint8_t  fb_is_text = 1;

uint8_t color = 0xF;
int cursor = 0;

static void draw_char_fb(char c, int col, int row, uint32_t rgb) {
    if (c < 32 || c > 126) c = '?';
    uint32_t bytes_pp = fb_bpp / 8;
    const uint8_t* glyph = font8x8[(uint8_t)c - 32];
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            if (glyph[y] & (1 << x)) {
                uint8_t* p = fb_addr + (row * 8 + y) * fb_pitch + (col * 8 + x) * bytes_pp;
                if (bytes_pp >= 3) {
                    p[0] = rgb & 0xFF;
                    p[1] = (rgb >> 8) & 0xFF;
                    p[2] = (rgb >> 16) & 0xFF;
                }
            }
        }
    }
}

void syscall(const char *op, const char *arg, uint8_t arg2) {
    if (strcmp(op, "PRINT") == 0) {
        if (!arg) return;
        int cols = fb_is_text ? 80 : (fb_width / 8);
        for (int i = 0; arg[i] != '\0'; i++) {
            if (arg[i] == '\n') {
                cursor = ((cursor / cols) + 1) * cols;
                continue;
            }
            if (fb_is_text) {
                volatile uint16_t* vga = (volatile uint16_t*)fb_addr;
                vga[cursor++] = (uint16_t)arg[i] | ((uint16_t)arg2 << 8);
            } else {
                draw_char_fb(arg[i], cursor % cols, cursor / cols, 0xFFFFFF);
                cursor++;
            }
        }
    } else if (strcmp(op, "VGASTART") == 0) {
        cursor = 0;
        if (fb_is_text) {
            volatile uint16_t* vga = (volatile uint16_t*)fb_addr;
            for (int i = 0; i < 80 * 25; i++) {
                vga[i] = (uint16_t)' ' | ((uint16_t)color << 8);
            }
        } else {
            uint32_t bytes_pp = fb_bpp / 8;
            for (uint32_t y = 0; y < fb_height; y++) {
                for (uint32_t x = 0; x < fb_width; x++) {
                    uint8_t* p = fb_addr + y * fb_pitch + x * bytes_pp;
                    if (bytes_pp >= 3) { p[0] = 0; p[1] = 0; p[2] = 0; }
                }
            }
        }
    }
}

void kernel_main(uint32_t magic, uint32_t addr) {
    if (magic == 0x36D76289) {
        struct mb2_tag* tag = (struct mb2_tag*)(addr + 8);
        while (tag->type != 0) {
            if (tag->type == 8) {
                struct mb2_tag_framebuffer* fb = (struct mb2_tag_framebuffer*)tag;
                fb_addr = (uint8_t*)(uint32_t)fb->addr;
                fb_pitch = fb->pitch;
                fb_width = fb->width;
                fb_height = fb->height;
                fb_bpp = fb->bpp;
                fb_is_text = (fb->type_fb == 2);
                break;
            }
            tag = (struct mb2_tag*)((uint8_t*)tag + ((tag->size + 7) & ~7));
        }
    }

    syscall("VGASTART", 0, 0);
    syscall("PRINT", "hi!!", 0xF);
}
