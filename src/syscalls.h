#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "strings.h"

typedef enum {
    SHUTDOWN,
    REBOOT
} syscall_t;

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outw(uint16_t port, uint16_t val) {
    __asm__ volatile ("outw %0, %1" : : "a"(val), "Nd"(port));
}

static inline void syscall(syscall_t call, const char *arg1, uint16_t arg2) {
    switch(call) {
        case SHUTDOWN: {
            outw(0xB004, 0x2000);
            outw(0x604, 0x2000);
            outw(0x4004, 0x3400);

            __asm__ volatile ("cli");
            for (;;) {
                __asm__ volatile ("hlt");
            }
        }
    }
}

#endif /* SYSCALLS_H */