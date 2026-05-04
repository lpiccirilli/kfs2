#include "kernel.h"
#include <stdarg.h>

void print_int(int value)
{
	char buffer[12];
	size_t index = 0;
	unsigned int number;

	if (value < 0) {
		terminal_putchar('-');
		number = (unsigned int)(-value);
	} else {
		number = (unsigned int)value;
	}

	if (number == 0) {
		terminal_putchar('0');
		return;
	}

	while (number > 0) {
		buffer[index++] = (char)('0' + (number % 10));
		number /= 10;
	}

	while (index > 0) {
		terminal_putchar(buffer[--index]);
	}
}

void print_hex(uint32_t value)
{
	char buffer[8];
	size_t index = 0;

	if (value == 0) {
		terminal_writestring("0");
		return;
	}

	while (value > 0) {
		uint32_t digit = value & 0xF;
		buffer[index++] = (char)(digit < 10 ? '0' + digit : 'A' + (digit - 10));
		value >>= 4;
	}

	while (index > 0) {
		terminal_putchar(buffer[--index]);
	}
}

void printk(const char* format, ...)
{
	va_list args;
	va_start(args, format);

	for (size_t i = 0; format[i]; i++) {
		if (format[i] == '%') {
			i++;

			switch (format[i]) {
				case 's': {
					char* str = va_arg(args, char*);
					terminal_writestring(str);
					break;
				}
				case 'd': {
					int val = va_arg(args, int);
					print_int(val);
					break;
				}
				case 'x': {
					uint32_t val = va_arg(args, uint32_t);
					print_hex(val);
					break;
				}
				case 'c': {
					char c = (char)va_arg(args, int);
					terminal_putchar(c);
					break;
				}
				case '%':
					terminal_putchar('%');
					break;
			}
		} else {
			terminal_putchar(format[i]);
		}
	}

	va_end(args);
}
