// libk/kprintf.c
#include <stdarg.h>
#include "kprintf.h"
#include "console.h"
#include "string.h"

void kprintf(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    for (const char* p = fmt; *p; p++) {
        if (*p != '%') {
            console_putc(*p);
            continue;
        }

        p++; // skip '%'
        if (*p == '\0') break;

        switch (*p) {
        case 's': {
            const char* s = va_arg(args, const char*);
            if (s) console_write(s);
            else console_write("(null)");
            break;
        }
        case 'd': {
            int v = va_arg(args, int);
            console_write_dec(v);
            break;
        }
        case 'x': {
            unsigned int v = va_arg(args, unsigned int);
            console_write_hex(v);
            break;
        }
        case 'c': {
            char c = (char)va_arg(args, int);
            console_putc(c);
            break;
        }
        case '%': {
            console_putc('%');
            break;
        }
        default:
            // unknown specifier: print it as-is
            console_putc('%');
            console_putc(*p);
            break;
        }
    }

    va_end(args);
}
