#ifndef KERNEL_H
#define KERNEL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "io.h"
#include "terminal.h"
#include "idt.h"
#include "lib.h"
#include "gdt.h"


void kernel_main(void);

#endif
