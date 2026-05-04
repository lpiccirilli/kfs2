// idt.c  (add this call)
#include <stdint.h>
#include "../include/lib.h"
#include "../include/idt.h"

extern void isr_keyboard(void);

static idt_entry_t idt[IDT_SIZE];
static idt_ptr_t   idt_ptr;

void idt_set_gate(uint8_t vector, uint32_t handler, uint16_t selector, uint8_t flags)
{
	idt[vector].offset_low  = handler & 0xFFFF;
	idt[vector].selector    = selector;
	idt[vector].zero        = 0;
	idt[vector].type_attr   = flags;
	idt[vector].offset_high = (handler >> 16) & 0xFFFF;
}

void idt_init(void)
{
    idt_ptr.limit = sizeof(idt) - 1;
    idt_ptr.base  = (uint32_t)&idt;

	memset(&idt, 0, sizeof(idt));

    idt_set_gate(0x21, (uint32_t)isr_keyboard, 0x08, 0x8E);

	__asm__ volatile ("lidt %0" : : "m"(idt_ptr));
}
