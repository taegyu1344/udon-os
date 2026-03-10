// kernel/memory.c
#include "types.h"   // 이미 size_t, uint8_t 등이 정의된 헤더가 있으면 사용
#include "memory.h"
#include "screen.h"  // 또는 panic/printf 비슷한 것이 정의된 헤더 (선택)

#define KHEAP_SIZE (1024 * 1024)   // 1MB 힙 (원하면 더 크게)

static uint8_t kheap[KHEAP_SIZE];
static size_t  kheap_index = 0;

static size_t align8(size_t n) {
    return (n + 7) & ~((size_t)7);
}

void* kmalloc(size_t size) {
    if (size == 0) {
        return 0;
    }

    size = align8(size);

    if (kheap_index + size > KHEAP_SIZE) {
        // 힙이 다 찼을 때 처리 (여기서는 그냥 NULL 리턴)
        // 실제로는 panic("out of kernel heap") 같은 걸 해도 됨
        return 0;
    }

    void* addr = &kheap[kheap_index];
    kheap_index += size;
    return addr;
}

void* kcalloc(size_t n, size_t size) {
    size_t total = n * size;
    uint8_t* p = (uint8_t*)kmalloc(total);
    if (!p) return 0;

    for (size_t i = 0; i < total; i++) {
        p[i] = 0;
    }
    return p;
}

void kfree(void* ptr) {
    // bump allocator에서는 free를 지원하지 않음.
    // 나중에 진짜 힙 관리자를 만들 때 구현할 예정.
    (void)ptr;
}
