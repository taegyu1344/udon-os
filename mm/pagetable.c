#include "pagetable.h"
#include "pmm.h"

static void pt_freewalk(pagetable_t pt);

pagetable_t pt_create(void) {
    pagetable_t pt = (pagetable_t)pmm_alloc_page();
    if (pt == NULL) {
        return NULL;
    }

    /* zero initialize page table page */
    for (size_t i = 0; i < PT_ENTRIES; i++) {
        pt[i] = 0;
    }

    return pt;
}

pte_t* pt_walk(pagetable_t pt, uint64_t va, int alloc) {
    if (pt == NULL) {
        return NULL;
    }

    /* Sv39: level 2 -> level 1 -> level 0 */
    for (int level = 2; level > 0; level--) {
        pte_t* pte = &pt[PX(level, va)];

        if (*pte & PTE_V) {
            pt = (pagetable_t)PTE2PA(*pte);
        } else {
            if (!alloc) {
                return NULL;
            }

            pagetable_t new_pt = (pagetable_t)pmm_alloc_page();
            if (new_pt == NULL) {
                return NULL;
            }

            for (size_t i = 0; i < PT_ENTRIES; i++) {
                new_pt[i] = 0;
            }

            *pte = PA2PTE((uint64_t)new_pt) | PTE_V;
            pt = new_pt;
        }
    }

    return &pt[PX(0, va)];
}

int pt_map(pagetable_t pt, uint64_t va, uint64_t pa, uint64_t size, uint64_t perm) {
    if (pt == NULL || size == 0) {
        return -1;
    }

    if ((va % PAGE_SIZE) != 0 || (pa % PAGE_SIZE) != 0 || (size % PAGE_SIZE) != 0) {
        return -1;
    }

    uint64_t a = va;
    uint64_t last = va + size;

    while (a < last) {
        pte_t* pte = pt_walk(pt, a, 1);
        if (pte == NULL) {
            return -1;
        }

        if (*pte & PTE_V) {
            /* already mapped */
            return -1;
        }

        *pte = PA2PTE(pa) | perm | PTE_V;

        a += PAGE_SIZE;
        pa += PAGE_SIZE;
    }

    return 0;
}

int pt_unmap(pagetable_t pt, uint64_t va, uint64_t npages, int free_phys) {
    if (pt == NULL || (va % PAGE_SIZE) != 0) {
        return -1;
    }

    for (uint64_t i = 0; i < npages; i++) {
        uint64_t curr_va = va + i * PAGE_SIZE;
        pte_t* pte = pt_walk(pt, curr_va, 0);

        if (pte == NULL) {
            return -1;
        }

        if (((*pte & PTE_V) == 0) || !PTE_IS_LEAF(*pte)) {
            return -1;
        }

        uint64_t pa = PTE2PA(*pte);

        *pte = 0;

        if (free_phys) {
            pmm_free_page((void*)pa);
        }
    }

    return 0;
}

uint64_t pt_translate(pagetable_t pt, uint64_t va) {
    if (pt == NULL) {
        return 0;
    }

    pte_t* pte = pt_walk(pt, va, 0);
    if (pte == NULL) {
        return 0;
    }

    if (((*pte & PTE_V) == 0) || !PTE_IS_LEAF(*pte)) {
        return 0;
    }

    uint64_t pa = PTE2PA(*pte);
    return pa | PAGE_OFFSET(va);
}

void pt_destroy(pagetable_t pt) {
    if (pt == NULL) {
        return;
    }

    pt_freewalk(pt);
}

static void pt_freewalk(pagetable_t pt) {
    for (size_t i = 0; i < PT_ENTRIES; i++) {
        pte_t pte = pt[i];

        if ((pte & PTE_V) && !PTE_IS_LEAF(pte)) {
            pagetable_t child = (pagetable_t)PTE2PA(pte);
            pt_freewalk(child);
            pt[i] = 0;
        }
    }

    pmm_free_page((void*)pt);
}