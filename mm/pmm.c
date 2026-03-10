#include "pmm.h"

struct run {
    struct run* next;
};

static struct run* free_list = NULL;

static void pmm_free_range(uintptr_t start, uintptr_t end) {
    uintptr_t p = pmm_round_up(start);

    while (p + PAGE_SIZE <= end) {
        pmm_free_page((void*)p);
        p += PAGE_SIZE;
    }
}

void pmm_init(uintptr_t start, uintptr_t end) {
    free_list = NULL;
    pmm_free_range(start, end);
}

void* pmm_alloc_page(void) {
    struct run* r;

    if (free_list == NULL) {
        return NULL;
    }

    r = free_list;
    free_list = r->next;

    return (void*)r;
}

void pmm_free_page(void* page) {
    uintptr_t addr = (uintptr_t)page;
    struct run* r;

    if (page == NULL) {
        return;
    }

    if (addr % PAGE_SIZE != 0) {
        return;
    }

    r = (struct run*)page;
    r->next = free_list;
    free_list = r;
}