#include <stdint.h>
#include "../include/lib.h"
#include "../include/terminal.h"

#define PS2_DATA 0x60
#define PIC1_CMD 0x20
#define PIC_EOI  0x20

int shift = 0;
int ctrl  = 0;
int alt   = 0;
int extended = 0;

char keymap[128] = {
    [0x02]='1',[0x03]='2',[0x04]='3',[0x05]='4',
    [0x06]='5',[0x07]='6',[0x08]='7',[0x09]='8',
    [0x0A]='9',[0x0B]='0',

    [0x10]='q',[0x11]='w',[0x12]='e',[0x13]='r',
    [0x14]='t',[0x15]='y',[0x16]='u',[0x17]='i',
    [0x18]='o',[0x19]='p',

    [0x1E]='a',[0x1F]='s',[0x20]='d',[0x21]='f',
    [0x22]='g',[0x23]='h',[0x24]='j',[0x25]='k',
    [0x26]='l',

    [0x2C]='z',[0x2D]='x',[0x2E]='c',[0x2F]='v',
    [0x30]='b',[0x31]='n',[0x32]='m',

    [0x39]=' ',

    [0x1C]='\n',
    [0x0E]='\b',
};

char keymap_shift[128] = {
    [0x02]='!',[0x03]='@',[0x04]='#',[0x05]='$',
    [0x06]='%',[0x07]='^',[0x08]='&',[0x09]='*',
    [0x0A]='(',[0x0B]=')',

    [0x10]='Q',[0x11]='W',[0x12]='E',[0x13]='R',
    [0x14]='T',[0x15]='Y',[0x16]='U',[0x17]='I',
    [0x18]='O',[0x19]='P',

    [0x1E]='A',[0x1F]='S',[0x20]='D',[0x21]='F',
    [0x22]='G',[0x23]='H',[0x24]='J',[0x25]='K',
    [0x26]='L',

    [0x2C]='Z',[0x2D]='X',[0x2E]='C',[0x2F]='V',
    [0x30]='B',[0x31]='N',[0x32]='M',

    [0x39]=' ',

    [0x1C]='\n',
    [0x0E]='\b',
};

static inline uint8_t inb(uint16_t port) {
    uint8_t val;
    __asm__ volatile ("inb %1, %0" : "=a"(val) : "Nd"(port));
    return val;
}

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

char scancode_to_ascii(uint8_t scancode)
{
	if (!shift)
		return keymap[scancode];
	else
		return keymap_shift[scancode];
}

void update_modifiers(uint8_t scancode)
{
	if (scancode == 0xE0) {
		extended = 1;
		return ;
	}

	uint8_t key = scancode & 0x7F;
	int released = !(scancode & 0x80);

	if (extended) {
		if (key == 0x53 && released)
			delete_entry();
		extended = 0;
		return ;
	}

	switch (key) {
		case 0x2A:
		case 0x36:
			shift = released;
			break;

		case 0x1D:
			ctrl = released;
			break;

		case 0x38:
			alt = released;
			break;
	}
}

void handle_input(uint8_t key)
{
	if (alt)
	{
		switch (key) {
			case 0x02: change_view(0); break;
			case 0x03: change_view(1); break;
			case 0x04: change_view(2); break;
			case 0x05: change_view(3); break;
			case 0x06: change_view(4); break;
			case 0x07: change_view(5); break;
			case 0x08: change_view(6); break;
			case 0x09: change_view(7); break;
			case 0x0A: change_view(8); break;
			default: return;
		}
		return ;
	}
	if (ctrl)
	{
		return ;
	}
	if (key == 0x0E)
	{
		backspace_entry();
		return;
	}
	char c = scancode_to_ascii(key);
	if (c)
			terminal_putchar(c);
}


void keyboard_handler(void)
{
	uint8_t scancode = inb(PS2_DATA);

	update_modifiers(scancode);

	if (extended)
	{
		outb(PIC1_CMD, PIC_EOI);
		return ;
	}

	if (!(scancode & 0x80)) {
		handle_input(scancode & 0x7f);
	}

	outb(PIC1_CMD, PIC_EOI);
}
