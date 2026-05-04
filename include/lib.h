#ifndef LIB_H
#define LIB_H

#include <stddef.h>

size_t strlen(const char* str);
void memset(void* str, int c, size_t n);
void printk(const char* format, ...);
void print_stack();

#endif
