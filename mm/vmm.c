#include "vmm.h"
#include "pmm.h"
#include "pagetable.h"

static pagetable_t g_kernel_pt = NULL;
static vmm_kernel_map_t g_kmap;

static uint64_t vmm_round_down(uint64_t x) {
    return x & ~(PAGE_SIZE - 1);
}

static uint64_t vmm_round_up(uint64_t x) {
    return (x + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
}

static int vmm_map_region(pagetable_t pt,
                          uint64_t va_start,
                          uint64_t pa_start,
                          uint64_t size,
                          uint64_t perm) {
    uint64_t va = vmm_round_down(va_start);
    uint64_t pa = vmm_round_down(pa_start);
    uint64_t end = vmm_round_up(va_start + size);

    if (size == 0) {
        return 0;
    }

    return pt_map(pt, va, pa, end - va, perm);
}

static int vmm_map_kernel_regions(pagetable_t kpt, const vmm_kernel_map_t* kmap) {
    uint64_t text_size;
    uint64_t rodata_size;
    uint64_t data_size;

    if (kpt == NULL || kmap == NULL) {
        return -1;
    }

    if (kmap->text_end < kmap->text_start ||
        kmap->rodata_end < kmap->rodata_start ||
        kmap->data_end < kmap->data_start) {
        return -1;
    }

    text_size = kmap->text_end - kmap->text_start;
    rodata_size = kmap->rodata_end - kmap->rodata_start;
    data_size = kmap->data_end - kmap->data_start;

    /*
     * kernel text: read + execute
     */
    if (text_size > 0) {
        if (vmm_map_region(kpt,
                           kmap->text_start,
                           kmap->text_start,
                           text_size,
                           PTE_R | PTE_X) != 0) {
            return -1;
        }
    }

    /*
     * kernel rodata: read only
     */
    if (rodata_size > 0) {
        if (vmm_map_region(kpt,
                           kmap->rodata_start,
                           kmap->rodata_start,
                           rodata_size,
                           PTE_R) != 0) {
            return -1;
        }
    }

    /*
     * kernel data/bss/free RAM direct map: read + write
     *
     * For a simple educational OS, map from data_start to phys_mem_end as RW.
     * This gives the kernel broad direct access to RAM.
     */
    if (kmap->phys_mem_end > kmap->data_start) {
        data_size = kmap->phys_mem_end - vmm_round_down(kmap->data_start);

        if (vmm_map_region(kpt,
                           vmm_round_down(kmap->data_start),
                           vmm_round_down(kmap->data_start),
                           data_size,
                           PTE_R | PTE_W) != 0) {
            return -1;
        }
    }

    return 0;
}

int vmm_init(const vmm_kernel_map_t* kmap) {
    if (kmap == NULL) {
        return -1;
    }

    g_kernel_pt = pt_create();
    if (g_kernel_pt == NULL) {
        return -1;
    }

    g_kmap = *kmap;

    if (vmm_map_kernel_regions(g_kernel_pt, kmap) != 0) {
        pt_destroy(g_kernel_pt);
        g_kernel_pt = NULL;
        return -1;
    }

    return 0;
}

pagetable_t vmm_kernel_pagetable(void) {
    return g_kernel_pt;
}

pagetable_t vmm_create_user_pagetable(void) {
    pagetable_t upt = pt_create();
    if (upt == NULL) {
        return NULL;
    }

    /*
     * Minimal version:
     * create empty user address space only.
     *
     * Later you may want to copy kernel-high mappings into every user pt.
     * In a tiny OS with full trap handling not ready yet, starting empty is simpler.
     */
    return upt;
}

void vmm_destroy_user_pagetable(pagetable_t pt) {
    if (pt == NULL) {
        return;
    }

    pt_destroy(pt);
}

int vmm_map_user_page(pagetable_t pt, uint64_t va, uint64_t pa, uint64_t perm) {
    if (pt == NULL) {
        return -1;
    }

    if ((va % PAGE_SIZE) != 0 || (pa % PAGE_SIZE) != 0) {
        return -1;
    }

    /*
     * Force user bit on for user mappings.
     */
    return pt_map(pt, va, pa, PAGE_SIZE, perm | PTE_U);
}

int vmm_alloc_map_user_page(pagetable_t pt, uint64_t va, uint64_t perm, uint64_t* out_pa) {
    void* page;

    if (pt == NULL || (va % PAGE_SIZE) != 0) {
        return -1;
    }

    page = pmm_alloc_page();
    if (page == NULL) {
        return -1;
    }

    /*
     * zero-fill page
     */
    {
        uint8_t* p = (uint8_t*)page;
        for (uint64_t i = 0; i < PAGE_SIZE; i++) {
            p[i] = 0;
        }
    }

    if (pt_map(pt, va, (uint64_t)page, PAGE_SIZE, perm | PTE_U) != 0) {
        pmm_free_page(page);
        return -1;
    }

    if (out_pa != NULL) {
        *out_pa = (uint64_t)page;
    }

    return 0;
}

int vmm_unmap_user_pages(pagetable_t pt, uint64_t va, uint64_t npages, int free_phys) {
    if (pt == NULL) {
        return -1;
    }

    return pt_unmap(pt, va, npages, free_phys);
}

uint64_t vmm_translate(pagetable_t pt, uint64_t va) {
    if (pt == NULL) {
        return 0;
    }

    return pt_translate(pt, va);
}

void vmm_switch_pagetable(pagetable_t pt) {
    (void)pt;

    /*
     * Placeholder.
     *
     * Later on RISC-V, this usually becomes:
     * 1. build satp from root page table physical page number
     * 2. write satp
     * 3. sfence.vma
     *
     * Example shape only:
     *
     * uint64_t satp_val = SATP_SV39 | (root_ppn);
     * w_satp(satp_val);
     * sfence_vma();
     */
}