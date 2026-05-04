#include "../include/kernel.h"

static void print_hex32(uint32_t value)
{
	for (int shift = 28; shift >= 0; shift -= 4) {
		uint32_t digit = (value >> shift) & 0xF;
		terminal_putchar(digit < 10 ? '0' + digit : 'A' + (digit - 10));
	}
}

void print_stack(void)
{
	uint32_t *ebp;
	uint32_t *esp;

	asm volatile("mov %%ebp, %0" : "=r"(ebp));
	asm volatile("mov %%esp, %0" : "=r"(esp));

	printk("=== Kernel Stack Dump ===\n");

	for (uint32_t *p = esp; p <= ebp; p++) {
		printk("0x%x: ", (uint32_t)p);
		print_hex32(*p);
		terminal_putchar('\n');
	}
}
