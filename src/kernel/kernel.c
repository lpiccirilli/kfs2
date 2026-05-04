#include "kernel.h"


void kernel_main(void)
{
	gdt_init();            // 1. GDT first
	idt_init();            // 1. build IDT + register keyboard gate
	pic_init();            // 2. remap PIC, unmask IRQ1
	terminal_initialize();

	__asm__ volatile ("sti");
	print_stack();
	for (;;){}
}
