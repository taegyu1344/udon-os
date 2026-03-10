#include "mm.h"
#include "pmm.h"
#include "kmalloc.h"
#include "pagetable.h"

static pagetable_t kernel_pagetable = NULL;

int mm_init(uintptr_t free_start, uintptr_t free_end) {
    pmm_init(free_start, free_end);
    kmalloc_init();

    kernel_pagetable = pt_create();
    if (kernel_pagetable == NULL) {
        return -1;
    }

    return 0;
}

pagetable_t mm_kernel_pagetable(void) {
    return kernel_pagetable;
}

void mm_test(void) {
    void* p1 = pmm_alloc_page();
    void* p2 = kmalloc(64);

    if (p1 != NULL) {
        pmm_free_page(p1);
    }

    if (p2 != NULL) {
        kfree(p2);
    }
}