#ifndef MM_H
#define MM_H

#include <stdint.h>

/*
 * Initialize whole memory management subsystem.
 *
 * free_start: first usable physical address
 * free_end  : end of usable physical address range
 */
void mm_init(uintptr_t free_start, uintptr_t free_end);

#endif