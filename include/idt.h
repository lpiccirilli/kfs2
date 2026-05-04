// filename: idt.h
#pragma once
#include <stdint.h>

typedef struct {
    uint16_t offset_low;    // bits 0-15 of handler address
    uint16_t selector;      // code segment selector (usually 0x08)
    uint8_t  zero;          // always 0
    uint8_t  type_attr;     // gate type + DPL + present bit
    uint16_t offset_high;   // bits 16-31 of handler address
} __attribute__((packed)) idt_entry_t;

typedef struct {
    uint16_t limit;         // sizeof(idt) - 1
    uint32_t base;          // address of first entry
} __attribute__((packed)) idt_ptr_t;

#define IDT_SIZE 256

void idt_init(void);
void idt_set_gate(uint8_t vector, uint32_t handler, uint16_t selector, uint8_t flags);
