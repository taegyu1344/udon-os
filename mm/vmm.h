#ifndef VMM_H
#define VMM_H

#include <stdint.h>
#include "pagetable.h"

/*
 * Kernel virtual memory layout description.
 * These values should match your linker script / board memory map.
 */
typedef struct vmm_kernel_map {
    uint64_t kernel_base_va;   /* usually same as kernel physical base in simple OS */
    uint64_t kernel_base_pa;

    uint64_t text_start;
    uint64_t text_end;

    uint64_t rodata_start;
    uint64_t rodata_end;

    uint64_t data_start;
    uint64_t data_end;

    uint64_t phys_mem_end;
} vmm_kernel_map_t;

/*
 * Initialize VMM subsystem and create kernel page table.
 */
int vmm_init(const vmm_kernel_map_t* kmap);

/*
 * Return current kernel root page table.
 */
pagetable_t vmm_kernel_pagetable(void);

/*
 * Create a new user page table.
 * For now this creates an empty user address space.
 */
pagetable_t vmm_create_user_pagetable(void);

/*
 * Destroy user page table pages only.
 * User-mapped leaf physical pages should be unmapped explicitly first if needed.
 */
void vmm_destroy_user_pagetable(pagetable_t pt);

/*
 * Map one physical page into user address space at virtual address va.
 * perm should usually include PTE_R/PTE_W/PTE_X and PTE_U.
 */
int vmm_map_user_page(pagetable_t pt, uint64_t va, uint64_t pa, uint64_t perm);

/*
 * Allocate one physical page and map it into user space.
 * On success, returns 0 and optionally writes allocated pa to *out_pa.
 */
int vmm_alloc_map_user_page(pagetable_t pt, uint64_t va, uint64_t perm, uint64_t* out_pa);

/*
 * Unmap user pages starting at va.
 * If free_phys != 0, return mapped physical pages to PMM.
 */
int vmm_unmap_user_pages(pagetable_t pt, uint64_t va, uint64_t npages, int free_phys);

/*
 * Translate virtual address using given page table.
 */
uint64_t vmm_translate(pagetable_t pt, uint64_t va);

/*
 * Architecture-dependent page table switch hook.
 * For now this is only a placeholder unless you later wire satp here.
 */
void vmm_switch_pagetable(pagetable_t pt);

#endif
