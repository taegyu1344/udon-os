// libk/console.c
#include "console.h"
#include "string.h"

static uint16_t* const VGA_MEMORY = (uint16_t*)0xB8000;
static const int VGA_COLS = 80;
static const int VGA_ROWS = 25;

static int cursor_row = 0;
static int cursor_col = 0;
static uint8_t current_color = 0x07; // light grey on black

static uint8_t vga_entry_color(uint8_t fg, uint8_t bg) {
    return fg | (bg << 4);
}

static uint16_t vga_entry(char c, uint8_t color) {
    return (uint16_t)c | ((uint16_t)color << 8);
}

void console_set_color(uint8_t fg, uint8_t bg) {
    current_color = vga_entry_color(fg, bg);
}

void console_clear(void) {
    for (int y = 0; y < VGA_ROWS; y++) {
        for (int x = 0; x < VGA_COLS; x++) {
            VGA_MEMORY[y * VGA_COLS + x] = vga_entry(' ', current_color);
        }
    }
    cursor_row = 0;
    cursor_col = 0;
}

void console_init(void) {
    current_color = vga_entry_color(15, 0); // white on black
    console_clear();
}

static void console_newline(void) {
    cursor_col = 0;
    cursor_row++;
    if (cursor_row >= VGA_ROWS) {
        // simple scroll up by one line
        for (int y = 1; y < VGA_ROWS; y++) {
            for (int x = 0; x < VGA_COLS; x++) {
                VGA_MEMORY[(y - 1) * VGA_COLS + x] =
                    VGA_MEMORY[y * VGA_COLS + x];
            }
        }
        // clear last line
        for (int x = 0; x < VGA_COLS; x++) {
            VGA_MEMORY[(VGA_ROWS - 1) * VGA_COLS + x] =
                vga_entry(' ', current_color);
        }
        cursor_row = VGA_ROWS - 1;
    }
}

void console_putc(char c) {
    if (c == '\n') {
        console_newline();
        return;
    }

    if (c == '\r') {
        cursor_col = 0;
        return;
    }

    int index = cursor_row * VGA_COLS + cursor_col;
    VGA_MEMORY[index] = vga_entry(c, current_color);

    cursor_col++;
    if (cursor_col >= VGA_COLS) {
        console_newline();
    }
}

void console_write(const char* s) {
    while (*s) {
        console_putc(*s++);
    }
}

void console_writeln(const char* s) {
    console_write(s);
    console_putc('\n');
}

void console_write_hex(uint32_t v) {
    const char* hex = "0123456789ABCDEF";
    console_write("0x");
    for (int i = 7; i >= 0; i--) {
        uint8_t nibble = (v >> (i * 4)) & 0xF;
        console_putc(hex[nibble]);
    }
}

void console_write_dec(int v) {
    char buf[16];
    int i = 0;
    int neg = 0;

    if (v == 0) {
        console_putc('0');
        return;
    }

    if (v < 0) {
        neg = 1;
        v = -v;
    }

    while (v > 0 && i < (int)sizeof(buf)) {
        buf[i++] = '0' + (v % 10);
        v /= 10;
    }

    if (neg) {
        console_putc('-');
    }

    while (i > 0) {
        console_putc(buf[--i]);
    }
}
