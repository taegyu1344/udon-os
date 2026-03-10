// include/memory.h
#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdint.h>

void* kmalloc(size_t size);
void* kcalloc(size_t n, size_t size);
void  kfree(void* ptr);   // 일단 더미 구현으로 두고 나중에 진짜 free로 교체

#endif
