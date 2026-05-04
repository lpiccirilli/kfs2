#include "gdt.h"

static gdt_entry_t gdt[GDT_SIZE];
static gdt_ptr_t   gdt_ptr;

static void gdt_set_gate(int i, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags)
{
    gdt[i].base_low         = base & 0xFFFF;
    gdt[i].base_mid         = (base >> 16) & 0xFF;
    gdt[i].base_high        = (base >> 24) & 0xFF;
    gdt[i].limit_low        = limit & 0xFFFF;
    gdt[i].flags_limit_high = ((limit >> 16) & 0x0F) | (flags & 0xF0);
    gdt[i].access           = access;
}

extern void gdt_flush(uint32_t gdt_ptr);

void gdt_init(void)
{
    gdt_ptr.limit = sizeof(gdt) - 1;
    gdt_ptr.base  = (uint32_t)&gdt;

    gdt_set_gate(0, 0, 0x00000000, 0x00, 0x00);
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);
    gdt_set_gate(3, 0, 0xFFFFFFFF, 0x92, 0xCF);
    gdt_set_gate(4, 0, 0xFFFFFFFF, 0xFA, 0xCF);
    gdt_set_gate(5, 0, 0xFFFFFFFF, 0xF2, 0xCF);
    gdt_set_gate(6, 0, 0xFFFFFFFF, 0xF2, 0xCF);

    gdt_flush((uint32_t)&gdt_ptr);
}
