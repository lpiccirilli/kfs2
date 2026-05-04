#ifndef IO_H
#define IO_H

#include <stdint.h>

void outb(uint16_t port, uint8_t val);
uint8_t inb(uint16_t port);
void pic_init(void);
void debug_outb(uint16_t port, uint8_t value);

#endif
