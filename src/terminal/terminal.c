#include "kernel.h"

/* Hardware text mode color constants. */
enum vga_color {
	VGA_COLOR_BLACK = 0,
	VGA_COLOR_BLUE = 1,
	VGA_COLOR_GREEN = 2,
	VGA_COLOR_CYAN = 3,
	VGA_COLOR_RED = 4,
	VGA_COLOR_MAGENTA = 5,
	VGA_COLOR_BROWN = 6,
	VGA_COLOR_LIGHT_GREY = 7,
	VGA_COLOR_DARK_GREY = 8,
	VGA_COLOR_LIGHT_BLUE = 9,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_LIGHT_CYAN = 11,
	VGA_COLOR_LIGHT_RED = 12,
	VGA_COLOR_LIGHT_MAGENTA = 13,
	VGA_COLOR_LIGHT_BROWN = 14,
	VGA_COLOR_WHITE = 15,
};

#define VGA_WIDTH   80
#define VGA_HEIGHT  25
#define VGA_MEMORY ((unsigned short*)0xB8000)


static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg)
{
	return fg | bg << 4;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color)
{
	return (uint16_t) uc | (uint16_t) color << 8;
}


void enable_cursor(uint8_t start, uint8_t end)
{
	outb(0x3D4, 0x0A);
	outb(0x3D5, start);

	outb(0x3D4, 0x0B);
	outb(0x3D5, end);
}

void update_cursor(int x, int y)
{
	uint16_t pos = y * VGA_WIDTH + x;

	debug_outb(0x3D4, 0x0F);
	debug_outb(0x3D5, (uint8_t) (pos & 0xFF));
	debug_outb(0x3D4, 0x0E);
	debug_outb(0x3D5, (uint8_t) ((pos >> 8) & 0xFF));
}

void disable_cursor()
{
	debug_outb(0x3D4, 0x0A);
	debug_outb(0x3D5, 0x20);
}

size_t terminal_row = 0;
size_t terminal_column = 0;
uint8_t terminal_color;
uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

uint16_t terminal_state_buffers[10][VGA_HEIGHT * VGA_WIDTH];
uint16_t* terminal_state[10];

typedef struct cursor_pos{
	size_t cursor_x;
	size_t cursor_y;
} t_cursor_pos;

t_cursor_pos cursor_state[10];

uint8_t current_state = 0;


void terminal_initialize(void)
{
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_BLUE, VGA_COLOR_BLACK);

	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
	for (int i = 0; i < 10; i++) {
		terminal_state[i] = &terminal_state_buffers[i][0];
		cursor_state[i].cursor_x = 0;
		cursor_state[i].cursor_y = 0;
	}
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < VGA_HEIGHT * VGA_WIDTH; j++)
			terminal_state_buffers[i][j] = vga_entry(' ', terminal_color);
	}
	enable_cursor(14,15);
}

void terminal_setcolor(uint8_t color)
{
	terminal_color = color;
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y)
{
	const size_t index = y * VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
}


void terminal_scroll()
{
	for (int y = 1; y < VGA_HEIGHT; y++) {
		for (int x = 0; x < VGA_WIDTH; x++) {
			terminal_buffer[(y - 1) * VGA_WIDTH + x] = terminal_buffer[y * VGA_WIDTH + x];
		}
	}
	for (int x = 0; x < VGA_WIDTH; x++)
		terminal_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', terminal_color);
}

void terminal_putchar(char c)
{
	if (c == '\n')
	{
		terminal_row ++;
		terminal_column = 0;
	}
	else
	{
		terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
		terminal_column++;
	}

	if (terminal_column >= VGA_WIDTH) {
		terminal_column = 0;
		terminal_row++;
	}

	if (terminal_row >= VGA_HEIGHT)
	{
		terminal_scroll();
		terminal_row = VGA_HEIGHT - 1;
	}
	update_cursor(terminal_column, terminal_row);
}

void terminal_write(const char* data, size_t size)
{
	for (size_t i = 0; i < size; i++)
		terminal_putchar(data[i]);
}

void terminal_writestring(const char* data)
{
	terminal_write(data, strlen(data));
}

void save_state(uint8_t state)
{
	cursor_state[state].cursor_x = terminal_column;
	cursor_state[state].cursor_y = terminal_row;
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_state[state][index] = terminal_buffer[index];
		}
	}
}

static void shift_line_left(size_t row, size_t column)
{
	size_t row_start;
	size_t index;

	if (row >= VGA_HEIGHT || column >= VGA_WIDTH)
		return ;

	row_start = row * VGA_WIDTH;
	index = row_start + column;
	while (column + 1 < VGA_WIDTH) {
		terminal_buffer[index] = terminal_buffer[index + 1];
		column++;
		index++;
	}
	terminal_buffer[row_start + VGA_WIDTH - 1] = vga_entry(' ', terminal_color);
}

void backspace_entry(void)
{
	if (terminal_column == 0)
		return ;

	cursor_state[current_state].cursor_x = terminal_column;
	cursor_state[current_state].cursor_y = terminal_row;
	terminal_column--;
	shift_line_left(terminal_row, terminal_column);
	cursor_state[current_state].cursor_x = terminal_column;
	update_cursor(terminal_column, terminal_row);
}

void delete_entry()
{
	if (terminal_column >= VGA_WIDTH || terminal_row >= VGA_HEIGHT)
		return ;

	shift_line_left(terminal_row, terminal_column);
	cursor_state[current_state].cursor_x = terminal_column;
	cursor_state[current_state].cursor_y = terminal_row;
	update_cursor(terminal_column, terminal_row);
}

void load_state(uint8_t state)
{
	terminal_row = cursor_state[state].cursor_y;
	terminal_column = cursor_state[state].cursor_x;
	current_state = state;
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = terminal_state[state][index];
		}
	}
	update_cursor(terminal_column, terminal_row);
}

void change_view(uint8_t state)
{
	if (state == current_state)
		return ;
	save_state(current_state);
	load_state(state);
}
