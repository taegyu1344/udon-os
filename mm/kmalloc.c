#include "kmalloc.h"
#include "pmm.h"

#define KMALLOC_ALIGN 16UL

typedef struct kmem_block {
    size_t size;               // payload 크기
    int free;                  // 1이면 free, 0이면 used
    struct kmem_block* next;   // 다음 block
} kmem_block_t;

static kmem_block_t* heap_head = NULL;

static size_t align_up(size_t size) {
    return (size + KMALLOC_ALIGN - 1) & ~(KMALLOC_ALIGN - 1);
}

static kmem_block_t* find_free_block(size_t size) {
    kmem_block_t* curr = heap_head;

    while (curr != NULL) {
        if (curr->free && curr->size >= size) {
            return curr;
        }
        curr = curr->next;
    }

    return NULL;
}

static void split_block(kmem_block_t* block, size_t size) {
    uintptr_t block_addr = (uintptr_t)block;
    uintptr_t new_block_addr;
    kmem_block_t* new_block;
    size_t remain;

    if (block == NULL) {
        return;
    }

    if (block->size <= size + sizeof(kmem_block_t)) {
        return;
    }

    remain = block->size - size;

    if (remain < sizeof(kmem_block_t) + KMALLOC_ALIGN) {
        return;
    }

    new_block_addr = block_addr + sizeof(kmem_block_t) + size;
    new_block = (kmem_block_t*)new_block_addr;

    new_block->size = remain - sizeof(kmem_block_t);
    new_block->free = 1;
    new_block->next = block->next;

    block->size = size;
    block->next = new_block;
}

static kmem_block_t* request_new_page(void) {
    void* page;
    kmem_block_t* block;

    page = pmm_alloc_page();
    if (page == NULL) {
        return NULL;
    }

    block = (kmem_block_t*)page;
    block->size = PAGE_SIZE - sizeof(kmem_block_t);
    block->free = 1;
    block->next = NULL;

    return block;
}

static void append_block(kmem_block_t* block) {
    kmem_block_t* curr;

    if (block == NULL) {
        return;
    }

    if (heap_head == NULL) {
        heap_head = block;
        return;
    }

    curr = heap_head;
    while (curr->next != NULL) {
        curr = curr->next;
    }

    curr->next = block;
}

void kmalloc_init(void) {
    heap_head = NULL;
}

void* kmalloc(size_t size) {
    kmem_block_t* block;
    size_t aligned_size;

    if (size == 0) {
        return NULL;
    }

    aligned_size = align_up(size);

    if (aligned_size > PAGE_SIZE - sizeof(kmem_block_t)) {
        return NULL;
    }

    block = find_free_block(aligned_size);

    if (block == NULL) {
        block = request_new_page();
        if (block == NULL) {
            return NULL;
        }
        append_block(block);
    }

    split_block(block, aligned_size);
    block->free = 0;

    return (void*)((uintptr_t)block + sizeof(kmem_block_t));
}

void kfree(void* ptr) {
    kmem_block_t* block;

    if (ptr == NULL) {
        return;
    }

    block = (kmem_block_t*)((uintptr_t)ptr - sizeof(kmem_block_t));
    block->free = 1;
}