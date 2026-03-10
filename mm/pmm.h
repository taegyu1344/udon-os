#ifndef PMM_H
#define PMM_H

#include <stdint.h>
#include <stddef.h>

#define PAGE_SIZE 4096UL

void pmm_init(uintptr_t start, uintptr_t end);
void* pmm_alloc_page(void);
void pmm_free_page(void* page);

static inline uintptr_t pmm_round_up(uintptr_t addr) {
    return (addr + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
}

static inline uintptr_t pmm_round_down(uintptr_t addr) {
    return addr & ~(PAGE_SIZE - 1);
}

#endif