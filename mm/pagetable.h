#ifndef PAGETABLE_H
#define PAGETABLE_H

#include <stdint.h>
#include <stddef.h>

#define PAGE_SIZE 4096UL
#define PT_ENTRIES 512

typedef uint64_t pte_t;
typedef pte_t* pagetable_t;

/* PTE flags (RISC-V Sv39 style) */
#define PTE_V  (1UL << 0)
#define PTE_R  (1UL << 1)
#define PTE_W  (1UL << 2)
#define PTE_X  (1UL << 3)
#define PTE_U  (1UL << 4)
#define PTE_G  (1UL << 5)
#define PTE_A  (1UL << 6)
#define PTE_D  (1UL << 7)

/* address helpers */
#define PAGE_MASK       (~(PAGE_SIZE - 1))
#define PAGE_OFFSET(va) ((va) & (PAGE_SIZE - 1))

/* Sv39 uses 9 bits per level */
#define PXSHIFT(level)  (12 + (9 * (level)))
#define PX(level, va)   ((((uint64_t)(va)) >> PXSHIFT(level)) & 0x1FF)

/* pte <-> physical address */
#define PTE2PA(pte)   ((((uint64_t)(pte)) >> 10) << 12)
#define PA2PTE(pa)    ((((uint64_t)(pa)) >> 12) << 10)

/* leaf test */
#define PTE_FLAGS(pte)   ((pte) & 0x3FF)
#define PTE_IS_LEAF(pte) ((pte) & (PTE_R | PTE_W | PTE_X))

pagetable_t pt_create(void);
void pt_destroy(pagetable_t pt);

/* 
 * Return pointer to PTE for virtual address va.
 * If alloc != 0, intermediate page tables are allocated when missing.
 */
pte_t* pt_walk(pagetable_t pt, uint64_t va, int alloc);

/*
 * Map [va, va + size) to [pa, pa + size) page by page.
 * va, pa, size should be page-aligned for predictable use.
 * perm should contain flags like PTE_R | PTE_W | PTE_X | PTE_U.
 */
int pt_map(pagetable_t pt, uint64_t va, uint64_t pa, uint64_t size, uint64_t perm);

/*
 * Unmap npages starting from va.
 * If free_phys != 0, also return mapped physical pages to pmm.
 */
int pt_unmap(pagetable_t pt, uint64_t va, uint64_t npages, int free_phys);

/*
 * Translate virtual address va to physical address.
 * Returns 0 on failure, otherwise physical address including page offset.
 */
uint64_t pt_translate(pagetable_t pt, uint64_t va);

#endif